#!/bin/bash

run_python=$1
shift
domain=$1
shift
node_command=$1
shift
registry_command=$1
shift
results_dir=$1
shift
badges_dir=$1
shift
summary_path=$1
shift
host_ip=$1
shift
build_prefix=$1
shift

cd `dirname $0`
self_dir=`pwd`
cd -

expected_disabled_BCP_003_01=0
# test_12
expected_disabled_IS_04_01=1
expected_disabled_IS_04_03=0
expected_disabled_IS_05_01=0
expected_disabled_IS_05_02=0
expected_disabled_IS_07_01=0
expected_disabled_IS_07_02=0
expected_disabled_IS_08_01=0
expected_disabled_IS_08_02=0
expected_disabled_IS_09_02=0
expected_disabled_IS_04_02=0
expected_disabled_IS_09_01=0
expected_disabled_IS_12_01=0
expected_disabled_IS_13_01=0
expected_disabled_IS_14_01=1
expected_disabled_BCP_006_01_01=0
expected_disabled_BCP_007_03_01=0
expected_disabled_BCP_008_01_01=0
expected_disabled_BCP_008_02_01=0

config_secure=`${run_python} -c $'from nmostesting import Config\nprint(Config.ENABLE_HTTPS)'` || (echo "error running python"; exit 1)
config_dns_sd_mode=`${run_python} -c $'from nmostesting import Config\nprint(Config.DNS_SD_MODE)'` || (echo "error running python"; exit 1)
config_auth=`${run_python} -c $'from nmostesting import Config\nprint(Config.ENABLE_AUTH)'` || (echo "error running python"; exit 1)

if [[ "${config_dns_sd_mode}" == "multicast" ]]; then
  # domain should be e.g. local
  host_name=nmos-api.${domain}
else
  # domain should be e.g. testsuite.nmos.tv
  host_name=api.${domain}
fi

common_params=",\
  \"logging_level\":-40,\
  \"discovery_backoff_max\":5,\
  \"registration_request_max\":5,\
  \"system_request_max\":5,\
  \"domain\":\"${domain}\",\
  \"host_name\":\"${host_name}\",\
  \"host_address\":\"${host_ip}\",\
  \"host_addresses\":[\"${host_ip}\"]\
  "
registry_params=",\
  \"label\":\"nmos-cpp-registry\"\
  "
node_params=",\
  \"label\":\"nmos-cpp-node\",\
  \"video_type\": \"video/jxsv\",\
  \"simulate_status_monitor_activity\":false,\
  \"senders\":[\"v\",\"a\",\"d\",\"m\",\"t\",\"b\",\"s\",\"c\",\"xv\",\"xa\",\"xd\"],\
  \"receivers\":[\"v\",\"a\",\"d\",\"m\",\"t\",\"b\",\"s\",\"c\",\"xv\",\"xa\",\"xd\"]\
  "
  
if [[ "${config_secure}" == "True" ]]; then
  secure=true
  echo "Running TLS tests"
  host=${host_name}
  common_params+=",\
  \"client_secure\":true,\
  \"server_secure\":true,\
  \"ca_certificate_file\":\"test_data/BCP00301/ca/certs/ca.cert.pem\",\
  \"server_certificates\":\
  [{\
    \"key_algorithm\":\"ECDSA\",\
    \"private_key_file\":\"test_data/BCP00301/ca/intermediate/private/ecdsa.api.testsuite.nmos.tv.key.pem\",\
    \"certificate_chain_file\":\"test_data/BCP00301/ca/intermediate/certs/ecdsa.api.testsuite.nmos.tv.cert.chain.pem\"\
  },\
  {\
    \"key_algorithm\":\"RSA\",\
    \"private_key_file\":\"test_data/BCP00301/ca/intermediate/private/rsa.api.testsuite.nmos.tv.key.pem\",\
    \"certificate_chain_file\":\"test_data/BCP00301/ca/intermediate/certs/rsa.api.testsuite.nmos.tv.cert.chain.pem\"\
  }],\
  \"dh_param_file\":\"test_data/BCP00301/ca/intermediate/private/dhparam.pem\"\
  "
  node_url=https://${host}:1080
  registry_url=https://${host}:8088
else
  secure=false
  echo "Running non-TLS tests"
  host=${host_ip}
  node_url=http://${host}:1080
  registry_url=http://${host}:8088
fi

if [[ "${config_dns_sd_mode}" == "multicast" ]]; then
  echo "Running multicast DNS-SD tests"
  # test_02, test_02_01
  (( expected_disabled_IS_04_01+=2 ))
  # test_02, test_02_01
  (( expected_disabled_IS_09_02+=2 ))
