// The first "test" is of course whether the header compiles standalone
#include "nmos/node_behaviour.h"

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>
#include "bst/test/test.h"
#include "mdns/service_advertiser_impl.h"
#include "mdns/service_discovery_impl.h"
#include "nmos/id.h"
#include "nmos/mdns.h"
#include "nmos/model.h"
#include "nmos/node_resource.h"
#include "nmos/settings.h"
#include "nmos/slog.h"

namespace
{
    class null_gate : public slog::base_gate
    {
    public:
        bool pertinent(slog::severity) const override { return false; }
        void log(const slog::log_message&) const override {}
    };

    struct advertisement
    {
        std::string name;
        std::string type;
        std::string domain;
        mdns::txt_records txt_records;
    };

    struct advertiser_event
    {
        std::string operation;
        advertisement advertised;
    };

    // a DNS-SD advertiser which records what it is asked to do
    class recording_advertiser_impl : public mdns::details::service_advertiser_impl
    {
    public:
        pplx::task<void> open() override { return pplx::task_from_result(); }
        pplx::task<void> close() override { return pplx::task_from_result(); }

        pplx::task<bool> register_address(const std::string&, const std::string&, const std::string&, std::uint32_t) override
        {
            return pplx::task_from_result(true);
        }

        pplx::task<bool> register_service(const std::string& name, const std::string& type, std::uint16_t, const std::string& domain, const std::string&, const mdns::txt_records& txt_records) override
        {
            std::lock_guard<std::mutex> lock(mutex);
            advertisements.push_back({ name, type, domain, txt_records });
            record("register", advertisements.back());
            return pplx::task_from_result(true);
        }

        pplx::task<bool> update_record(const std::string& name, const std::string& type, const std::string& domain, const mdns::txt_records& txt_records) override
        {
            std::lock_guard<std::mutex> lock(mutex);
            const auto found = find(name, type, domain);
            if (advertisements.end() == found) return pplx::task_from_result(false);
            found->txt_records = txt_records;
            record("update", *found);
            return pplx::task_from_result(true);
        }

        pplx::task<bool> unregister_service(const std::string& name, const std::string& type, const std::string& domain) override
        {
            std::lock_guard<std::mutex> lock(mutex);
            const auto found = find(name, type, domain);
            if (advertisements.end() == found) return pplx::task_from_result(false);
            record("unregister", *found);
            advertisements.erase(found);
            return pplx::task_from_result(true);
        }

        // wait until the specified operation has been done on the specified service type the specified number of times, and return the last one
        advertisement wait_for(const std::string& operation, const std::string& type, size_t count = 1)
        {
            std::unique_lock<std::mutex> lock(mutex);
            std::vector<advertiser_event> matching;
            const bool done = condition.wait_for(lock, std::chrono::seconds(10), [&]
            {
                matching.clear();
                std::copy_if(events.begin(), events.end(), std::back_inserter(matching), [&](const advertiser_event& e)
                {
                    return e.operation == operation && e.advertised.type == type;
                });
                return matching.size() >= count;
            });
            BST_REQUIRE(done);
            return matching.back().advertised;
        }

        size_t count(const std::string& operation, const std::string& type)
        {
            std::lock_guard<std::mutex> lock(mutex);
            return std::count_if(events.begin(), events.end(), [&](const advertiser_event& e)
            {
                return e.operation == operation && e.advertised.type == type;
            });
        }

    private:
        std::vector<advertisement>::iterator find(const std::string& name, const std::string& type, const std::string& domain)
        {
            return std::find_if(advertisements.begin(), advertisements.end(), [&](const advertisement& a)
            {
                return a.name == name && a.type == type && a.domain == domain;
            });
        }

        void record(const std::string& operation, const advertisement& advertised)
        {
            events.push_back({ operation, advertised });
            condition.notify_all();
        }

        std::mutex mutex;
        std::condition_variable condition;
        std::vector<advertisement> advertisements;
        std::vector<advertiser_event> events;
    };

