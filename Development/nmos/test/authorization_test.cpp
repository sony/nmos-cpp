// The first "test" is of course whether the header compiles standalone
#include "nmos/authorization.h"

#include "bst/test/test.h"
#include "cpprest/basic_utils.h" // for utility::us2s, utility::s2us
#include "nmos/log_gate.h" // for nmos::experimental::log_gate
#include "nmos/log_model.h" // for nmos::experimental::log_model
#include "nmos/api_utils.h" // for nmos::experimental::details::make_validate_authorization_handler
#include "nmos/authorization_state.h"
#include "nmos/json_fields.h"
#include "nmos/jwk_utils.h" // for nmos::experimental::rsa_private_key_to_jwk
#include "nmos/model.h"
#include "nmos/scope.h"
#include "nmos/settings.h"
#include "nmos/slog.h"

namespace
{
    using web::json::value;
    using web::json::value_of;

    // this is the private key (rsa.mocks.testsuite.nmos.tv.key.pem) from the nmos-testing
    // https://github.com/AMWA-TV/nmos-testing/blob/master/test_data/BCP00301/ca/intermediate/private/rsa.mocks.testsuite.nmos.tv.key.pem
    // (same fixture as used in nmos/test/jwt_validation_test.cpp)
    const auto test_private_key = utility::s2us(R"(-----BEGIN RSA PRIVATE KEY-----
MIIEpAIBAAKCAQEA6F36+0gzW9XURoRGzRfFmIZQnCQJS7+sQrUmhPjm+X/gsNAm
zcGlgpG37jr4YbabBotlpOyRmpYfsts/9Ts1UFdqGx/aaONAmldc16arEYwSLNFW
KQ18rac0qGKAiUn2swpDIje8tTKHBE7XVLd5XVtcWrhGqX9liUFSKCb+TBuraMne
na5gA3ruXZZcn+wdHM777QQq6D1Hf9g62stePPzUeNPX+Ttulr+ju8OvQy6MK2Ij
6IHNzPT7McHUE0Z7sk7czWG60kCthRqv16OwuzR3Bhn5blPwRGXjbJJfkN6a7ck+
4bt3LetDw/1idPArF2ONFgMO21ZJp1qm7ZnbcQIDAQABAoIBAQCKdW2XC7emsixx
9GHn1ZFlSCuCTqrHWyf++8g/Fb0z0DIHyZBFrGy996xcpQDZ4KBRbwCbHGfKcEfl
IGXk72nePKg6D2nqc/dLwGDPEz3+D7PIxtgLUEEJjIeBCmjC5bK9jpDgM8wbQEdZ
ls0Sat1Ddqv6VrGsUAAloCmfSVTf7b402o2JpJMlcqjGpZKMVZbSKlTavi6wDm9B
9BMTEER6EypK+B+jtp2CK4Jw8Tnwx7RkVVS731N0vmMqInQCzMhvO1wyeDWZkN3u
7Pzan7xiL9cL0K6icnsgHWsyC9Vq8vxMkQWuqnJ2t8u8FZik4OjD0K4uvtRuSQxU
/Exf0qPRAoGBAPPrKCtb/EMNvUdV2e3d82NsZmaQnOgoqkrpjPol8I/2YJeb7Imi
bx1Ky2qA9opydnm8br3WKGNBJGlPLhenlekaVcIOC+897ijqvy0x7ZhvUVam7N97
Q9iYbI5iArPlDixBUnNDfsQh8ZRJy5NQz2Z6pNILToQMx83A0tKO4WbNAoGBAPPg
WlqUJNfEIuu67DHo7iFulV04CiL43LVGA0QsZiw75qJQvlsusj6pJbUN29rtihp/
F6F09rbHqvEUv8MSp2SywqNpYgcDZxlcxnwj5RQONhkoChXYSGM6FnTVIHxa0Wai
C5JOHwIwy8mHn+roQLIe9g8vkSDKQnLrUYwj7981AoGBAOyKuOrLiqhwM4VxUSUn
H7fkUK3YQgG2Jeb99LRFhLPnpyZ/lHSo7H6IoRnItM3wUMqfnPlGLOaMLsZdfgJ8
h5mF63KD8rjw4vwVIo6uo443LbcNrBrRzCrJLkUp8RsJ36O1OUMESnPjwwYeRmi3
blogR6RWSK8wQbdb7lc5LodlAoGAMuQidrxrY8s+Lkr3dwLQjpFxAd7r3phoFjvh
+pv5RknJux12W7jG4WSSxdF6i5j+NMFIwRyTT1kjRuO5kI+X9t+G1mrrVeNT5GsD
0Gv9Jc5BY8aDNEPJ90rr3L2M5eZdxDkUiRdcSSy9mfR/XpnQxlrHpiua8WjDrQ+G
GOR27fECgYAQkxp8abfj4q57nWHt4Nmr5WDXrCIPNNBQvd596DGOFiSp7IsyPuzt
rKZp5TDgbxdcDIN0Jag78tzY5Ms6SHXpNe648tJBmnSHCFrx8dL95sdGKf4/DtOv
LWWWvv8Ld9XO7GPVLVFgg9wCgkIF9lUgjfhzoalCA1i1L90jcy8WDQ==
-----END RSA PRIVATE KEY-----
)");

