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

"${node_command}" "{\"how_many\":6,\"http_port\":1080 ${common_params} ${node_params}}" > ${results_dir}/nodeoutput 2>&1 &
NODE_PID=$!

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
  result=$(${run_python} nmos-test.py suite ${suite} --selection all "$@" --output "${output_file}" $suite_options >> ${results_dir}/testoutput 2>&1; echo $?)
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
"${registry_command}" "{\"pri\":0,\"http_port\":8088 ${common_params} ${registry_params}}" > ${results_dir}/registryoutput 2>&1 &
REGISTRY_PID=$!
# short delay to give the Registry a chance to start up and the Node a chance to register before running the Registry test suite
sleep 2
# add a persistent Query WebSocket API subscription before running the Registry test suite
# (--fail-with-body makes an HTTP error status fail the request too; the output is only shown on failure)
if ! subscription_output=$(curl --cacert test_data/BCP00301/ca/certs/ca.cert.pem "${registry_url}/x-nmos/query/v1.3/subscriptions" -H "Content-Type: application/json" -d "{\"max_update_rate_ms\": 100, \"resource_path\": \"/nodes\", \"params\": {\"label\": \"host1\"}, \"persist\": true, \"secure\": ${secure}}" -sS --fail-with-body --ssl-no-revoke 2>&1); then
  echo "${subscription_output}"
  echo "::warning::failed to add subscription"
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

exit_code=0
check_running_and_responding nmos-cpp-node $NODE_PID "${node_url}" || exit_code=1
check_running_and_responding nmos-cpp-registry $REGISTRY_PID "${registry_url}" || exit_code=1

# Stop Node and Registry
kill $NODE_PID || echo "node not running"
kill $REGISTRY_PID || echo "registry not running"

exit $exit_code

