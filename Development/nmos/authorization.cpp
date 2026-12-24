#include "nmos/authorization.h"

#include <boost/algorithm/string/predicate.hpp>
#include <boost/algorithm/cxx11/any_of.hpp>
#include "nmos/api_utils.h"
#include "nmos/authorization_utils.h"
#include "nmos/jwt_validator.h"
#include "nmos/slog.h"

namespace nmos
{
    namespace experimental
    {
        struct without_authentication_exception : std::runtime_error
        {
            without_authentication_exception(const std::string& message) : std::runtime_error(message) {}
        };

        bool is_access_token_expired(const utility::string_t& access_token, const issuers& issuers, const web::uri& expected_issuer, slog::base_gate& gate)
        {
            if (access_token.empty())
            {
                // no access token, treat it as expired
                return true;
            }

            try
            {
                const auto& token_issuer = nmos::experimental::jwt_validator::get_token_issuer(access_token);

                // is token from the expected issuer
                if (token_issuer == expected_issuer)
                {
                    // is token expired
                    const auto& issuer = issuers.find(token_issuer);
                    if (issuers.end() != issuer)
                    {
                        issuer->second.jwt_validator.basic_validation(access_token);
                        return false;
                    }
                }
            }
            catch (const std::exception& e)
            {
                slog::log<slog::severities::warning>(gate, SLOG_FLF) << "Test token expiry error: " << e.what();
            }

            // reaching here indicates token validation has failed so treat it as expired
            return true;
        }

        bool is_trusted_issuer(const nmos::settings& settings, const web::uri& token_issuer)
        {
            auto is_same_endpoint = [&](const web::uri& lhs, const web::uri& rhs)
            {
                auto is_secure = [](const web::uri& uri) { return web::is_secure_uri_scheme(uri.scheme()); };
                auto get_port = [](const web::uri& address) {return address.port() > 0 ? address.port() : web::uri_schemes::https == address.scheme() ? 443 : 80; };
                return lhs.host() == rhs.host() && is_secure(lhs) == is_secure(rhs) && get_port(lhs) == get_port(rhs);
            };

            auto is_trusted_discovered_issuer = [&]()
            {
                if (settings.has_array_field(nmos::experimental::fields::authorization_services))
                {
                    const auto authorization_services = nmos::experimental::fields::authorization_services(settings);
                    return boost::algorithm::any_of(authorization_services.as_array(), [&](const web::json::value& service)
                    {
                        return is_same_endpoint(web::uri(nmos::experimental::fields::uri(service)), token_issuer);
                    });
                }
                return false;
            };

            auto is_trusted_fallback_issuer = [&]()
            {
                if (settings.has_field(nmos::experimental::fields::authorization_address))
                {
                    return is_same_endpoint(web::uri_builder()
                        .set_scheme(nmos::http_scheme(settings))
                        .set_host(nmos::experimental::fields::authorization_address(settings))
                        .set_port(nmos::experimental::fields::authorization_port(settings))
                        .to_uri(), token_issuer);
                }
                return false;
            };

            return is_trusted_discovered_issuer() || is_trusted_fallback_issuer();
        }

        utility::string_t get_client_id(const web::http::http_headers& headers, slog::base_gate& gate)
        {
            try
            {
                const auto header = headers.find(web::http::header_names::authorization);
                if (headers.end() == header)
                {
                    throw without_authentication_exception{ "missing Authorization header" };
                }

                const auto& token = header->second;
                const utility::string_t scheme{ U("Bearer ") };
                if (!boost::algorithm::starts_with(token, scheme))
                {
                    throw without_authentication_exception{ "unsupported authentication scheme" };
                }

                const auto access_token = token.substr(scheme.length());
                return jwt_validator::get_client_id(access_token);
            }
            catch (const std::exception& e)
            {
                slog::log<slog::severities::error>(gate, SLOG_FLF) << "Failed to get client_id from header: " << e.what();
            }
            return{};
        }