    const auto test_public_key = utility::s2us(R"(-----BEGIN PUBLIC KEY-----
MIIBIjANBgkqhkiG9w0BAQEFAAOCAQ8AMIIBCgKCAQEA6F36+0gzW9XURoRGzRfF
mIZQnCQJS7+sQrUmhPjm+X/gsNAmzcGlgpG37jr4YbabBotlpOyRmpYfsts/9Ts1
UFdqGx/aaONAmldc16arEYwSLNFWKQ18rac0qGKAiUn2swpDIje8tTKHBE7XVLd5
XVtcWrhGqX9liUFSKCb+TBuraMnena5gA3ruXZZcn+wdHM777QQq6D1Hf9g62ste
PPzUeNPX+Ttulr+ju8OvQy6MK2Ij6IHNzPT7McHUE0Z7sk7czWG60kCthRqv16Ow
uzR3Bhn5blPwRGXjbJJfkN6a7ck+4bt3LetDw/1idPArF2ONFgMO21ZJp1qm7Znb
cQIDAQAB
-----END PUBLIC KEY-----
)");

    const utility::string_t key_id{ U("test_key") };

    // the trusted issuer is the authorization server that this resource server has actually
    // discovered/configured, matching the 'iss' claim embedded in the valid tokens below
    const web::uri trusted_issuer{ U("https://nmos-mocks.local:5011") };

    // a rogue issuer that an attacker controls; it is syntactically valid, but must never be
    // trusted just because a presented access token happens to claim this as its 'iss'
    const web::uri rogue_issuer{ U("https://attacker.example.com") };

    // valid token (expired at 00:00:00 1/1/2123), issued by trusted_issuer, same fixture as
    // used by nmos/test/jwt_validation_test.cpp::testAccessTokenStandardClaim
    const utility::string_t trusted_issuer_token = U("eyJ0eXAiOiJKV1QiLCJhbGciOiJSUzUxMiJ9.eyJpc3MiOiJodHRwczovL25tb3MtbW9ja3MubG9jYWw6NTAxMSIsInN1YiI6InRlc3RAdGVzdHN1aXRlLm5tb3MudHYiLCJhdWQiOlsiaHR0cHM6Ly8qLnRlc3RzdWl0ZS5ubW9zLnR2IiwiaHR0cHM6Ly8qLmxvY2FsIl0sImV4cCI6NDgyODIwNDgwMCwiaWF0IjoxNjk2ODY4MjcyLCJzY29wZSI6InJlZ2lzdHJhdGlvbiIsImNsaWVudF9pZCI6IjQ1OGY2ZDA2LTQ2YjEtNDlmZC1iNzc4LTdjMzA0Mjg4ODljNiIsIngtbm1vcy1yZWdpc3RyYXRpb24iOnsicmVhZCI6WyIqIl0sIndyaXRlIjpbIioiXX19.ybx4VU2E6tuFbWFbCUwKyKm_MPmAXZv70x_2eyuS_Z4qF8rgB0M_yXIJMt_5padA-NPRTd8XIvnq7TLJTYMUV9-F45oQLBBWgiBQh2shsmjYg-1fHCHLxXXdlVLzxennbE38Sm60Jo-u3ZC9yFiYBMaOL5ai6f8bhzNdYaz0xbI8XZaki1pICKgVfpq1XKbXBhUD0quRwfl4PjzKfu0rtAxYc_5IxDWkxJx7BYSHR_lkMaOINda8mkSnim9V7wqkGylOc6b38OoXORtfGJCdmhc_oR9n2jwj_42r4HPo6rEul9_yYUwcYOBG65RLEB3-cbwbj8DNPguHu_TnbzBJsA");

