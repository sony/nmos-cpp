#include "nmos/json_schema.h"

#include "cpprest/basic_utils.h"
#include "nmos/is04_versions.h"
#include "nmos/is04_schemas/is04_schemas.h"
#include "nmos/is05_versions.h"
#include "nmos/is05_schemas/is05_schemas.h"
#include "nmos/is08_versions.h"
#include "nmos/is08_schemas/is08_schemas.h"
#include "nmos/is09_versions.h"
#include "nmos/is09_schemas/is09_schemas.h"
#include "nmos/is10_schemas/is10_schemas.h"
#include "nmos/is11_versions.h"
#include "nmos/is11_schemas/is11_schemas.h"
#include "nmos/is12_versions.h"
#include "nmos/is12_schemas/is12_schemas.h"
#include "nmos/is13_versions.h"
#include "nmos/is13_schemas/is13_schemas.h"
#include "nmos/is14_versions.h"
#include "nmos/is14_schemas/is14_schemas.h"
#include "nmos/parameter_registers_schemas/parameter_registers_schemas.h"
#include "nmos/type.h"

namespace nmos
{
    namespace is04_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/is-04/raw/") + tag + _XPLATSTR("/APIs/schemas/") + ref };
        }

        // See https://github.com/AMWA-TV/is-04/blob/v1.3.x/APIs/schemas/
        namespace v1_3
        {
            using namespace nmos::is04_schemas::v1_3_x;
            const utility::string_t tag(_XPLATSTR("v1.3.x"));

            const web::uri registrationapi_resource_post_request_uri = make_schema_uri(tag, _XPLATSTR("registrationapi-resource-post-request.json"));
            const web::uri queryapi_subscriptions_post_request_uri = make_schema_uri(tag, _XPLATSTR("queryapi-subscriptions-post-request.json"));
            const web::uri nodeapi_receiver_target_put_request_uri = make_schema_uri(tag, _XPLATSTR("nodeapi-receiver-target.json"));
        }

        // See https://github.com/AMWA-TV/is-04/blob/v1.2.x/APIs/schemas/
        namespace v1_2
        {
            using namespace nmos::is04_schemas::v1_2_x;
            const utility::string_t tag(_XPLATSTR("v1.2.x"));

            const web::uri registrationapi_resource_post_request_uri = make_schema_uri(tag, _XPLATSTR("registrationapi-resource-post-request.json"));
            const web::uri queryapi_subscriptions_post_request_uri = make_schema_uri(tag, _XPLATSTR("queryapi-subscriptions-post-request.json"));
            const web::uri nodeapi_receiver_target_put_request_uri = make_schema_uri(tag, _XPLATSTR("nodeapi-receiver-target.json"));
        }

        // See https://github.com/AMWA-TV/is-04/blob/v1.1.x/APIs/schemas/
        namespace v1_1
        {
            using namespace nmos::is04_schemas::v1_1_x;
            const utility::string_t tag(_XPLATSTR("v1.1.x"));

            const web::uri registrationapi_resource_post_request_uri = make_schema_uri(tag, _XPLATSTR("registrationapi-resource-post-request.json"));
            const web::uri queryapi_subscriptions_post_request_uri = make_schema_uri(tag, _XPLATSTR("queryapi-subscriptions-post-request.json"));
            const web::uri nodeapi_receiver_target_put_request_uri = make_schema_uri(tag, _XPLATSTR("nodeapi-receiver-target.json"));
        }

        // See https://github.com/AMWA-TV/is-04/blob/v1.0.x/APIs/schemas/
        namespace v1_0
        {
            using namespace nmos::is04_schemas::v1_0_x;
            const utility::string_t tag(_XPLATSTR("v1.0.x"));

            const web::uri registrationapi_resource_post_request_uri = make_schema_uri(tag, _XPLATSTR("registrationapi-v1.0-resource-post-request.json"));
            const web::uri queryapi_subscriptions_post_request_uri = make_schema_uri(tag, _XPLATSTR("queryapi-v1.0-subscriptions-post-request.json"));
            const web::uri nodeapi_receiver_target_put_request_uri = make_schema_uri(tag, _XPLATSTR("nodeapi-receiver-target.json"));
        }
    }

    namespace is05_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/is-05/raw/") + tag + _XPLATSTR("/APIs/schemas/") + ref };
        }

        // See https://github.com/AMWA-TV/is-05/blob/v1.2.x/APIs/schemas/
        namespace v1_2
        {
            using namespace nmos::is05_schemas::v1_2_x;
            const utility::string_t tag(_XPLATSTR("v1.2.x"));

            const web::uri connectionapi_sender_staged_patch_request_uri = make_schema_uri(tag, _XPLATSTR("sender-stage-schema.json"));
            const web::uri connectionapi_receiver_staged_patch_request_uri = make_schema_uri(tag, _XPLATSTR("receiver-stage-schema.json"));
        }

        // See https://github.com/AMWA-TV/is-05/blob/v1.1.x/APIs/schemas/
        namespace v1_1
        {
            using namespace nmos::is05_schemas::v1_1_x;
            const utility::string_t tag(_XPLATSTR("v1.1.x"));

            const web::uri connectionapi_sender_staged_patch_request_uri = make_schema_uri(tag, _XPLATSTR("sender-stage-schema.json"));
            const web::uri connectionapi_receiver_staged_patch_request_uri = make_schema_uri(tag, _XPLATSTR("receiver-stage-schema.json"));
        }

        // See https://github.com/AMWA-TV/is-05/blob/v1.0.x/APIs/schemas/
        namespace v1_0
        {
            using namespace nmos::is05_schemas::v1_0_x;
            const utility::string_t tag(_XPLATSTR("v1.0.x"));

            const web::uri connectionapi_sender_staged_patch_request_uri = make_schema_uri(tag, _XPLATSTR("v1.0-sender-stage-schema.json"));
            const web::uri connectionapi_receiver_staged_patch_request_uri = make_schema_uri(tag, _XPLATSTR("v1.0-receiver-stage-schema.json"));
        }
    }

    namespace is08_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/is-08/raw/") + tag + _XPLATSTR("/APIs/schemas/") + ref };
        }

        // See https://github.com/AMWA-TV/is-08/blob/v1.0.x/APIs/schemas/
        namespace v1_0
        {
            using namespace nmos::is08_schemas::v1_0_x;
            const utility::string_t tag(_XPLATSTR("v1.0.x"));

            const web::uri map_activations_post_request_uri = make_schema_uri(tag, _XPLATSTR("map-activations-post-request-schema.json"));
        }
    }

    namespace is09_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/is-09/raw/") + tag + _XPLATSTR("/APIs/schemas/") + ref };
        }

        // See https://github.com/AMWA-TV/is-09/blob/v1.0.x/APIs/schemas/
        namespace v1_0
        {
            using namespace nmos::is09_schemas::v1_0_x;
            const utility::string_t tag(_XPLATSTR("v1.0.x"));

            const web::uri systemapi_global_schema_uri = make_schema_uri(tag, _XPLATSTR("global.json"));
        }
    }

    namespace is10_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/nmos-authorization/raw/") + tag + _XPLATSTR("/APIs/schemas/") + ref };
        }

        namespace v1_0
        {
            using namespace nmos::is10_schemas::v1_0_x;
            const utility::string_t tag(_XPLATSTR("v1.0.x"));

            const web::uri authapi_auth_metadata_schema_uri = make_schema_uri(tag, _XPLATSTR("auth_metadata.json"));
            const web::uri authapi_jwks_response_schema_uri = make_schema_uri(tag, _XPLATSTR("jwks_response.json"));
            const web::uri authapi_register_client_error_response_uri = make_schema_uri(tag, _XPLATSTR("register_client_error_response.json"));
            const web::uri authapi_register_client_response_uri = make_schema_uri(tag, _XPLATSTR("register_client_response.json"));
            const web::uri authapi_token_error_response_uri = make_schema_uri(tag, _XPLATSTR("token_error_response.json"));
            const web::uri authapi_token_response_schema_uri = make_schema_uri(tag, _XPLATSTR("token_response.json"));
            const web::uri authapi_token_schema_schema_uri = make_schema_uri(tag, _XPLATSTR("token_schema.json"));
        }
    }

    namespace is11_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/is-11/raw/") + tag + _XPLATSTR("/APIs/schemas/") + ref };
        }

        // See https://github.com/AMWA-TV/is-11/tree/v1.0-dev/APIs/schemas/
        namespace v1_0
        {
            using namespace nmos::is11_schemas::v1_0_x;
            const utility::string_t tag(_XPLATSTR("v1.0-dev"));

            const web::uri senders_active_constraints_put_request_uri = make_schema_uri(tag, _XPLATSTR("constraints_active.json"));
        }
    }
    
    namespace is12_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/is-12/raw/") + tag + _XPLATSTR("/APIs/schemas/") + ref };
        }

        // See https://github.com/AMWA-TV/is-12/tree/v1.0-dev/APIs/schemas/
        namespace v1_0
        {
            using namespace nmos::is12_schemas::v1_0_x;
            const utility::string_t tag(_XPLATSTR("v1.0.x"));

            const web::uri controlprotocolapi_base_message_schema_uri = make_schema_uri(tag, _XPLATSTR("base-message.json"));
            const web::uri controlprotocolapi_command_message_schema_uri = make_schema_uri(tag, _XPLATSTR("command-message.json"));
            const web::uri controlprotocolapi_subscription_message_schema_uri = make_schema_uri(tag, _XPLATSTR("subscription-message.json"));
        }
    }

    namespace is13_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/is-13/raw/") + tag + _XPLATSTR("/APIs/schemas/") + ref };
        }

        // See https://github.com/AMWA-TV/is-13/blob/v1.0-dev/APIs/schemas/
        namespace v1_0
        {
            using namespace nmos::is13_schemas::v1_0_dev;
            const utility::string_t tag(_XPLATSTR("v1.0-dev"));

            const web::uri annotationapi_resource_core_patch_request_uri = make_schema_uri(tag, _XPLATSTR("resource_core_patch.json"));
        }
    }

    namespace is14_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/is-14/raw/") + tag + _XPLATSTR("/APIs/schemas/") + ref };
        }

        // See https://github.com/AMWA-TV/is-14/tree/v1.0-dev/APIs/schemas/
        namespace v1_0
        {
            using namespace nmos::is14_schemas::v1_0_x;
            const utility::string_t tag(_XPLATSTR("v1.0.x"));

            const web::uri configurationapi_bulkProperties_put_request_schema_uri = make_schema_uri(tag, _XPLATSTR("bulkProperties-put-request.json"));
            const web::uri configurationapi_bulkProperties_patch_request_schema_uri = make_schema_uri(tag, _XPLATSTR("bulkProperties-patch-request.json"));
            const web::uri configurationapi_method_patch_request_schema_uri = make_schema_uri(tag, _XPLATSTR("method-patch-request.json"));
            const web::uri configurationapi_property_value_put_request_schema_uri = make_schema_uri(tag, _XPLATSTR("property-value-put-request.json"));
        }
    }

    namespace parameter_registers_schemas
    {
        web::uri make_schema_uri(const utility::string_t& tag, const utility::string_t& ref = {})
        {
            return{ _XPLATSTR("https://github.com/AMWA-TV/nmos-parameter-registers/raw/") + tag + _XPLATSTR("/") + ref };
        }

        // See https://github.com/AMWA-TV/nmos-parameter-registers/tree/main
        namespace main
        {
            const utility::string_t tag(_XPLATSTR("main"));

            const web::uri sender_transport_params_ext_register_uri = make_schema_uri(tag, _XPLATSTR("transport-parameters/sender_transport_params_ext_register.json"));
            const web::uri receiver_transport_params_ext_register_uri = make_schema_uri(tag, _XPLATSTR("transport-parameters/receiver_transport_params_ext_register.json"));
        }
    }
}

