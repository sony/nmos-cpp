#ifndef NMOS_DISCOVERY_UTILS_H
#define NMOS_DISCOVERY_UTILS_H

#include <utility>
#include "pplx/pplxtasks.h"
#include "nmos/model.h"

// Utility function shared by the threads that use DNS Service Discovery to find e.g. a Registration API
namespace nmos
{
    namespace details
    {
        // Start a search for services and wait for it to complete, without holding the model lock.
        // start_search is called with the model locked, with a cancellation token, and returns the task, a pplx::task<Services>.
        // If the specified token is cancelable, it is used for the search, and the caller is responsible for cancelling it; as usual
        // in that case, pplx::task_canceled is thrown.
        // Otherwise, the search is cancelled if the model is shut down, and false is returned once it has ended, so that everything
        // it uses may safely be destroyed.
        template <typename Services, typename StartSearch>
        bool discover_services(nmos::base_model& model, Services& services, StartSearch start_search, const pplx::cancellation_token& token)
        {
            if (token.is_cancelable())
            {
                services = with_read_lock(model.mutex, [&] { return start_search(token); }).get();
                return true;
            }

            pplx::cancellation_token_source cancellation_source;
            pplx::task<Services> search = with_read_lock(model.mutex, [&] { return start_search(cancellation_source.get_token()); });

            // the continuation uses the local state by reference, so it must always be waited for
            // note, it takes a task, so that it runs even if the search is cancelled or fails
            bool search_done(false);
            auto notified = search.then([&](pplx::task<Services>)
            {
                auto lock = model.write_lock(); // in order to update local state

                search_done = true;

                model.notify();
            });

            bool shutdown(false);
            {
                auto lock = model.read_lock();
                model.wait(lock, [&] { return search_done || model.shutdown; });
                shutdown = model.shutdown;
            }

            if (shutdown) cancellation_source.cancel();

            // wait without the lock since it is also used by the continuation
            notified.wait();

            if (shutdown)
            {
                // the result no longer matters, but any exception must be observed, and must not leave the thread
                try { search.wait(); } catch (...) {}
                return false;
            }

            services = search.get();
            return true;
        }
    }
}

#endif