else
  echo "Running unicast DNS-SD tests"
  # test_01, test_01_01
  (( expected_disabled_IS_04_01+=2 ))
  # test_01, test_02
  (( expected_disabled_IS_04_02+=2 ))
  # test_01
  (( expected_disabled_IS_04_03+=1 ))
  # test_01, test_01_01
  (( expected_disabled_IS_09_02+=2 ))
fi

if [[ "${config_auth}" == "True" ]]; then
  echo "Running Auth tests"
  auth=true
  common_params+=",\
  \"server_authorization\":true,\
  \"service_unavailable_retry_after\":1\
  "
  node_params+=",\
  \"client_authorization\":true,\
  \"authorization_flow\":\"client_credentials\",\
  \"authorization_scopes\":[\"registration\"],\
  \"token_endpoint_auth_method\":\"private_key_jwt\"\
  "
  # 7 test cases test_06 to test_12
  (( expected_disabled_IS_09_01+=7 ))
else
  echo "Running non-Auth tests"
  auth=false
  # 7 test cases per API under test
  (( expected_disabled_IS_04_01+=7 ))
  (( expected_disabled_IS_04_03+=7 ))
  (( expected_disabled_IS_05_01+=7 ))
  (( expected_disabled_IS_05_02+=14 ))
  (( expected_disabled_IS_07_01+=7 ))
  (( expected_disabled_IS_07_02+=21 ))
  (( expected_disabled_IS_08_01+=7 ))
  (( expected_disabled_IS_08_02+=14 ))
  # test_33, test_33_1
  (( expected_disabled_IS_04_02+=16 ))
  (( expected_disabled_IS_09_01+=7 ))
  (( expected_disabled_IS_13_01+=14 ))
  (( expected_disabled_IS_14_01+=7 ))
  (( expected_disabled_BCP_006_01_01+=7 ))
  (( expected_disabled_BCP_007_03_01+=14 ))
fi

exit_code=0

# Run the Testing Tool for the whole run, so that its mock services, including the Authorization Server, are always running,
# and run each test suite through its API
${run_python} nmos-test.py >> ${results_dir}/testoutput 2>&1 &
TESTING_PID=$!
testing_url=http://localhost:`${run_python} -c $'from nmostesting import Config\nprint(Config.PORT_BASE)'`
curl -s --retry 120 --retry-connrefused --retry-delay 1 -o /dev/null "${testing_url}/api" || { echo "::error::Testing Tool not responding"; exit_code=1; }
config_warm_up_delay=`${run_python} -c $'from nmostesting import Config\nprint(Config.MOCK_SERVICES_WARM_UP_DELAY)'`

"${node_command}" "{\"how_many\":6,\"http_port\":1080 ${common_params} ${node_params}}" > ${results_dir}/nodeoutput 2>&1 &
NODE_PID=$!
# give the Node a chance to use the mock services before running any test suite
sleep ${config_warm_up_delay}

# convert the test suite command line options to the body of an API request,
# in which "null" is a JSON null, and each port is a number
function api_request_body() {
  printf '%s\n' "${@:2}" | jq -ncR --arg suite "$1" 'reduce inputs as $a ({key: null, body: {suite: $suite, selection: "all", output: "json"}};
    if ($a | startswith("--")) then .key = $a[2:] | .body[.key] = []
    else .key as $k | .body[$k] += [if $a == "null" then null elif $k == "port" then ($a | tonumber) else $a end] end) | .body'
}

function do_run_test() {
  suite=$1
  echo "Running $suite"
  shift
  max_disabled_tests=$1
  shift
  max_disabled_file="${self_dir}/nmos-testing-options/${suite}_max_disabled.txt"
  if [[ -f "$max_disabled_file" ]]; then
    max_disabled_tests=`cat "$max_disabled_file"`
    echo "Max disabled tests overridden: $max_disabled_tests"
  fi
  options_file="${self_dir}/nmos-testing-options/${suite}.txt"
  suite_options=
  if [[ -f "$options_file" ]]; then
    suite_options=`cat "$options_file"`
    echo "Using additional options: $suite_options"
  fi
  output_file=${results_dir}/${build_prefix}${suite}.json
  if curl -sS --fail-with-body "${testing_url}/api" -H "Content-Type: application/json" -d "$(api_request_body ${suite} "$@" $suite_options)" -o "${output_file}" >> ${results_dir}/testoutput 2>&1; then
    if grep -q '"state": *"Fail"' "${output_file}"; then
      result=2
    elif grep -q '"state": *"Warning"' "${output_file}"; then
      result=1
    else
      result=0
    fi
  else
    cat "${output_file}" >> ${results_dir}/testoutput
    rm -f "${output_file}"
  fi
  if [ ! -e ${output_file} ]; then
    echo "No output produced"
    result=2
  else
    disabled_tests=`grep -c '"Test Disabled"' ${output_file}`
    if [[ $disabled_tests -gt $max_disabled_tests ]]; then
      echo "$disabled_tests tests disabled, expected max $max_disabled_tests"
      result=2
    elif [[ $disabled_tests -gt 0 ]]; then
      echo "$disabled_tests tests disabled"
    fi
  fi
  case $result in
  [0-1])  echo "Pass" | tee ${badges_dir}/${suite}.txt
          echo "${suite} :heavy_check_mark:" >> ${summary_path}
          ;;
  *)      echo "Fail" | tee ${badges_dir}/${suite}.txt
          echo "${suite} :x:" >> ${summary_path}
          ;;
  esac
}

