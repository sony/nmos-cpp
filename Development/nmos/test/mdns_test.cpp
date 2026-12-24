// The first "test" is of course whether the header compiles standalone
#include "nmos/mdns.h"

#include <algorithm>
#include <chrono>
#include <condition_variable>
#include <functional>
#include <mutex>
#include <thread>
#include "bst/test/test.h"
#include "cpprest/basic_utils.h"
#include "mdns/service_advertiser_impl.h"
#include "mdns/service_discovery_impl.h"
#include "nmos/authorization_behaviour.h"
#include "nmos/authorization_state.h"
#include "nmos/model.h"
#include "nmos/node_behaviour.h"
#include "nmos/node_system_behaviour.h"
#include "nmos/slog.h"

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameFormat)
{
    using web::json::value_of;

    // with default settings, service_name should be "<prefix>_<api>_<host>_<port>"
    // with dots replaced by dashes
    const nmos::settings settings;

    BST_CHECK_EQUAL("nmos-cpp_node_127-0-0-1_3212", nmos::experimental::service_name(nmos::service_types::node, settings));
    BST_CHECK_EQUAL("nmos-cpp_query_127-0-0-1_3211", nmos::experimental::service_name(nmos::service_types::query, settings));
    BST_CHECK_EQUAL("nmos-cpp_registration_127-0-0-1_3210", nmos::experimental::service_name(nmos::service_types::registration, settings));
    BST_CHECK_EQUAL("nmos-cpp_system_127-0-0-1_10641", nmos::experimental::service_name(nmos::service_types::system, settings));
    BST_CHECK_EQUAL("nmos-cpp_auth_127-0-0-1_443", nmos::experimental::service_name(nmos::service_types::authorization, settings));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameCustomPrefix)
{
    using web::json::value_of;

    // dots in prefix should be replaced with dashes
    const nmos::settings settings = value_of({
        { nmos::fields::service_name_prefix, U("my.prefix") }
    });

    BST_CHECK_EQUAL("my-prefix_node_127-0-0-1_3212", nmos::experimental::service_name(nmos::service_types::node, settings));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameDotReplacement)
{
    using web::json::value_of;

    // dots in host name should be replaced with dashes
    const nmos::settings settings = value_of({
        { nmos::fields::host_name, U("my-server.example.com") },
        { nmos::experimental::fields::href_mode, 1 }
    });

    BST_CHECK_EQUAL("nmos-cpp_node_my-server-example-com_3212", nmos::experimental::service_name(nmos::service_types::node, settings));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameCustomPort)
{
    using web::json::value_of;

    const nmos::settings settings = value_of({
        { nmos::fields::node_port, 8080 }
    });

    BST_CHECK_EQUAL("nmos-cpp_node_127-0-0-1_8080", nmos::experimental::service_name(nmos::service_types::node, settings));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameMaxLength)
{
    using web::json::value_of;

    // RFC 6763 Section 4.1.1 specifies instance names must not exceed 63 bytes
    const size_t max_length = 63;

    // a name that fits within 63 bytes should pass through unchanged
    {
        const nmos::settings settings;
        const auto name = nmos::experimental::service_name(nmos::service_types::node, settings);
        BST_REQUIRE(name.size() <= max_length);
        // no hash suffix
        BST_CHECK_EQUAL("nmos-cpp_node_127-0-0-1_3212", name);
    }

    // a name that would exceed 63 bytes should be truncated with a hash suffix
    {
        const nmos::settings settings = value_of({
            { nmos::fields::host_name, U("a-host-name-that-is-itself-valid-but-already-63-characters-long.example.com") },
            { nmos::experimental::fields::href_mode, 1 }
        });

        const auto name = nmos::experimental::service_name(nmos::service_types::registration, settings);
        BST_REQUIRE(name.size() <= max_length);
    }
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameTruncationStable)
{
    using web::json::value_of;

    // the truncated name should be stable (consistent) even across runs of the same program
    // but that's hard to test (and actually, std::hash is only required to produce the same
    // result for the same input within a single execution of a program; this allows salted
    // hashes that prevent collision denial-of-service attacks, which would be unfortunate
    // for this use case, but common standard library implementations don't do that...)

    const nmos::settings settings = value_of({
        { nmos::fields::host_name, U("a-host-name-that-is-itself-valid-but-already-63-characters-long.example.com") },
        { nmos::experimental::fields::href_mode, 1 }
    });

    const auto name1 = nmos::experimental::service_name(nmos::service_types::registration, settings);
    const auto name2 = nmos::experimental::service_name(nmos::service_types::registration, settings);
    BST_CHECK_EQUAL(name1, name2);
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameTruncationSuffix)
{
    using web::json::value_of;

    const size_t max_length = 63;

    // the truncated name should end with a dash followed by a 5-character alphanumeric hash
    const nmos::settings settings = value_of({
        { nmos::fields::host_name, U("a-host-name-that-is-itself-valid-but-already-63-characters-long.example.com") },
        { nmos::experimental::fields::href_mode, 1 }
    });

    const auto name = nmos::experimental::service_name(nmos::service_types::registration, settings);
    BST_REQUIRE(name.size() <= max_length);

    const auto last_dash = name.rfind('-');
    BST_REQUIRE(std::string::npos != last_dash);

    const auto suffix = name.substr(last_dash + 1);
    BST_CHECK_EQUAL(5, suffix.size());
    BST_CHECK(suffix.end() == std::find_if(suffix.begin(), suffix.end(), [](char c)
    {
        return !std::isdigit(static_cast<unsigned char>(c)) && !std::islower(static_cast<unsigned char>(c));
    }));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameExactly63Bytes)
{
    using web::json::value_of;

    // a name that is exactly 63 bytes should not be truncated
    // "nmos-cpp_node_" = 14 chars, "_3212" = 5 chars, so host needs to be 63 - 14 - 5 = 44 chars
    // after dot replacement: e.g. a host name with no dots that is 44 chars
    const std::string host_44(44, 'x');
    const nmos::settings settings = value_of({
        { nmos::fields::host_name, utility::s2us(host_44) },
        { nmos::experimental::fields::href_mode, 1 }
    });

    const auto name = nmos::experimental::service_name(nmos::service_types::node, settings);
    BST_CHECK_EQUAL(63, name.size());
    BST_CHECK_EQUAL("nmos-cpp_node_" + host_44 + "_3212", name);
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameOneOver63Bytes)
{
    using web::json::value_of;

    // a name that is 64 bytes should be truncated
    const std::string host_45(45, 'x');
    const nmos::settings settings = value_of({
        { nmos::fields::host_name, utility::s2us(host_45) },
        { nmos::experimental::fields::href_mode, 1 }
    });

    const auto name = nmos::experimental::service_name(nmos::service_types::node, settings);
    BST_REQUIRE(name.size() <= 63);
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameTruncationDistinct)
{
    using web::json::value_of;

    // settings that produce distinct over-long names before truncation usually result in
    // distinct names because the hash suffix is based on the full untruncated name
    const auto make_settings = [](int port)
    {
        return value_of({
            { nmos::fields::host_name, U("a-host-name-that-is-itself-valid-but-already-63-characters-long.example.com") },
            { nmos::experimental::fields::href_mode, 1 },
            { nmos::fields::node_port, port }
        });
    };

    const auto name1 = nmos::experimental::service_name(nmos::service_types::node, make_settings(3212));
    const auto name2 = nmos::experimental::service_name(nmos::service_types::node, make_settings(3213));

    BST_CHECK(name1 != name2);
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testServiceNameTruncationExample)
{
    using web::json::value_of;

    const nmos::settings settings = value_of({
        { nmos::fields::host_name, U("a-host-name-that-is-itself-valid-but-already-63-characters-long.xz6zx.example.com") },
        { nmos::experimental::fields::href_mode, 1 }
    });

    const auto name = nmos::experimental::service_name(nmos::service_types::node, settings);
    BST_REQUIRE_EQUAL("nmos-cpp_node_a-host-name-that-is-itself-valid-but-alread-", name.substr(0, name.size() - 5));
#ifdef __GLIBCXX__
    BST_CHECK_EQUAL("cr4ck", name.substr(name.size() - 5));
    // ...e4y8q.example.com produces the same hash suffix with this std::hash implementation
    // but anything could happen on another platform...
#endif
}