    // the same token payload, but re-signed with the 'iss' claim pointed at the rogue issuer
    // instead of nmos-mocks.local:5011. In a real attack the attacker would sign this with
    // their own private key (which they control); the resource server would never possess a
    // matching jwt_validator for this issuer until it autonomously fetched it, which is the
    // bypass this allow-list is meant to prevent
    // HEADER: { "typ": "JWT", "alg": "RS512" }
    // PAYLOAD: { "iss": "https://attacker.example.com", "sub": "test@testsuite.nmos.tv", "aud": [ "https://*.testsuite.nmos.tv", "https://*.local" ], "exp": 4828204800, "iat": 1696868272, "scope": "registration", "client_id": "458f6d06-46b1-49fd-b778-7c30428889c6", "x-nmos-registration": { "read": [ "*" ], "write": [ "*" ] } }
    const utility::string_t rogue_issuer_token = U("eyJ0eXAiOiJKV1QiLCJhbGciOiJSUzUxMiJ9.eyJpc3MiOiJodHRwczovL2F0dGFja2VyLmV4YW1wbGUuY29tIiwic3ViIjoidGVzdEB0ZXN0c3VpdGUubm1vcy50diIsImF1ZCI6WyJodHRwczovLyoudGVzdHN1aXRlLm5tb3MudHYiLCJodHRwczovLyoubG9jYWwiXSwiZXhwIjo0ODI4MjA0ODAwLCJpYXQiOjE2OTY4NjgyNzIsInNjb3BlIjoicmVnaXN0cmF0aW9uIiwiY2xpZW50X2lkIjoiNDU4ZjZkMDYtNDZiMS00OWZkLWI3NzgtN2MzMDQyODg4OWM2IiwieC1ubW9zLXJlZ2lzdHJhdGlvbiI6eyJyZWFkIjpbIioiXSwid3JpdGUiOlsiKiJdfX0.SCH4jcBKFSSEIaNaBmOrHMGUzjwsx4eiktA7U8Gdv2jw--m9656MXBqXNDzZwTiG_82eL9zDGzw6LJSZIO0awYKu7Wpuae9UmDMJT2Jdk12pznKPVWMDOWm6jiFWfR3mJ0-u0lzrBxQ0oN0e7UpYRKNnzLAWA6r9fggwrXtjwYA_SYFB_GzY8FNRVx3zDnoN7Sf8HROwDwFzZU_NnlJysRB0DeEEA5pzDIx-iZN2XR5LlsqLfV3VYwVrJOt2PDV3bX5QAbQtJeoGJwixI14dCWysCDddBSOpGKSPLHkLzmCU1DJegYWQk9U6EEITEH6KApd7xgL4wC5MvvOLr2HZNQ");

    const auto jwk1 = nmos::experimental::rsa_private_key_to_jwk(test_private_key, key_id, jwk::public_key_uses::signing, jwk::algorithms::RS512);
    const auto pems = value_of({
        value_of({
            { U("jwk"), jwk1 },
            { U("pem"), test_public_key }
        })
    });

    // a no-op token json validator, since schema validation is not the focus of this test
    const nmos::experimental::jwt_validator trusted_issuer_jwt_validator(pems, [](const web::json::value&) {});

    // minimal gate that discards all log output
    slog::base_gate& null_gate()
    {
        static std::ostream null_ostream(nullptr);
        static nmos::experimental::log_model log_model;
        static nmos::experimental::log_gate gate(null_ostream, null_ostream, log_model);
        return gate;
    }

