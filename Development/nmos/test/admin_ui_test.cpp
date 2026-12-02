// The first "test" is of course whether the header compiles standalone
#include "nmos/admin_ui.h"

#include "bst/filesystem.h"
#include "bst/test/test.h"
#include "cpprest/basic_utils.h" // for utility::us2s, utility::s2us
#include "nmos/log_gate.h"

namespace
{
    utility::string_t get_location(web::http::experimental::listener::api_router& router, const utility::string_t& request_uri)
    {
        web::http::http_request req(web::http::methods::GET);
        req.set_request_uri(web::uri(request_uri));
        web::http::http_response res;
        router(req, res, U(""), {}).wait();
        BST_REQUIRE_EQUAL(web::http::status_codes::TemporaryRedirect, res.status_code());
        return res.headers()[web::http::header_names::location];
    }
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testAdminUiRedirectKeepsQuery)
{
    using utility::us2s;

    std::ostream null_ostream(nullptr);
    nmos::experimental::log_model log_model;
    nmos::experimental::log_gate gate(null_ostream, null_ostream, log_model);

    const auto filesystem_root = bst::filesystem::temp_directory_path() / "nmos-cpp-admin-ui-test";
    bst::filesystem::create_directory(filesystem_root);
    bst::filesystem::create_directory(filesystem_root / "sdpoker");

    auto admin_ui = nmos::experimental::make_admin_ui(utility::s2us(filesystem_root.string()), gate);

    BST_CHECK_STRING_EQUAL("/admin/", us2s(get_location(admin_ui, U("http://host:123/admin"))));
    BST_CHECK_STRING_EQUAL("/admin/?foo=bar", us2s(get_location(admin_ui, U("http://host:123/admin?foo=bar"))));
    BST_CHECK_STRING_EQUAL("/admin/sdpoker/", us2s(get_location(admin_ui, U("http://host:123/admin/sdpoker"))));
    BST_CHECK_STRING_EQUAL("/admin/sdpoker/?url=http%3A%2F%2Fnode%2Fsdp", us2s(get_location(admin_ui, U("http://host:123/admin/sdpoker?url=http%3A%2F%2Fnode%2Fsdp"))));

    bst::filesystem::remove_all(filesystem_root);
}