////////////////////////////////////////////////////////////////////////////////////////////
// DNS-SD browsing based on settings, using a fake implementation, so without a network or a DNS-SD daemon
namespace
{
    const std::string unicast_domain{ "example.com" };
    const std::string mdns_domain{ "local." };

    // a search for a Registration API also browses for this service type, specified by IS-04 v1.3
    const nmos::service_type register_service_type{ "_nmos-register._tcp" };

    struct fake_service
    {
        std::string domain;
        std::string type;
        std::string ip_address;
        nmos::service_priority pri;
        // how long after the start of the browse the reply comes; it's only compared with the timeout, to keep the tests quick
        std::chrono::milliseconds delay;
    };

    struct browse_record
    {
        std::string type;
        std::string domain;
        std::chrono::steady_clock::duration timeout;
    };

    struct fake_discovery_state
    {
        // configuration
        std::vector<fake_service> services;
        // when true, a browse really does wait, for its timeout or to be cancelled
        bool never_answers = false;
        // how long a browse takes to end once it has been cancelled
        std::chrono::milliseconds cancel_delay{ 0 };

        std::mutex mutex;
        std::condition_variable condition;
        std::vector<browse_record> browses;
        int browses_in_progress = 0;

        std::vector<browse_record> get_browses()
        {
            std::lock_guard<std::mutex> lock(mutex);
            return browses;
        }