    web::http::http_request make_bearer_request(const utility::string_t& access_token)
    {
        web::http::http_request req;
        req.set_method(web::http::methods::POST);
        req.set_request_uri(web::uri{ U("/x-nmos/registration/v1.3/health/nodes/88888888-4444-4444-4444-cccccccccccc") });
        req.headers().add(web::http::header_names::authorization, U("Bearer ") + access_token);
        return req;
    }
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testIsTrustedIssuerNoMatchingKeys)
{
    using web::json::value;
    using web::json::value_of;

    // simulate settings as they would be when the resource server has discovered/configured
    // one or more trusted Authorization APIs, used to validate the 'iss' claim of an incoming
    // access token before triggering an autonomous fetch of that issuer's metadata/public keys
    // (see nmos::experimental::details::request_token_issuer_metadata/request_token_issuer_public_keys)
    nmos::settings settings;
    settings[nmos::experimental::fields::client_secure] = value::boolean(true);
    settings[nmos::experimental::fields::authorization_services] = value_of({
        value_of({
            { nmos::experimental::fields::uri, value::string(U("https://authserver.example.com/v1.0")) }
        }),
        value_of({
            { nmos::experimental::fields::uri, value::string(U("https://authserver.example.com:8443/v1.0")) }
        })
    });
    settings[nmos::experimental::fields::authorization_address] = value::string(U("fallback.example.com"));

    // good cases

    // token issuer matches the authority of the first discovered/configured authorization service
    {
        const web::uri trusted_iss{ U("https://authserver.example.com") };
        BST_REQUIRE(nmos::experimental::is_trusted_issuer(settings, trusted_iss));
    }

    // token issuer matches the authority of the second discovered/configured authorization service, including default port
    {
        const web::uri trusted_iss{ U("https://authserver.example.com:443") };
        BST_REQUIRE(nmos::experimental::is_trusted_issuer(settings, trusted_iss));
    }

    // token issuer matches the authority of the second discovered/configured authorization service, including port
    {
        const web::uri trusted_iss{ U("https://authserver.example.com:8443") };
        BST_REQUIRE(nmos::experimental::is_trusted_issuer(settings, trusted_iss));
    }

    // token issuer matches the fallback authorization_address
    {
        const web::uri trusted_iss{ U("https://fallback.example.com") };
        BST_REQUIRE(nmos::experimental::is_trusted_issuer(settings, trusted_iss));
    }

    // bad cases

    // an attacker-controlled issuer must not be trusted, even though it's a syntactically valid uri
    // this is the scenario at the heart of the "no matching public keys" (no_matching_keys) code path;
    // without this check, the resource server would autonomously fetch and trust the rogue issuer's
    // metadata and JWKS, resulting in an authentication bypass
    {
        const web::uri rogue_iss{ U("https://attacker.example.com") };
        BST_REQUIRE(!nmos::experimental::is_trusted_issuer(settings, rogue_iss));
    }

    // an issuer with the right host but wrong port must not be trusted
    {
        const web::uri wrong_port_iss{ U("https://authserver.example.com:9999") };
        BST_REQUIRE(!nmos::experimental::is_trusted_issuer(settings, wrong_port_iss));
    }

    // mismatch scheme must not be trusted
    {
        const web::uri mismatched_scheme_iss{ U("http://authserver.example.com") };
        BST_REQUIRE(!nmos::experimental::is_trusted_issuer(settings, mismatched_scheme_iss));
    }

    // mismatch scheme must still not be trusted
    {
        const web::uri mismatched_scheme_iss{ U("http://authserver.example.com:443") };
        BST_REQUIRE(!nmos::experimental::is_trusted_issuer(settings, mismatched_scheme_iss));
    }

    // mismatch scheme for the authorization_address fallback path
    {
        const web::uri mismatched_scheme_iss{ U("http://fallback.example.com") };
        BST_REQUIRE(!nmos::experimental::is_trusted_issuer(settings, mismatched_scheme_iss));
    }

    // empty issuer must not be trusted
    {
        const web::uri empty_iss{};
        BST_REQUIRE(!nmos::experimental::is_trusted_issuer(settings, empty_iss));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testIsTrustedIssuerEmptySettings)
{
    using web::json::value;

    // when no Authorization APIs have been discovered or configured at all,
    // no issuer should ever be considered trusted
    nmos::settings settings;
    settings[nmos::experimental::fields::client_secure] = value::boolean(true);

    const web::uri any_iss{ U("https://authserver.example.com") };
    BST_REQUIRE(!nmos::experimental::is_trusted_issuer(settings, any_iss));
}

////////////////////////////////////////////////////////////////////////////////////////////
// Full request-level regression test for the "no matching public keys" rejection path
//
// This simulates the end-to-end flow of nmos::experimental::details::make_validate_authorization_handler
// (see nmos/api_utils.cpp) receiving a bearer token whose 'iss' claim does not correspond to any
// currently cached jwt_validator - i.e. the authorization_error::no_matching_keys case - for both:
//   1. a token from a trusted (discovered/configured) issuer: this SHOULD trigger a re-fetch
//      of that issuer's metadata/public keys (fetch_token_issuer_pubkeys set true), since it's
//      plausible this is simply a legitimate key rotation that hasn't been picked up yet
//   2. a token from a rogue/untrusted issuer: this MUST NOT trigger a re-fetch, since doing so
//      would cause the resource server to autonomously retrieve and trust the attacker's
//      metadata and JWKS, resulting in a full authentication bypass
BST_TEST_CASE(testNoMatchingKeysRejectsUntrustedIssuerButAllowsTrustedIssuer)
{
    using namespace web::http::experimental::listener::api_router_using_declarations;

    // common settings: only trusted_issuer is known as a discovered/configured Authorization API
    nmos::settings settings;
    settings[nmos::experimental::fields::client_secure] = value::boolean(true);
    settings[nmos::fields::domain] = value::string(U("testsuite.nmos.tv"));
    settings[nmos::experimental::fields::authorization_services] = value_of({
        value_of({
            { nmos::experimental::fields::uri, value::string(trusted_issuer.to_string()) }
        })
    });

    // case 1: trusted issuer, no matching keys cached yet (e.g. first time this resource server
    // has seen a token from a known, but not-yet-cached-for-keys, authorization server)
    {
        nmos::base_model model;
        model.settings = settings;

        nmos::experimental::authorization_state authorization_state;
        // deliberately do NOT populate authorization_state.issuers for trusted_issuer, so that
        // the access token validation callback below reports no_matching_keys for it

        nmos::experimental::validate_authorization_token_handler access_token_validation = nmos::experimental::make_validate_authorization_token_handler(authorization_state, null_gate());

        auto handler = nmos::experimental::details::make_validate_authorization_handler(model, authorization_state, nmos::experimental::scopes::registration, access_token_validation, null_gate());

        auto req = make_bearer_request(trusted_issuer_token);
        web::http::http_response res;

        BST_REQUIRE_THROW(handler(req, res, {}, {}).get(), nmos::details::to_api_finally_handler);

        // the trusted issuer's public keys SHOULD now be scheduled for (re-)fetch
        auto lock = authorization_state.read_lock();
        BST_REQUIRE(authorization_state.fetch_token_issuer_pubkeys);
        BST_REQUIRE_EQUAL(trusted_issuer, authorization_state.token_issuer);
    }

    // case 2: rogue/untrusted issuer, no matching keys cached (and never will be, legitimately)
    {
        nmos::base_model model;
        model.settings = settings;

        nmos::experimental::authorization_state authorization_state;

        nmos::experimental::validate_authorization_token_handler access_token_validation = nmos::experimental::make_validate_authorization_token_handler(authorization_state, null_gate());

        auto handler = nmos::experimental::details::make_validate_authorization_handler(model, authorization_state, nmos::experimental::scopes::registration, access_token_validation, null_gate());

        auto req = make_bearer_request(rogue_issuer_token);
        web::http::http_response res;

        BST_REQUIRE_THROW(handler(req, res, {}, {}).get(), nmos::details::to_api_finally_handler);

        // the rogue issuer's "public keys" MUST NOT be scheduled for fetch; this is the crux of
        // the fix for the authentication bypass - without the is_trusted_issuer check, this flag
        // would incorrectly be set to true and authorization_state.token_issuer would be the
        // attacker's uri, causing an autonomous fetch-and-trust of the attacker's metadata/JWKS
        auto lock = authorization_state.read_lock();
        BST_REQUIRE(!authorization_state.fetch_token_issuer_pubkeys);
        BST_REQUIRE(authorization_state.token_issuer.is_empty());
    }

    // case 3: trusted issuer, but public keys are already cached and valid - sanity check that
    // the allow-list doesn't interfere with the ordinary success path (not a no_matching_keys case)
    {
        nmos::base_model model;
        model.settings = settings;

        nmos::experimental::authorization_state authorization_state;
        nmos::experimental::update_jwks(authorization_state, trusted_issuer, pems, trusted_issuer_jwt_validator);

        nmos::experimental::validate_authorization_token_handler access_token_validation = nmos::experimental::make_validate_authorization_token_handler(authorization_state, null_gate());

        auto handler = nmos::experimental::details::make_validate_authorization_handler(model, authorization_state, nmos::experimental::scopes::registration, access_token_validation, null_gate());

        auto req = make_bearer_request(trusted_issuer_token);
        web::http::http_response res;

        BST_REQUIRE_NO_THROW(handler(req, res, {}, {}).get());

        auto lock = authorization_state.read_lock();
        BST_REQUIRE(!authorization_state.fetch_token_issuer_pubkeys);
    }
}
