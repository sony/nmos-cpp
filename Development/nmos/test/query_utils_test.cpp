// The first "test" is of course whether the header compiles standalone
#include "nmos/query_utils.h"

#include "bst/test/test.h"
#include "nmos/is04_versions.h"
#include "nmos/resources.h"

namespace
{
    bool match_flow(const utility::string_t& rql, const web::json::value& flow)
    {
        const nmos::resource_query match(nmos::is04_versions::v1_3, U("/flows"), web::json::value_of({ { U("query.rql"), rql } }));
        return match(nmos::is04_versions::v1_3, nmos::is04_versions::v1_3, nmos::types::flow, flow, nmos::resources{});
    }

    web::json::value make_components(int y_width, int y_height, int c_width, int c_height)
    {
        using web::json::value_of;
        return value_of({
            value_of({ { U("name"), U("Y") }, { U("width"), y_width }, { U("height"), y_height }, { U("bit_depth"), 10 } }),
            value_of({ { U("name"), U("Cb") }, { U("width"), c_width }, { U("height"), c_height }, { U("bit_depth"), 10 } }),
            value_of({ { U("name"), U("Cr") }, { U("width"), c_width }, { U("height"), c_height }, { U("bit_depth"), 10 } })
        });
    }
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testRqlRationalInvalidValues)
{
    using web::json::value_of;

    const utility::string_t rql_eq = U("eq(grain_rate,rational:25%2F1)");
    const utility::string_t rql_ne = U("ne(grain_rate,rational:25%2F1)");
    const utility::string_t rql_lt = U("lt(grain_rate,rational:25%2F1)");
    const utility::string_t rql_ge = U("ge(grain_rate,rational:25%2F1)");

    // a valid value, to contrast with the invalid values below
    const auto one_denominator = value_of({ { U("grain_rate"), value_of({ { U("numerator"), 25 }, { U("denominator"), 1 } }) } });
    BST_REQUIRE(match_flow(rql_eq, one_denominator));
    BST_REQUIRE(!match_flow(rql_ne, one_denominator));
    BST_REQUIRE(!match_flow(rql_lt, one_denominator));
    BST_REQUIRE(match_flow(rql_ge, one_denominator));

    // also valid, because the denominator defaults to 1
    const auto default_denominator = value_of({ { U("grain_rate"), value_of({ { U("numerator"), 25 } }) } });
    BST_REQUIRE(match_flow(rql_eq, default_denominator));
    BST_REQUIRE(!match_flow(rql_ne, default_denominator));
    BST_REQUIRE(!match_flow(rql_lt, default_denominator));
    BST_REQUIRE(match_flow(rql_ge, default_denominator));

    // a comparison with a zero denominator is indeterminate, so neither a relation nor its negation matches
    const auto zero_denominator = value_of({ { U("grain_rate"), value_of({ { U("numerator"), 25 }, { U("denominator"), 0 } }) } });
    BST_REQUIRE(!match_flow(rql_eq, zero_denominator));
    BST_REQUIRE(!match_flow(rql_ne, zero_denominator));
    BST_REQUIRE(!match_flow(rql_lt, zero_denominator));
    BST_REQUIRE(!match_flow(rql_ge, zero_denominator));

    // a comparison with a value that is not a rational is also indeterminate
    const auto not_rational = value_of({ { U("grain_rate"), 25 } });
    BST_REQUIRE(!match_flow(rql_eq, not_rational));
    BST_REQUIRE(!match_flow(rql_ne, not_rational));
    BST_REQUIRE(!match_flow(rql_lt, not_rational));
    BST_REQUIRE(!match_flow(rql_ge, not_rational));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testRqlRationalInteger)
{
    using web::json::value_of;

    const auto rate25 = value_of({ { U("grain_rate"), value_of({ { U("numerator"), 25 }, { U("denominator"), 1 } }) } });
    const auto rate0 = value_of({ { U("grain_rate"), value_of({ { U("numerator"), 0 }, { U("denominator"), 1 } }) } });

    BST_REQUIRE(match_flow(U("eq(grain_rate,rational:25)"), rate25));
    BST_REQUIRE(!match_flow(U("eq(grain_rate,rational:25)"), rate0));
    BST_REQUIRE(match_flow(U("lt(grain_rate,rational:30)"), rate25));

    // a rational with a zero denominator matches nothing
    BST_REQUIRE(!match_flow(U("eq(grain_rate,rational:25%2F0)"), rate0));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testRqlSamplingInvalidComponents)
{
    using web::json::value_of;

    const utility::string_t rql = U("in(components,(sampling:YCbCr-4%3A2%3A2))");

    BST_REQUIRE(match_flow(rql, value_of({ { U("components"), make_components(1920, 1080, 960, 1080) } })));

    // a Node may register a Flow with zero-sized components, e.g. a video input with no signal
    BST_REQUIRE(!match_flow(rql, value_of({ { U("components"), make_components(0, 0, 0, 0) } })));
}

////////////////////////////////////////////////////////////////////////////////////////////
BST_TEST_CASE(testRqlSamplingEqual)
{
    using web::json::value_of;

    const auto ycbcr422 = value_of({ { U("components"), make_components(1920, 1080, 960, 1080) } });
    const auto ycbcr444 = value_of({ { U("components"), make_components(1920, 1080, 1920, 1080) } });

    BST_REQUIRE(match_flow(U("eq(components,sampling:YCbCr-4%3A2%3A2)"), ycbcr422));
    BST_REQUIRE(!match_flow(U("eq(components,sampling:YCbCr-4%3A2%3A2)"), ycbcr444));

    BST_REQUIRE(!match_flow(U("ne(components,sampling:YCbCr-4%3A2%3A2)"), ycbcr422));
    BST_REQUIRE(match_flow(U("ne(components,sampling:YCbCr-4%3A2%3A2)"), ycbcr444));
}