        int get_browses_in_progress()
        {
            std::lock_guard<std::mutex> lock(mutex);
            return browses_in_progress;
        }

        // wait for the specified number of browses to have been started
        bool wait_browses(size_t count)
        {
            std::unique_lock<std::mutex> lock(mutex);
            return condition.wait_for(lock, std::chrono::seconds(20), [&] { return count <= browses.size(); });
        }
    };

    class fake_service_discovery_impl : public mdns::details::service_discovery_impl
    {
    public:
        explicit fake_service_discovery_impl(std::shared_ptr<fake_discovery_state> state) : state(state) {}

        pplx::task<bool> browse(const mdns::browse_handler& handler, const std::string& type, const std::string& domain, std::uint32_t interface_id, const std::chrono::steady_clock::duration& timeout, const pplx::cancellation_token& token) override
        {
            auto state = this->state;
            {
                std::lock_guard<std::mutex> lock(state->mutex);
                state->browses.push_back({ type, domain, timeout });
                ++state->browses_in_progress;
                state->condition.notify_all();
            }

            // no token is specified for the task itself so that it always runs
            return pplx::create_task([=]
            {
                bool had_enough = false;
                if (state->never_answers)
                {
                    pplx::cancellation_token_registration registration;
                    if (token.is_cancelable()) registration = token.register_callback([state]
                    {
                        std::lock_guard<std::mutex> lock(state->mutex);
                        state->condition.notify_all();
                    });
                    {
                        std::unique_lock<std::mutex> lock(state->mutex);
                        state->condition.wait_for(lock, timeout, [&] { return token.is_canceled(); });
                    }
                    if (token.is_cancelable()) token.deregister_callback(registration);
                    if (token.is_canceled()) std::this_thread::sleep_for(state->cancel_delay);
                }
                else
                {
                    for (const auto& service : state->services)
                    {
                        if (service.type != type || service.domain != domain || service.delay > timeout) continue;
                        had_enough = handler({ service.ip_address, type, domain });
                    }
                }
                {
                    std::lock_guard<std::mutex> lock(state->mutex);
                    --state->browses_in_progress;
                }
                if (token.is_canceled()) pplx::cancel_current_task();
                return had_enough;
            });
        }

        pplx::task<bool> resolve(const mdns::resolve_handler& handler, const std::string& name, const std::string& type, const std::string& domain, std::uint32_t interface_id, const std::chrono::steady_clock::duration& timeout, const pplx::cancellation_token& token) override
        {
            for (const auto& service : state->services)
            {
                if (service.type != type || service.domain != domain || service.ip_address != name) continue;

                // both service types for a Registration API have the same records
                const auto records_type = register_service_type == type ? nmos::service_types::registration : type;
                mdns::resolve_result resolved{ "host.", 80, mdns::make_txt_records(nmos::make_txt_records(records_type, service.pri)) };
                resolved.ip_addresses.push_back(service.ip_address);
                return pplx::task_from_result(handler(resolved));
            }
            return pplx::task_from_result(false);
        }

        pplx::task<bool> getaddrinfo(const mdns::address_handler& handler, const std::string& host_name, std::uint32_t interface_id, const std::chrono::steady_clock::duration& timeout, const pplx::cancellation_token& token) override
        {
            return pplx::task_from_result(false);
        }