        namespace details
        {
            authorization_error validate_authorization(const utility::string_t& access_token, const web::http::http_request& request, const scope& scope, const utility::string_t& audience, web::uri& token_issuer, validate_authorization_token_handler access_token_validation, slog::base_gate& gate)
            {
                if (access_token.empty())
                {
                    slog::log<slog::severities::error>(gate, SLOG_FLF) << "Missing access token";
                    return{ authorization_error::without_authentication, "Missing access token" };
                }

                try
                {
                    // extract the token issuer from the token
                    token_issuer = nmos::experimental::jwt_validator::get_token_issuer(access_token);
                }
                catch (const std::exception& e)
                {
#if defined (NDEBUG)
                    slog::log<slog::severities::error>(gate, SLOG_FLF) << "Unable to extract token issuer from access token: " << e.what();
#else
                    slog::log<slog::severities::error>(gate, SLOG_FLF) << "Unable to extract token issuer from access token: " << e.what() << "; access_token: " << access_token;
#endif
                    return{ authorization_error::failed, e.what() };
                }

                if (access_token_validation)
                {
                    try
                    {
                        // do basic access token token validation
                        const auto result = access_token_validation(access_token);

                        if (result)
                        {
                            // do AMWA IS-10 registered claims validation
                            nmos::experimental::jwt_validator::registered_claims_validation(access_token, request.method(), request.relative_uri(), scope, audience);

                            return authorization_error{ authorization_error::succeeded };
                        }
                        return result;
                    }
                    catch (const insufficient_scope_exception& e)
                    {
                        // validator can decode the token, but insufficient scope
#if defined (NDEBUG)
                        slog::log<slog::severities::error>(gate, SLOG_FLF) << "Insufficient scope error: " << e.what();
#else
                        slog::log<slog::severities::error>(gate, SLOG_FLF) << "Insufficient scope error: " << e.what() << "; access_token: " << access_token;
#endif
                        return authorization_error{ authorization_error::insufficient_scope, e.what() };
                    }
                    catch (const std::exception& e)
                    {
                        // validator can decode the token, with general failure
#if defined (NDEBUG)
                        slog::log<slog::severities::error>(gate, SLOG_FLF) << "Unexpected exception: " << e.what();
#else
                        slog::log<slog::severities::error>(gate, SLOG_FLF) << "Unexpected exception: " << e.what() << "; access_token: " << access_token;
#endif
                        return authorization_error{ authorization_error::failed, e.what() };
                    }
                }
                else
                {
                    std::string error{ "Access token validation callback is not set up to validate the access token" };
                    slog::log<slog::severities::error>(gate, SLOG_FLF) << error;
                    return{ authorization_error::failed, error };
                }
            }
        }

        authorization_error validate_authorization(const web::http::http_request& request, const scope& scope, const utility::string_t& audience, web::uri& token_issuer, validate_authorization_token_handler access_token_validation, slog::base_gate& gate)
        {
            try
            {
                const auto& headers = request.headers();

                const auto header = headers.find(web::http::header_names::authorization);
                if (headers.end() == header)
                {
                    throw without_authentication_exception{ "missing Authorization header" };
                }

                const auto& token = header->second;
                const utility::string_t scheme{ U("Bearer ") };
                if (!boost::algorithm::starts_with(token, scheme))
                {
                    throw without_authentication_exception{ "unsupported authentication scheme" };
                }

                const auto access_token = token.substr(scheme.length());
                return details::validate_authorization(access_token, request, scope, audience, token_issuer, access_token_validation, gate);
            }
            catch (const without_authentication_exception& e)
            {
                return{ authorization_error::without_authentication, e.what() };
            }
        }

        // RFC 6750 defines two methods of sending bearer access tokens which are applicable to WebSocket
        // Clients SHOULD use the "Authorization Request Header Field" method.
        // Clients MAY use "URI Query Parameter".
        // See https://tools.ietf.org/html/rfc6750#section-2
        authorization_error ws_validate_authorization(const web::http::http_request& request, const scope& scope, const utility::string_t& audience, web::uri& token_issuer, validate_authorization_token_handler access_token_validation, slog::base_gate& gate)
        {
            auto result = validate_authorization(request, scope, audience, token_issuer, access_token_validation, gate);

            if (!result)
            {
                result = { authorization_error::without_authentication, "missing access token" };

                // test "URI Query Parameter"
                const auto& query = request.request_uri().query();
                if (!query.empty())
                {
                    auto querys = web::uri::split_query(query);
                    auto found = querys.find(U("access_token"));
                    if (querys.end() != found)
                    {
                        result = details::validate_authorization(found->second, request, scope, audience, token_issuer, access_token_validation, gate);
                    }
                }
            }
            return result;
        }
    }
}