if $secure; then
  do_run_test BCP-003-01 $expected_disabled_BCP_003_01 --host "${host}" --port 1080 --version v1.0
fi

do_run_test IS-04-01 $expected_disabled_IS_04_01 --host "${host}" --port 1080 --version v1.3

do_run_test IS-04-03 $expected_disabled_IS_04_03 --host "${host}" --port 1080 --version v1.3

do_run_test IS-05-01 $expected_disabled_IS_05_01 --host "${host}" --port 1080 --version v1.1

do_run_test IS-05-02 $expected_disabled_IS_05_02 --host "${host}" "${host}" --port 1080 1080 --version v1.3 v1.1

do_run_test IS-07-01 $expected_disabled_IS_07_01 --host "${host}" --port 1080 --version v1.0

do_run_test IS-07-02 $expected_disabled_IS_07_02 --host "${host}" "${host}" "${host}" --port 1080 1080 1080 --version v1.3 v1.1 v1.0

do_run_test IS-08-01 $expected_disabled_IS_08_01 --host "${host}" --port 1080 --version v1.0 --selector null

do_run_test IS-08-02 $expected_disabled_IS_08_02 --host "${host}" "${host}" --port 1080 1080 --version v1.3 v1.0 --selector null null

do_run_test IS-09-02 $expected_disabled_IS_09_02 --host "${host}" null --port 0 0 --version null v1.0

do_run_test IS-12-01 $expected_disabled_IS_12_01 --host "${host}" "${host}" null null --port 1080 1081 0 0 --version v1.3 v1.0 v1.0 v1.0 --urlpath null x-nmos/ncp/v1.0 null null

do_run_test IS-13-01 $expected_disabled_IS_13_01 --host "${host}" "${host}" --port 1080 1080 --version v1.0 v1.3

do_run_test IS-14-01 $expected_disabled_IS_14_01 --host "${host}" "${host}" null null --port 1080 1080 0 0 --version v1.3 v1.0 v1.0 v1.0 --selector null null null null --ignore test_ms05_05

do_run_test BCP-006-01-01 $expected_disabled_BCP_006_01_01 --host "${host}" --port 1080 --version v1.3

do_run_test BCP-007-03-01 $expected_disabled_BCP_007_03_01 --host "${host}" "${host}" --port 1080 1080 --version v1.3 v1.2

do_run_test BCP-008-01-01 $expected_disabled_BCP_008_01_01 --host "${host}" "${host}" "${host}" null --port 1080 1080 1081 0 --version v1.3 v1.1 v1.0 v1.0 --urlpath null null x-nmos/ncp/v1.0 null

do_run_test BCP-008-02-01 $expected_disabled_BCP_008_02_01 --host "${host}" "${host}" "${host}" null --port 1080 1080 1081 0 --version v1.3 v1.1 v1.0 v1.0 --urlpath null null x-nmos/ncp/v1.0 null

# Run Registry tests (leave Node running)
if [[ "${config_dns_sd_mode}" != "multicast" ]]; then
  # the Testing Tool's DNS server doesn't advertise nmos-cpp-registry, so now that the Node test suites have run,
  # tell the Node where to find it; the Node uses that address when DNS-SD discovery finds no Registration API
  curl --cacert test_data/BCP00301/ca/certs/ca.cert.pem "${node_url}/settings/all" -X PATCH -H "Content-Type: application/json" -d "{\"registry_address\":\"${host}\",\"registration_port\":8088}" -sS --fail-with-body --ssl-no-revoke -o /dev/null || echo "::warning::failed to set the Node's registry_address"
