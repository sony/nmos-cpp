#ifndef MDNS_SERVICE_DISCOVERY_IMPL_H
#define MDNS_SERVICE_DISCOVERY_IMPL_H

#include <algorithm>
#include "mdns/service_discovery.h"

namespace mdns
{
    namespace details
    {
        // how long a browse operation waits after the last reply, once it has had enough, in case more replies are on their way
        // because the kDNSServiceFlagsMoreComing flag alone isn't sufficient; e.g. the Avahi compatibility layer never sets it
        const std::chrono::milliseconds browse_quiet_period(250);

        // get the time at which a browse operation should stop waiting for replies
        // had_enough and more_coming are as indicated by the last reply, and last_reply is the time at which it had been handled
        // latest_timeout is the limit specified for the operation, and earliest_timeout is the minimum, which takes precedence
        // over a shorter limit until the first reply
        inline std::chrono::steady_clock::time_point browse_timeout(bool had_enough, bool more_coming, const std::chrono::steady_clock::time_point& latest_timeout, const std::chrono::steady_clock::time_point& earliest_timeout, const std::chrono::steady_clock::time_point& last_reply)
        {
            if (more_coming) return (std::max)(earliest_timeout, latest_timeout);
            if (!had_enough) return latest_timeout;
            return (std::min)((std::max)(earliest_timeout, last_reply + browse_quiet_period), latest_timeout);
        }

        class service_discovery_impl
        {
        public:
            virtual ~service_discovery_impl() {}

            virtual pplx::task<bool> browse(const browse_handler& handler, const std::string& type, const std::string& domain, std::uint32_t interface_id, const std::chrono::steady_clock::duration& timeout, const pplx::cancellation_token& token) = 0;
            virtual pplx::task<bool> resolve(const resolve_handler& handler, const std::string& name, const std::string& type, const std::string& domain, std::uint32_t interface_id, const std::chrono::steady_clock::duration& timeout, const pplx::cancellation_token& token) = 0;
            virtual pplx::task<bool> getaddrinfo(const address_handler& handler, const std::string& host_name, std::uint32_t interface_id, const std::chrono::steady_clock::duration& timeout, const pplx::cancellation_token& token) = 0;
        };
    }
}

#endif