    // a DNS-SD browser which finds a Registration API at 127.0.0.1:1, where nothing answers, only when told there is one
    class test_discovery_impl : public mdns::details::service_discovery_impl
    {
    public:
        std::atomic<bool> registry{ false };

        pplx::task<bool> browse(const mdns::browse_handler& handler, const std::string& type, const std::string& domain, std::uint32_t, const std::chrono::steady_clock::duration&, const pplx::cancellation_token&) override
        {
            // "_nmos-register._tcp", or for v1.2, "_nmos-registration._tcp"
            if (registry && ("_nmos-register._tcp" == type || nmos::service_types::registration == type))
            {
                handler({ "registry", type, !domain.empty() ? domain : "local." });
            }
            return pplx::task_from_result(true);
        }

        pplx::task<bool> resolve(const mdns::resolve_handler& handler, const std::string&, const std::string&, const std::string&, std::uint32_t, const std::chrono::steady_clock::duration&, const pplx::cancellation_token&) override
        {
            const auto records = nmos::make_txt_records(nmos::service_types::registration, 100, { nmos::is04_versions::v1_3 }, nmos::service_protocols::http, false);
            mdns::resolve_result resolved("registry.local.", 1, mdns::make_txt_records(records));
            resolved.ip_addresses = { "127.0.0.1" };
            handler(resolved);
            return pplx::task_from_result(true);
        }

        pplx::task<bool> getaddrinfo(const mdns::address_handler&, const std::string&, std::uint32_t, const std::chrono::steady_clock::duration&, const pplx::cancellation_token&) override
        {
            return pplx::task_from_result(false);
        }
    };

    nmos::settings make_settings(const std::vector<utility::string_t>& is04_versions)
    {
        nmos::settings settings = web::json::value_of({
            { nmos::fields::is04_versions, web::json::value_from_elements(is04_versions) },
            { nmos::fields::pri, 100 },
            { nmos::fields::domain, U("local.") },
            { nmos::fields::host_name, U("test-host.local.") },
            { nmos::fields::host_address, U("127.0.0.1") }
        });
        nmos::insert_node_default_settings(settings);
        return settings;
    }

    bool has_ver_records(const advertisement& advertised)
    {
        const auto records = mdns::parse_txt_records(advertised.txt_records);
        return records.end() != std::find_if(records.begin(), records.end(), [](const mdns::structured_txt_record& record)
        {
            return "ver_slf" == record.first;
        });
    }

    int ver_self(const advertisement& advertised)
    {
        return nmos::parse_ver_records(mdns::parse_txt_records(advertised.txt_records)).self;
    }

    // runs the node behaviour with the recording advertiser and the test browser
    struct node_behaviour_fixture
    {
        explicit node_behaviour_fixture(const std::vector<utility::string_t>& is04_versions)
            : advertiser_impl(new recording_advertiser_impl)
            , discovery_impl(new test_discovery_impl)
            , advertiser(std::unique_ptr<mdns::details::service_advertiser_impl>(advertiser_impl))
            , discovery(std::unique_ptr<mdns::details::service_discovery_impl>(discovery_impl))
        {
            model.settings = make_settings(is04_versions);
            thread = std::thread([this] { nmos::node_behaviour_thread(model, {}, {}, advertiser, discovery, gate); });
        }

        ~node_behaviour_fixture()
        {
            model.controlled_shutdown();
            thread.join();
        }

        void insert_node()
        {
            auto lock = model.write_lock();
            nmos::insert_resource(model.node_resources, nmos::make_node(nmos::make_id(), model.settings));
            model.notify();
        }