    private:
        std::shared_ptr<fake_discovery_state> state;
    };

    class fake_service_advertiser_impl : public mdns::details::service_advertiser_impl
    {
    public:
        pplx::task<void> open() override { return pplx::task_from_result(); }
        pplx::task<void> close() override { return pplx::task_from_result(); }
        pplx::task<bool> register_address(const std::string&, const std::string&, const std::string&, std::uint32_t) override { return pplx::task_from_result(true); }
        pplx::task<bool> register_service(const std::string&, const std::string&, std::uint16_t, const std::string&, const std::string&, const mdns::txt_records&) override { return pplx::task_from_result(true); }
        pplx::task<bool> update_record(const std::string&, const std::string&, const std::string&, const mdns::txt_records&) override { return pplx::task_from_result(true); }
        pplx::task<bool> unregister_service(const std::string&, const std::string&, const std::string&) override { return pplx::task_from_result(true); }
    };

    class discovery_test_gate : public slog::base_gate
    {
    public:
        bool pertinent(slog::severity level) const override { return true; }
        void log(const slog::log_message& message) const override
        {
            std::lock_guard<std::mutex> lock(mutex);
            messages.push_back(message.str());
        }
        bool has_message(const std::string& str) const
        {
            std::lock_guard<std::mutex> lock(mutex);
            return messages.end() != std::find_if(messages.begin(), messages.end(), [&](const std::string& message) { return std::string::npos != message.find(str); });
        }

    private:
        mutable std::mutex mutex;
        mutable std::vector<std::string> messages;
    };

    mdns::service_discovery make_fake_discovery(std::shared_ptr<fake_discovery_state> state)
    {
        return mdns::service_discovery(std::unique_ptr<mdns::details::service_discovery_impl>(new fake_service_discovery_impl(state)));
    }

    nmos::settings make_discovery_settings(int browse_mode = 0, const std::string& domain = unicast_domain)
    {
        return web::json::value_of({
            { nmos::fields::domain, utility::s2us(domain) },
            { nmos::fields::dns_sd_browse_mode, browse_mode }
        });
    }

    // the timeout is calculated from an absolute time so it's a little less than specified, or more than a little on a slow machine
    bool is_timeout(const std::chrono::steady_clock::duration& timeout, int seconds)
    {
        return timeout <= std::chrono::seconds(seconds) && timeout > std::chrono::seconds(seconds) - std::chrono::milliseconds(750);
    }

    // check that the browses were in the specified domains, in order, with the specified timeouts (in seconds)
    // a search for a Registration API browses for two service types at once
    void check_browses(const std::vector<browse_record>& browses, const nmos::service_type& service, const std::vector<std::pair<std::string, int>>& expected)
    {
        const size_t types = nmos::service_types::registration == service ? 2 : 1;
        BST_REQUIRE_EQUAL(types * expected.size(), browses.size());
        for (size_t i = 0; i < browses.size(); ++i)
        {
            BST_CHECK_EQUAL(expected[i / types].first, browses[i].domain);
            BST_CHECK(is_timeout(browses[i].timeout, expected[i / types].second));
        }
    }

    std::vector<utility::string_t> get_hosts(const std::list<web::uri>& uris)
    {
        std::vector<utility::string_t> hosts;
        for (const auto& uri : uris) hosts.push_back(uri.host());
        return hosts;
    }