fi
"${registry_command}" "{\"pri\":0,\"http_port\":8088 ${common_params} ${registry_params}}" > ${results_dir}/registryoutput 2>&1 &
REGISTRY_PID=$!
# wait for the Registry to start up; any HTTP status counts as a response, including 401 when authorization is enabled
curl --cacert test_data/BCP00301/ca/certs/ca.cert.pem --ssl-no-revoke -s --retry 30 --retry-connrefused --retry-delay 1 -o /dev/null "${registry_url}/x-nmos/" || { echo "::error::nmos-cpp-registry not responding"; exit_code=1; }
query_args=()
token_failed=false
if $auth; then
  # with authorization, Query API requests need an access token from the Testing Tool's mock Authorization Server;
  # the Registry replies 503 to a token from an issuer it doesn't know yet, while it fetches the issuer's public keys
  token_endpoint=`${run_python} -c $'from nmostesting.mocks.Auth import PRIMARY_AUTH\nprint(PRIMARY_AUTH.make_metadata()["token_endpoint"])'`
  echo "Requesting access token from ${token_endpoint}"
  if token_output=$(curl --cacert test_data/BCP00301/ca/certs/ca.cert.pem "${token_endpoint}" -d grant_type=client_credentials -d client_id=run_nmos_testing -d scope=query -sS --fail-with-body --ssl-no-revoke --retry 10 --retry-connrefused 2> ${results_dir}/tokenerror); then
    token=$(echo "${token_output}" | jq -r .access_token)
    query_args=(-H "Authorization: Bearer ${token}" --retry 5)
  else
    cat ${results_dir}/tokenerror
    echo "${token_output}"
    echo "::error::failed to request access token"
    exit_code=1
    token_failed=true
  fi
fi
# without an access token, the Registry would reject every request, so skip the subscription and the wait for the Node
if ! $token_failed; then
  # add a persistent Query WebSocket API subscription before running the Registry test suite
  # (--fail-with-body makes an HTTP error status fail the request too; the output is only shown on failure)
  if ! subscription_output=$(curl --cacert test_data/BCP00301/ca/certs/ca.cert.pem "${registry_url}/x-nmos/query/v1.3/subscriptions" -H "Content-Type: application/json" -d "{\"max_update_rate_ms\": 100, \"resource_path\": \"/nodes\", \"params\": {\"label\": \"host1\"}, \"persist\": true, \"secure\": ${secure}}" "${query_args[@]}" -sS --fail-with-body --ssl-no-revoke 2>&1); then
    echo "${subscription_output}"
    echo "::warning::failed to add subscription"
  fi

  # wait for the Node to register with the Registry, since some Registry test cases query the Node's resources;
  # receivers are the last resources that the Node registers
  registered=false
  for _ in {1..30}; do
    if curl --cacert test_data/BCP00301/ca/certs/ca.cert.pem "${registry_url}/x-nmos/query/v1.3/receivers" "${query_args[@]}" -s --fail --max-time 5 --ssl-no-revoke | jq -e 'length > 0' > /dev/null; then
      registered=true
      break
    fi
    sleep 1
  done
  if ! $registered; then
    echo "::error::nmos-cpp-node not registered with nmos-cpp-registry"
    exit_code=1
  fi
fi

do_run_test IS-04-02 $expected_disabled_IS_04_02 --host "${host}" "${host}" --port 8088 8088 --version v1.3 v1.3

do_run_test IS-09-01 $expected_disabled_IS_09_01 --host "${host}" --port 8088 --version v1.0

# Fail if the Node or Registry has stopped, for example because it crashed, or no longer responds;
# any HTTP status counts as a response, including 401 when authorization is enabled
# (--ssl-no-revoke because Schannel on Windows can't check revocation of the test certificates)
function check_running_and_responding() {
  if ! kill -0 $2; then
    echo "::error::$1 not running"
    return 1
  fi
  if ! curl --cacert test_data/BCP00301/ca/certs/ca.cert.pem --ssl-no-revoke -sS --max-time 5 -o /dev/null "$3/x-nmos/"; then
    echo "::error::$1 not responding"
    return 1
  fi
}

check_running_and_responding nmos-cpp-node $NODE_PID "${node_url}" || exit_code=1
check_running_and_responding nmos-cpp-registry $REGISTRY_PID "${registry_url}" || exit_code=1

# Fail if the Testing Tool has stopped, for example because it crashed, or no longer responds
curl -sS --max-time 5 -o /dev/null "${testing_url}/api" || { echo "::error::Testing Tool not responding"; exit_code=1; }

# Stop Node and Registry
kill $NODE_PID || echo "node not running"
kill $REGISTRY_PID || echo "registry not running"

# Stop the Testing Tool
if [[ "${run_python}" == sudo\ * ]]; then
  # sudo doesn't relay a signal sent from its own process group, so signal the Testing Tool itself
  sudo pkill -f "^${run_python##* } nmos-test.py\$" || echo "testing tool not running"
else
  kill $TESTING_PID || echo "testing tool not running"
fi
wait $TESTING_PID || true

exit $exit_code