        null_gate gate;
        nmos::node_model model;
        recording_advertiser_impl* advertiser_impl;
        test_discovery_impl* discovery_impl;
        mdns::service_advertiser advertiser;
        mdns::service_discovery discovery;
        std::thread thread;
    };
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testPeerToPeerNodeAdvertisementV1_3)
{
    // a Node which supports only v1.3 advertises its Node API only in peer-to-peer operation
    node_behaviour_fixture fixture({ U("v1.3") });
    auto& advertiser = *fixture.advertiser_impl;

    // with no Registration API, the Node adopts peer-to-peer operation, and registers the advertisement with the 'ver_' TXT records
    const auto registered = advertiser.wait_for("register", nmos::service_types::node);
    BST_REQUIRE_EQUAL("local.", registered.domain);
    BST_REQUIRE(std::set<nmos::api_version>{ nmos::is04_versions::v1_3 } == nmos::parse_api_ver_record(mdns::parse_txt_records(registered.txt_records)));
    BST_REQUIRE(has_ver_records(registered));
    BST_REQUIRE_EQUAL(0, ver_self(registered));

    // a change to the resources updates the 'ver_' TXT records of that advertisement
    fixture.insert_node();
    BST_REQUIRE_EQUAL(1, ver_self(advertiser.wait_for("update", nmos::service_types::node)));

    // once a Registration API is found, the advertisement is withdrawn
    fixture.discovery_impl->registry = true;
    advertiser.wait_for("unregister", nmos::service_types::node);

    // when that Registration API can't be used and there is none any more, the Node adopts peer-to-peer operation, and advertises again
    fixture.discovery_impl->registry = false;
    BST_REQUIRE(has_ver_records(advertiser.wait_for("register", nmos::service_types::node, 2)));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testPeerToPeerNodeAdvertisementV1_2)
{
    // a Node which also supports v1.2 advertises its Node API from the start, and only updates the 'ver_' TXT records
    node_behaviour_fixture fixture({ U("v1.2"), U("v1.3") });
    auto& advertiser = *fixture.advertiser_impl;

    BST_REQUIRE(!has_ver_records(advertiser.wait_for("register", nmos::service_types::node)));

    // with no Registration API, the Node adopts peer-to-peer operation, and adds the 'ver_' TXT records
    BST_REQUIRE(has_ver_records(advertiser.wait_for("update", nmos::service_types::node)));

    // once a Registration API is found, the 'ver_' TXT records are withdrawn, but not the advertisement
    fixture.discovery_impl->registry = true;
    BST_REQUIRE(!has_ver_records(advertiser.wait_for("update", nmos::service_types::node, 2)));
    BST_REQUIRE_EQUAL(0, advertiser.count("unregister", nmos::service_types::node));
    BST_REQUIRE_EQUAL(1, advertiser.count("register", nmos::service_types::node));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testPeerToPeerNodeAdvertisementUnicastDomain)
{
    // in a unicast DNS domain, the peer-to-peer advertisement is made via mDNS only, and updated there
    auto impl = new recording_advertiser_impl;
    mdns::service_advertiser advertiser{ std::unique_ptr<mdns::details::service_advertiser_impl>(impl) };

    auto settings = make_settings({ U("v1.3") });
    settings[nmos::fields::domain] = web::json::value::string(U("example.com"));
    settings[nmos::fields::host_name] = web::json::value::string(U("test-host.example.com"));

    BST_REQUIRE(nmos::experimental::register_peer_to_peer_service(advertiser, nmos::service_types::node, settings));
    BST_REQUIRE_EQUAL("", impl->wait_for("register", nmos::service_types::node).domain);

    nmos::experimental::update_service(advertiser, nmos::service_types::node, settings);
    BST_REQUIRE_EQUAL("", impl->wait_for("update", nmos::service_types::node).domain);

    BST_REQUIRE(nmos::experimental::unregister_peer_to_peer_service(advertiser, nmos::service_types::node, settings));
    BST_REQUIRE(!nmos::experimental::unregister_peer_to_peer_service(advertiser, nmos::service_types::node, settings));

    // other services, and the Node API of a Node which also supports v1.2, are not advertised this way
    BST_REQUIRE(!nmos::experimental::register_peer_to_peer_service(advertiser, nmos::service_types::registration, settings));
    BST_REQUIRE(!nmos::experimental::register_peer_to_peer_service(advertiser, nmos::service_types::node, make_settings({ U("v1.2"), U("v1.3") })));
    BST_REQUIRE_EQUAL(1, impl->count("register", nmos::service_types::node));
}