namespace nmos
{
    namespace details
    {
        static web::json::value make_schema(const char* schema)
        {
            return web::json::value::parse(utility::s2us(schema));
        }

        static std::map<web::uri, web::json::value> make_is04_schemas()
        {
            using namespace nmos::is04_schemas;

            return
            {
                // v1.3
                { make_schema_uri(v1_3::tag, _XPLATSTR("registrationapi-resource-post-request.json")), make_schema(v1_3::registrationapi_resource_post_request) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("clock_internal.json")), make_schema(v1_3::clock_internal) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("clock_ptp.json")), make_schema(v1_3::clock_ptp) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("resource_core.json")), make_schema(v1_3::resource_core) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("device.json")), make_schema(v1_3::device) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow.json")), make_schema(v1_3::flow) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_video_raw.json")), make_schema(v1_3::flow_video_raw) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_video_coded.json")), make_schema(v1_3::flow_video_coded) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_audio_raw.json")), make_schema(v1_3::flow_audio_raw) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_audio_coded.json")), make_schema(v1_3::flow_audio_coded) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_data.json")), make_schema(v1_3::flow_data) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_json_data.json")), make_schema(v1_3::flow_json_data) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_sdianc_data.json")), make_schema(v1_3::flow_sdianc_data) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_mux.json")), make_schema(v1_3::flow_mux) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_audio.json")), make_schema(v1_3::flow_audio) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_core.json")), make_schema(v1_3::flow_core) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("flow_video.json")), make_schema(v1_3::flow_video) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("node.json")), make_schema(v1_3::node) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("receiver.json")), make_schema(v1_3::receiver) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("receiver_video.json")), make_schema(v1_3::receiver_video) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("receiver_audio.json")), make_schema(v1_3::receiver_audio) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("receiver_data.json")), make_schema(v1_3::receiver_data) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("receiver_mux.json")), make_schema(v1_3::receiver_mux) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("receiver_core.json")), make_schema(v1_3::receiver_core) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("sender.json")), make_schema(v1_3::sender) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("source.json")), make_schema(v1_3::source) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("source_generic.json")), make_schema(v1_3::source_generic) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("source_audio.json")), make_schema(v1_3::source_audio) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("source_core.json")), make_schema(v1_3::source_core) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("source_data.json")), make_schema(v1_3::source_data) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("queryapi-subscriptions-post-request.json")), make_schema(v1_3::queryapi_subscriptions_post_request) },
                { make_schema_uri(v1_3::tag, _XPLATSTR("nodeapi-receiver-target.json")), make_schema(v1_3::nodeapi_receiver_target) },
                // v1.2
                { make_schema_uri(v1_2::tag, _XPLATSTR("registrationapi-resource-post-request.json")), make_schema(v1_2::registrationapi_resource_post_request) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("clock_internal.json")), make_schema(v1_2::clock_internal) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("clock_ptp.json")), make_schema(v1_2::clock_ptp) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("resource_core.json")), make_schema(v1_2::resource_core) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("device.json")), make_schema(v1_2::device) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow.json")), make_schema(v1_2::flow) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_video_raw.json")), make_schema(v1_2::flow_video_raw) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_video_coded.json")), make_schema(v1_2::flow_video_coded) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_audio_raw.json")), make_schema(v1_2::flow_audio_raw) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_audio_coded.json")), make_schema(v1_2::flow_audio_coded) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_data.json")), make_schema(v1_2::flow_data) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_sdianc_data.json")), make_schema(v1_2::flow_sdianc_data) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_mux.json")), make_schema(v1_2::flow_mux) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_audio.json")), make_schema(v1_2::flow_audio) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_core.json")), make_schema(v1_2::flow_core) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("flow_video.json")), make_schema(v1_2::flow_video) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("node.json")), make_schema(v1_2::node) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver.json")), make_schema(v1_2::receiver) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_video.json")), make_schema(v1_2::receiver_video) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_audio.json")), make_schema(v1_2::receiver_audio) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_data.json")), make_schema(v1_2::receiver_data) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_mux.json")), make_schema(v1_2::receiver_mux) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_core.json")), make_schema(v1_2::receiver_core) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("sender.json")), make_schema(v1_2::sender) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("source.json")), make_schema(v1_2::source) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("source_generic.json")), make_schema(v1_2::source_generic) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("source_audio.json")), make_schema(v1_2::source_audio) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("source_core.json")), make_schema(v1_2::source_core) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("queryapi-subscriptions-post-request.json")), make_schema(v1_2::queryapi_subscriptions_post_request) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("nodeapi-receiver-target.json")), make_schema(v1_2::nodeapi_receiver_target) },
                // v1.1
                { make_schema_uri(v1_1::tag, _XPLATSTR("registrationapi-resource-post-request.json")), make_schema(v1_1::registrationapi_resource_post_request) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("clock_internal.json")), make_schema(v1_1::clock_internal) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("clock_ptp.json")), make_schema(v1_1::clock_ptp) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("resource_core.json")), make_schema(v1_1::resource_core) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("device.json")), make_schema(v1_1::device) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow.json")), make_schema(v1_1::flow) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_video_raw.json")), make_schema(v1_1::flow_video_raw) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_video_coded.json")), make_schema(v1_1::flow_video_coded) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_audio_raw.json")), make_schema(v1_1::flow_audio_raw) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_audio_coded.json")), make_schema(v1_1::flow_audio_coded) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_data.json")), make_schema(v1_1::flow_data) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_sdianc_data.json")), make_schema(v1_1::flow_sdianc_data) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_mux.json")), make_schema(v1_1::flow_mux) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_audio.json")), make_schema(v1_1::flow_audio) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_core.json")), make_schema(v1_1::flow_core) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("flow_video.json")), make_schema(v1_1::flow_video) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("node.json")), make_schema(v1_1::node) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver.json")), make_schema(v1_1::receiver) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_video.json")), make_schema(v1_1::receiver_video) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_audio.json")), make_schema(v1_1::receiver_audio) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_data.json")), make_schema(v1_1::receiver_data) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_mux.json")), make_schema(v1_1::receiver_mux) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_core.json")), make_schema(v1_1::receiver_core) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("sender.json")), make_schema(v1_1::sender) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("source.json")), make_schema(v1_1::source) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("source_generic.json")), make_schema(v1_1::source_generic) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("source_audio.json")), make_schema(v1_1::source_audio) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("source_core.json")), make_schema(v1_1::source_core) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("queryapi-subscriptions-post-request.json")), make_schema(v1_1::queryapi_subscriptions_post_request) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("nodeapi-receiver-target.json")), make_schema(v1_1::nodeapi_receiver_target) },
                // v1.0
                { make_schema_uri(v1_0::tag, _XPLATSTR("registrationapi-v1.0-resource-post-request.json")), make_schema(v1_0::registrationapi_v1_0_resource_post_request) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("device.json")), make_schema(v1_0::device) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("flow.json")), make_schema(v1_0::flow) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("node.json")), make_schema(v1_0::node) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("receiver.json")), make_schema(v1_0::receiver) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("sender.json")), make_schema(v1_0::sender) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("source.json")), make_schema(v1_0::source) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("queryapi-v1.0-subscriptions-post-request.json")), make_schema(v1_0::queryapi_v1_0_subscriptions_post_request) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("nodeapi-receiver-target.json")), make_schema(v1_0::nodeapi_receiver_target) },
            };
        }

        static std::map<web::uri, web::json::value> make_is05_schemas()
        {
            using namespace nmos::is05_schemas;

            return
            {
                // v1.2
                { make_schema_uri(v1_2::tag, _XPLATSTR("sender-stage-schema.json")), make_schema(v1_2::sender_stage_schema) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver-stage-schema.json")), make_schema(v1_2::receiver_stage_schema) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver-transport-file.json")), make_schema(v1_2::receiver_transport_file) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("activation-schema.json")), make_schema(v1_2::activation_schema) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("sender_transport_params.json")), make_schema(v1_2::sender_transport_params) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("sender_transport_params_rtp.json")), make_schema(v1_2::sender_transport_params_rtp) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("sender_transport_params_dash.json")), make_schema(v1_2::sender_transport_params_dash) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("sender_transport_params_websocket.json")), make_schema(v1_2::sender_transport_params_websocket) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("sender_transport_params_mqtt.json")), make_schema(v1_2::sender_transport_params_mqtt) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("sender_transport_params_mxl.json")), make_schema(v1_2::sender_transport_params_mxl) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("sender_transport_params_ext.json")), make_schema(v1_2::sender_transport_params_ext) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("mxl_uuid.json")), make_schema(v1_2::mxl_uuid) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_transport_params.json")), make_schema(v1_2::receiver_transport_params) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_transport_params_rtp.json")), make_schema(v1_2::receiver_transport_params_rtp) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_transport_params_dash.json")), make_schema(v1_2::receiver_transport_params_dash) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_transport_params_websocket.json")), make_schema(v1_2::receiver_transport_params_websocket) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_transport_params_mqtt.json")), make_schema(v1_2::receiver_transport_params_mqtt) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_transport_params_mxl.json")), make_schema(v1_2::receiver_transport_params_mxl) },
                { make_schema_uri(v1_2::tag, _XPLATSTR("receiver_transport_params_ext.json")), make_schema(v1_2::receiver_transport_params_ext) },
                // v1.1
                { make_schema_uri(v1_1::tag, _XPLATSTR("sender-stage-schema.json")), make_schema(v1_1::sender_stage_schema) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver-stage-schema.json")), make_schema(v1_1::receiver_stage_schema) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver-transport-file.json")), make_schema(v1_1::receiver_transport_file) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("activation-schema.json")), make_schema(v1_1::activation_schema) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("sender_transport_params.json")), make_schema(v1_1::sender_transport_params) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("sender_transport_params_rtp.json")), make_schema(v1_1::sender_transport_params_rtp) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("sender_transport_params_dash.json")), make_schema(v1_1::sender_transport_params_dash) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("sender_transport_params_websocket.json")), make_schema(v1_1::sender_transport_params_websocket) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("sender_transport_params_mqtt.json")), make_schema(v1_1::sender_transport_params_mqtt) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("sender_transport_params_ext.json")), make_schema(v1_1::sender_transport_params_ext) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_transport_params.json")), make_schema(v1_1::receiver_transport_params) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_transport_params_rtp.json")), make_schema(v1_1::receiver_transport_params_rtp) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_transport_params_dash.json")), make_schema(v1_1::receiver_transport_params_dash) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_transport_params_websocket.json")), make_schema(v1_1::receiver_transport_params_websocket) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_transport_params_mqtt.json")), make_schema(v1_1::receiver_transport_params_mqtt) },
                { make_schema_uri(v1_1::tag, _XPLATSTR("receiver_transport_params_ext.json")), make_schema(v1_1::receiver_transport_params_ext) },
                // v1.0
                { make_schema_uri(v1_0::tag, _XPLATSTR("v1.0-sender-stage-schema.json")), make_schema(v1_0::v1_0_sender_stage_schema) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("v1.0-receiver-stage-schema.json")), make_schema(v1_0::v1_0_receiver_stage_schema) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("v1.0-activation-schema.json")), make_schema(v1_0::v1_0_activation_schema) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("v1.0_sender_transport_params_rtp.json")), make_schema(v1_0::v1_0_sender_transport_params_rtp) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("v1.0_sender_transport_params_dash.json")), make_schema(v1_0::v1_0_sender_transport_params_dash) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("v1.0_receiver_transport_params_rtp.json")), make_schema(v1_0::v1_0_receiver_transport_params_rtp) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("v1.0_receiver_transport_params_dash.json")), make_schema(v1_0::v1_0_receiver_transport_params_dash) }
            };
        }

        static std::map<web::uri, web::json::value> make_is08_schemas()
        {
            using namespace nmos::is08_schemas;

            return
            {
                // v1.0
                { make_schema_uri(v1_0::tag, _XPLATSTR("activation-schema.json")), make_schema(v1_0::activation_schema) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("map-activations-post-request-schema.json")), make_schema(v1_0::map_activations_post_request_schema) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("map-entries-schema.json")), make_schema(v1_0::map_entries_schema) },
            };
        }

        static std::map<web::uri, web::json::value> make_is09_schemas()
        {
            using namespace nmos::is09_schemas;

            return
            {
                // v1.0
                { make_schema_uri(v1_0::tag, _XPLATSTR("global.json")), make_schema(v1_0::global) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("resource_core.json")), make_schema(v1_0::resource_core) }
            };
        }

        static std::map<web::uri, web::json::value> make_is10_schemas()
        {
            using namespace nmos::is10_schemas;

            return
            {
                // v1.0
                { make_schema_uri(v1_0::tag, _XPLATSTR("auth_metadata.json")), make_schema(v1_0::auth_metadata) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("jwks_response.json")), make_schema(v1_0::jwks_response) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("jwks_schema.json")), make_schema(v1_0::jwks_schema) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("register_client_error_response.json")), make_schema(v1_0::register_client_error_response) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("register_client_response.json")), make_schema(v1_0::register_client_response) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("token_error_response.json")), make_schema(v1_0::token_error_response) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("token_response.json")), make_schema(v1_0::token_response) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("token_schema.json")), make_schema(v1_0::token_schema) }
            };
        }

        static std::map<web::uri, web::json::value> make_is11_schemas()
        {
            using namespace nmos::is11_schemas;

            return
            {
                // v1.0
                { make_schema_uri(v1_0::tag, _XPLATSTR("constraints_active.json")), make_schema(v1_0::constraints_active) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("constraint_set.json")), make_schema(v1_0::constraint_set) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("param_constraint_boolean.json")), make_schema(v1_0::param_constraint_boolean) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("param_constraint_integer.json")), make_schema(v1_0::param_constraint_integer) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("param_constraint.json")), make_schema(v1_0::param_constraint) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("param_constraint_number.json")), make_schema(v1_0::param_constraint_number) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("param_constraint_rational.json")), make_schema(v1_0::param_constraint_rational) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("param_constraint_string.json")), make_schema(v1_0::param_constraint_string) },
            };
        }

        static std::map<web::uri, web::json::value> make_is12_schemas()
        {
            using namespace nmos::is12_schemas;

            return
            {
                // v1.0
                { make_schema_uri(v1_0::tag, _XPLATSTR("base-message.json")), make_schema(v1_0::base_message) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("command-message.json")), make_schema(v1_0::command_message) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("command-response-message.json")), make_schema(v1_0::command_response_message) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("error-message.json")), make_schema(v1_0::error_message) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("event-data.json")), make_schema(v1_0::event_data) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("notification-message.json")), make_schema(v1_0::notification_message) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("property-changed-event-data.json")), make_schema(v1_0::property_changed_event_data) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("subscription-message.json")), make_schema(v1_0::subscription_message) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("subscription-response-message.json")), make_schema(v1_0::subscription_response_message) }
            };
        }

        static std::map<web::uri, web::json::value> make_is13_schemas()
        {
            using namespace nmos::is13_schemas;

            return
            {
                // v1.0
                { make_schema_uri(v1_0::tag, _XPLATSTR("resource_core_patch.json")), make_schema(v1_0::resource_core_patch) }
            };
        }

        static std::map<web::uri, web::json::value> make_is14_schemas()
        {
            using namespace nmos::is14_schemas;

            return
            {
                // v1.0
                { make_schema_uri(v1_0::tag, _XPLATSTR("bulkProperties-put-request.json")), make_schema(v1_0::bulkProperties_put_request) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("bulkProperties-patch-request.json")), make_schema(v1_0::bulkProperties_patch_request) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("method-patch-request.json")), make_schema(v1_0::method_patch_request) },
                { make_schema_uri(v1_0::tag, _XPLATSTR("property-value-put-request.json")), make_schema(v1_0::property_value_put_request) }
            };
        }

        static std::map<web::uri, web::json::value> make_parameter_registers_schemas()
        {
            using namespace nmos::parameter_registers_schemas;

            return
            {
                // main
                { main::sender_transport_params_ext_register_uri, make_schema(nmos::parameter_registers_schemas::main::sender_transport_params_ext_register) },
                { main::receiver_transport_params_ext_register_uri, make_schema(nmos::parameter_registers_schemas::main::receiver_transport_params_ext_register) }
            };
        }

        inline void merge(std::map<web::uri, web::json::value>& to, std::map<web::uri, web::json::value>&& from)
        {
            to.insert(from.begin(), from.end()); // std::map::merge in C++17
        }

        std::map<web::uri, web::json::value> make_schemas()
        {
            auto result = make_is04_schemas();
            merge(result, make_is05_schemas());
            merge(result, make_is08_schemas());
            merge(result, make_is09_schemas());
            merge(result, make_is10_schemas());
            merge(result, make_is11_schemas());
            merge(result, make_is12_schemas());
            merge(result, make_is13_schemas());
            merge(result, make_is14_schemas());
            merge(result, make_parameter_registers_schemas());
            return result;
        }

        // built on first use so that loading the library doesn't parse JSON during static initialization
        static const std::map<web::uri, web::json::value>& schemas()
        {
            static const std::map<web::uri, web::json::value> instance = make_schemas();
            return instance;
        }
    }

    namespace experimental
    {
        web::uri make_systemapi_global_schema_uri(const nmos::api_version& version)
        {
            return is09_schemas::v1_0::systemapi_global_schema_uri;
        }

        web::uri make_registrationapi_resource_post_request_schema_uri(const nmos::api_version& version)
        {
            if (is04_versions::v1_3 <= version) return is04_schemas::v1_3::registrationapi_resource_post_request_uri;
            if (is04_versions::v1_2 <= version) return is04_schemas::v1_2::registrationapi_resource_post_request_uri;
            if (is04_versions::v1_1 <= version) return is04_schemas::v1_1::registrationapi_resource_post_request_uri;
            return is04_schemas::v1_0::registrationapi_resource_post_request_uri;
        }

        web::uri make_queryapi_subscriptions_post_request_schema_uri(const nmos::api_version& version)
        {
            if (is04_versions::v1_3 <= version) return is04_schemas::v1_3::queryapi_subscriptions_post_request_uri;
            if (is04_versions::v1_2 <= version) return is04_schemas::v1_2::queryapi_subscriptions_post_request_uri;
            if (is04_versions::v1_1 <= version) return is04_schemas::v1_1::queryapi_subscriptions_post_request_uri;
            return is04_schemas::v1_0::queryapi_subscriptions_post_request_uri;
        }

        web::uri make_nodeapi_receiver_target_put_request_schema_uri(const nmos::api_version& version)
        {
            if (is04_versions::v1_3 <= version) return is04_schemas::v1_3::nodeapi_receiver_target_put_request_uri;
            if (is04_versions::v1_2 <= version) return is04_schemas::v1_2::nodeapi_receiver_target_put_request_uri;
            if (is04_versions::v1_1 <= version) return is04_schemas::v1_1::nodeapi_receiver_target_put_request_uri;
            return is04_schemas::v1_0::nodeapi_receiver_target_put_request_uri;
        }

        web::uri make_connectionapi_staged_patch_request_schema_uri(const nmos::api_version& version, const nmos::type& type)
        {
            return nmos::types::sender == type
                ? make_connectionapi_sender_staged_patch_request_schema_uri(version)
                : make_connectionapi_receiver_staged_patch_request_schema_uri(version);
        }

        web::uri make_connectionapi_sender_staged_patch_request_schema_uri(const nmos::api_version& version)
        {
            if (is05_versions::v1_2 <= version) return is05_schemas::v1_2::connectionapi_sender_staged_patch_request_uri;
            if (is05_versions::v1_1 <= version) return is05_schemas::v1_1::connectionapi_sender_staged_patch_request_uri;
            return is05_schemas::v1_0::connectionapi_sender_staged_patch_request_uri;
        }

        web::uri make_connectionapi_receiver_staged_patch_request_schema_uri(const nmos::api_version& version)
        {
            if (is05_versions::v1_2 <= version) return is05_schemas::v1_2::connectionapi_receiver_staged_patch_request_uri;
            if (is05_versions::v1_1 <= version) return is05_schemas::v1_1::connectionapi_receiver_staged_patch_request_uri;
            return is05_schemas::v1_0::connectionapi_receiver_staged_patch_request_uri;
        }

        web::uri make_connectionapi_transport_params_ext_register_schema_uri(const nmos::type& type)
        {
            return nmos::types::sender == type
                ? parameter_registers_schemas::main::sender_transport_params_ext_register_uri
                : parameter_registers_schemas::main::receiver_transport_params_ext_register_uri;
        }

        web::uri make_channelmappingapi_map_activations_post_request_schema_uri(const nmos::api_version& version)
        {
            return is08_schemas::v1_0::map_activations_post_request_uri;
        }

        web::uri make_authapi_auth_metadata_schema_uri(const nmos::api_version& version)
        {
            return is10_schemas::v1_0::authapi_auth_metadata_schema_uri;
        }

        web::uri make_authapi_jwks_response_schema_uri(const nmos::api_version& version)
        {
            return is10_schemas::v1_0::authapi_jwks_response_schema_uri;
        }

        web::uri make_authapi_register_client_response_uri(const nmos::api_version& version)
        {
            return is10_schemas::v1_0::authapi_register_client_response_uri;
        }

        web::uri make_authapi_token_error_response_uri(const nmos::api_version& version)
        {
            return is10_schemas::v1_0::authapi_token_error_response_uri;
        }

        web::uri make_authapi_token_schema_schema_uri(const nmos::api_version& version)
        {
            return is10_schemas::v1_0::authapi_token_schema_schema_uri;
        }

        web::uri make_authapi_token_response_schema_uri(const nmos::api_version& version)
        {
            return is10_schemas::v1_0::authapi_token_response_schema_uri;
        }

        web::uri make_streamcompatibilityapi_senders_active_constraints_put_request_uri(const nmos::api_version& version)
        {
            return is11_schemas::v1_0::senders_active_constraints_put_request_uri;
        }

        web::uri make_controlprotocolapi_base_message_schema_uri(const nmos::api_version& version)
        {
            return is12_schemas::v1_0::controlprotocolapi_base_message_schema_uri;
        }

        web::uri make_controlprotocolapi_command_message_schema_uri(const nmos::api_version& version)
        {
            return is12_schemas::v1_0::controlprotocolapi_command_message_schema_uri;
        }

        web::uri make_controlprotocolapi_subscription_message_schema_uri(const nmos::api_version& version)
        {
            return is12_schemas::v1_0::controlprotocolapi_subscription_message_schema_uri;
        }

        web::uri make_annotationapi_resource_core_patch_request_schema_uri(const nmos::api_version& version)
        {
            return is13_schemas::v1_0::annotationapi_resource_core_patch_request_uri;
        }

        web::uri make_configurationapi_bulkProperties_put_request_schema_uri(const nmos::api_version& version)
        {
            return is14_schemas::v1_0::configurationapi_bulkProperties_put_request_schema_uri;
        }

        web::uri make_configurationapi_bulkProperties_patch_request_schema_uri(const nmos::api_version& version)
        {
            return is14_schemas::v1_0::configurationapi_bulkProperties_patch_request_schema_uri;
        }

        web::uri make_configurationapi_method_patch_request_schema_uri(const nmos::api_version& version)
        {
            return is14_schemas::v1_0::configurationapi_method_patch_request_schema_uri;
        }

        web::uri make_configurationapi_property_value_put_request_schema_uri(const nmos::api_version& version)
        {
            return is14_schemas::v1_0::configurationapi_property_value_put_request_schema_uri;
        }

        // load the json schema for the specified base URI
        web::json::value load_json_schema(const web::uri& id)
        {
            const auto& schemas = nmos::details::schemas();

            auto found = schemas.find(id);

            if (schemas.end() == found)
            {
                throw web::json::json_exception((_XPLATSTR("schema not found for ") + id.to_string()).c_str());
            }

            return found->second;
        }
    }
}