    const std::vector<nmos::service_type> discovered_service_types{ nmos::service_types::registration, nmos::service_types::system, nmos::service_types::authorization };
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testResolveServiceDefaultTimeouts)
{
    for (const auto& service : discovered_service_types)
    {
        auto state = std::make_shared<fake_discovery_state>();
        auto discovery = make_fake_discovery(state);

        BST_CHECK(nmos::experimental::resolve_service(discovery, service, make_discovery_settings()).get().empty());
        check_browses(state->get_browses(), service, { { unicast_domain, 1 }, { mdns_domain, 1 } });
    }
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testResolveServiceUnicastTimeout)
{
    auto settings = make_discovery_settings();
    settings[nmos::fields::dns_sd_unicast_timeout] = 5;

    for (const auto& service : discovered_service_types)
    {
        auto state = std::make_shared<fake_discovery_state>();
        auto discovery = make_fake_discovery(state);

        BST_CHECK(nmos::experimental::resolve_service(discovery, service, settings).get().empty());
        check_browses(state->get_browses(), service, { { unicast_domain, 5 }, { mdns_domain, 1 } });
    }
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testResolveServiceLateUnicastReply)
{
    const auto service = nmos::service_types::registration;

    auto state = std::make_shared<fake_discovery_state>();
    state->services = {
        { unicast_domain, register_service_type, "192.0.2.1", 10, std::chrono::milliseconds(2500) },
        { mdns_domain, register_service_type, "192.0.2.2", 0, std::chrono::milliseconds(0) }
    };
    auto discovery = make_fake_discovery(state);

    // with the default, the reply is too late
    auto settings = make_discovery_settings();
    BST_CHECK(std::vector<utility::string_t>{ U("192.0.2.2") } == get_hosts(nmos::experimental::resolve_service(discovery, service, settings).get()));
    check_browses(state->get_browses(), service, { { unicast_domain, 1 }, { mdns_domain, 1 } });

    state->browses.clear();

    // with a longer timeout, it isn't, and mDNS is never used
    settings[nmos::fields::dns_sd_unicast_timeout] = 5;
    BST_CHECK(std::vector<utility::string_t>{ U("192.0.2.1") } == get_hosts(nmos::experimental::resolve_service(discovery, service, settings).get()));
    check_browses(state->get_browses(), service, { { unicast_domain, 5 } });
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testResolveServiceFallback)
{
    const auto service = nmos::service_types::registration;

    auto state = std::make_shared<fake_discovery_state>();
    state->services = { { mdns_domain, register_service_type, "192.0.2.2", 0, std::chrono::milliseconds(0) } };
    auto discovery = make_fake_discovery(state);

    BST_CHECK(std::vector<utility::string_t>{ U("192.0.2.2") } == get_hosts(nmos::experimental::resolve_service(discovery, service, make_discovery_settings()).get()));
    check_browses(state->get_browses(), service, { { unicast_domain, 1 }, { mdns_domain, 1 } });
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testResolveServiceBrowseModes)
{
    const auto service = nmos::service_types::registration;

    const auto get_browses = [&](nmos::settings settings)
    {
        settings[nmos::fields::dns_sd_unicast_timeout] = 5;
        auto state = std::make_shared<fake_discovery_state>();
        auto discovery = make_fake_discovery(state);
        BST_CHECK(nmos::experimental::resolve_service(discovery, service, settings).get().empty());
        return state->get_browses();
    };

    // unicast only
    check_browses(get_browses(make_discovery_settings(1)), service, { { unicast_domain, 5 } });
    // mDNS only
    check_browses(get_browses(make_discovery_settings(2)), service, { { mdns_domain, 1 } });
    // with this domain, the browse is mDNS whatever the mode
    for (int mode : { 0, 1, 2 })
    {
        check_browses(get_browses(make_discovery_settings(mode, mdns_domain)), service, { { mdns_domain, 1 } });
    }
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testResolveServiceCancelableToken)
{
    const auto service = nmos::service_types::registration;

    auto settings = make_discovery_settings();
    settings[nmos::fields::dns_sd_unicast_timeout] = 5;
    settings[nmos::fields::discovery_backoff_max] = 20;

    auto state = std::make_shared<fake_discovery_state>();
    auto discovery = make_fake_discovery(state);

    pplx::cancellation_token_source source;
    BST_CHECK(nmos::experimental::resolve_service(discovery, service, settings, source.get_token()).get().empty());
    check_browses(state->get_browses(), service, { { unicast_domain, 20 }, { mdns_domain, 20 } });

    state->browses.clear();

    // explicit timeouts are used even with a cancelable token
    const nmos::experimental::discovery_timeouts timeouts{ std::chrono::seconds(7), std::chrono::seconds(3) };
    BST_CHECK(nmos::experimental::resolve_service(discovery, service, settings, timeouts, source.get_token()).get().empty());
    check_browses(state->get_browses(), service, { { unicast_domain, 7 }, { mdns_domain, 3 } });
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testResolveServicePriorities)
{
    auto state = std::make_shared<fake_discovery_state>();
    state->services = {
        { unicast_domain, register_service_type, "192.0.2.3", 30, std::chrono::milliseconds(0) },
        { unicast_domain, register_service_type, "192.0.2.1", 10, std::chrono::milliseconds(0) },
        { unicast_domain, register_service_type, "192.0.2.2", 20, std::chrono::milliseconds(0) }
    };
    auto discovery = make_fake_discovery(state);

    const std::vector<utility::string_t> expected{ U("192.0.2.1"), U("192.0.2.2"), U("192.0.2.3") };
    BST_CHECK(expected == get_hosts(nmos::experimental::resolve_service(discovery, nmos::service_types::registration, make_discovery_settings()).get()));
}

