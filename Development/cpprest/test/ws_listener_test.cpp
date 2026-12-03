// The first "test" is of course whether the header compiles standalone
#include "cpprest/ws_listener.h"

#include <atomic>
#include <chrono>
#include <thread>
#include <vector>
#include <boost/version.hpp>
#if BOOST_VERSION >= 106600
#include <boost/asio/io_context.hpp>
#else
#include <boost/asio/io_service.hpp>
#endif
#include <boost/asio/ip/tcp.hpp>
#include "bst/test/test.h"

BST_TEST_CASE(testWebSocketListenerCloseOpen)
{
    for (auto port = 49152; port <= 65535; ++port)
    {
        web::websockets::experimental::listener::websocket_listener ws(web::uri_builder(U("ws://localhost")).set_port(port).to_uri());
        try
        {
            ws.open().wait();
        }
        catch (const web::websockets::websocket_exception&)
        {
            // could well be that port is already in use, so just try the next one
            continue;
        }
        ws.close().wait();
        // it now ought to be possible to reopen a closed websocket_listener
        // i.e. this open task ought not to result in an exception!
        ws.open().wait();
        ws.close().wait();
        return;
    }
    // hmm, ran out of dynamic ports?!
    BST_REQUIRE(false);
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testWebSocketListenerCloseWhileAccepting)
{
    // closing the listener while clients are connecting must not crash
    // see https://github.com/sony/nmos-cpp/issues/562
    for (auto port = 49152; port <= 65535; ++port)
    {
        web::websockets::experimental::listener::websocket_listener ws(web::uri_builder(U("ws://127.0.0.1")).set_port(port).to_uri());
        try
        {
            ws.open().wait();
        }
        catch (const web::websockets::websocket_exception&)
        {
            // could well be that port is already in use, so just try the next one
            continue;
        }

        // each connection completes an accept on the listener thread, which then starts the next accept
        std::atomic<bool> done{ false };
        const boost::asio::ip::tcp::endpoint endpoint(boost::asio::ip::address_v4::loopback(), (unsigned short)port);
        std::vector<std::thread> clients;
        for (int i = 0; i < 4; ++i)
        {
            clients.emplace_back([&]
            {
#if BOOST_VERSION >= 106600
                boost::asio::io_context service;
#else
                boost::asio::io_service service;
#endif
                while (!done)
                {
                    boost::asio::ip::tcp::socket socket(service);
                    boost::system::error_code ec;
                    // the listener port may be in the ephemeral port range, and a client given it as its local port
                    // connects to itself while the listener is closed, which stops the listener reopening
                    socket.open(endpoint.protocol(), ec);
                    socket.bind({ endpoint.address(), 0 }, ec);
                    if (!ec && socket.local_endpoint(ec) != endpoint)
                    {
                        socket.connect(endpoint, ec);
                    }
                    // close abortively, so that TIME_WAIT sockets don't use up the ephemeral port range
                    socket.set_option(boost::asio::socket_base::linger(true, 0), ec);
                    socket.close(ec);
                }
            });
        }

        try
        {
            const auto until = std::chrono::steady_clock::now() + std::chrono::seconds(2);
            for (int cycle = 0; std::chrono::steady_clock::now() < until; ++cycle)
            {
                // how long the listener needs to be open for a connection to be accepted varies by machine
                std::this_thread::sleep_for(std::chrono::microseconds(100 * (cycle % 5)));
                ws.close().wait();
                ws.open().wait();
            }
            ws.close().wait();
        }
        catch (...)
        {
            done = true;
            for (auto& client : clients) client.join();
            throw;
        }

        done = true;
        for (auto& client : clients) client.join();
        return;
    }
    // hmm, ran out of dynamic ports?!
    BST_REQUIRE(false);
}