////////////////////////////////////////////////////////////////////////////////////////////
namespace
{
    typedef std::function<void(nmos::model& model, mdns::service_discovery& discovery, slog::base_gate& gate)> discovery_thread;

    const discovery_thread node_behaviour = [](nmos::model& model, mdns::service_discovery& discovery, slog::base_gate& gate)
    {
        mdns::service_advertiser advertiser(std::unique_ptr<mdns::details::service_advertiser_impl>(new fake_service_advertiser_impl));
        nmos::node_behaviour_thread(model, {}, advertiser, discovery, gate);
    };

    const discovery_thread node_system_behaviour = [](nmos::model& model, mdns::service_discovery& discovery, slog::base_gate& gate)
    {
        nmos::node_system_behaviour_thread(model, {}, {}, discovery, gate);
    };

    const discovery_thread authorization_behaviour = [](nmos::model& model, mdns::service_discovery& discovery, slog::base_gate& gate)
    {
        nmos::experimental::authorization_state authorization_state;
        nmos::experimental::authorization_behaviour_thread(model, authorization_state, {}, {}, {}, {}, {}, discovery, gate);
    };

    // shut down during a first search that never answers
    void check_shutdown_during_search(const discovery_thread& behaviour, const nmos::service_type& service)
    {
        auto state = std::make_shared<fake_discovery_state>();
        state->never_answers = true;
        state->cancel_delay = std::chrono::milliseconds(100);

        discovery_test_gate gate;
        nmos::model model;
        model.settings = make_discovery_settings();
        model.settings[nmos::fields::dns_sd_unicast_timeout] = 10;

        // once the thread has finished, the DNS-SD implementation may be destroyed, so no browse may still be in progress
        int browses_in_progress = -1;
        std::thread thread([&]
        {
            auto discovery = make_fake_discovery(state);
            behaviour(model, discovery, gate);
            browses_in_progress = state->get_browses_in_progress();
        });

        const bool started = state->wait_browses(nmos::service_types::registration == service ? 2 : 1);

        const auto start = std::chrono::steady_clock::now();
        model.controlled_shutdown();
        thread.join();
        const auto elapsed = std::chrono::steady_clock::now() - start;

        BST_REQUIRE(started);
        // usually, not much more than the 100 ms the browse takes to end
        BST_CHECK(elapsed < std::chrono::milliseconds(900));
        BST_CHECK_EQUAL(0, browses_in_progress);
        check_browses(state->get_browses(), service, { { unicast_domain, 10 } });
        BST_CHECK(!gate.has_message("Did not discover"));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testShutdownDuringRegistrationDiscovery)
{
    check_shutdown_during_search(node_behaviour, nmos::service_types::registration);
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testShutdownDuringSystemDiscovery)
{
    check_shutdown_during_search(node_system_behaviour, nmos::service_types::system);
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testShutdownDuringAuthorizationDiscovery)
{
    check_shutdown_during_search(authorization_behaviour, nmos::service_types::authorization);
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testFirstAndBackgroundDiscoveryTimeouts)
{
    auto state = std::make_shared<fake_discovery_state>();

    discovery_test_gate gate;
    nmos::model model;
    model.settings = make_discovery_settings();
    model.settings[nmos::fields::dns_sd_unicast_timeout] = 5;

    std::thread thread([&]
    {
        auto discovery = make_fake_discovery(state);
        node_system_behaviour(model, discovery, gate);
    });

    const bool started = state->wait_browses(4);
    model.controlled_shutdown();
    thread.join();

    BST_REQUIRE(started);
    auto browses = state->get_browses();
    browses.resize(4);
    // the first search, then the search in the background
    check_browses(browses, nmos::service_types::system, { { unicast_domain, 5 }, { mdns_domain, 1 }, { unicast_domain, 30 }, { mdns_domain, 30 } });
    BST_CHECK(gate.has_message("Did not discover"));
}
