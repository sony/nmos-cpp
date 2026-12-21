# Dependencies

This software is being developed for multiple platforms (Windows, Mac OS X, Linux) using portable C++.

The codebase utilizes a number of great open-source projects (licenses vary).
More details are given below.

- The [CMake](https://cmake.org/) build tools
- The [Conan](https://conan.io) package manager
- A few of the [Boost C++ Libraries](http://www.boost.org/)
- The [C++ REST SDK](https://github.com/cpprest-lts/cpprestsdk), for client-server communication over REST APIs
  - The cpprest-lts project maintains this fork of Microsoft's [C++ REST SDK](https://github.com/microsoft/cpprestsdk), which is no longer updated.
  - This library incorporates some third-party material including WebSocket++, and also relies on e.g. some of the Boost C++ Libraries and [OpenSSL](https://www.openssl.org/).
- The [WebSocket++](https://github.com/cpprest-lts/websocketpp) header-only C++ websocket client/server library, to implement Query API websocket subscriptions
  - The cpprest-lts project also maintains this fork of [WebSocket++](https://github.com/zaphoyd/websocketpp).
- For JSON Schema validation, the [Modern C++ JSON schema validator](https://github.com/pboettch/json-schema-validator) library, which is implemented on top of [JSON for Modern C++](https://github.com/nlohmann/json)
- For creating and validating JSON Web Tokens, the [Thalhammer/jwt-cpp](https://github.com/Thalhammer/jwt-cpp) header only library
- For DNS Service Discovery (DNS-SD), the [Bonjour SDK](https://developer.apple.com/bonjour/) on Windows, and on Linux either [Avahi](https://www.avahi.org/) or Apple's [mDNSResponder](https://opensource.apple.com/tarballs/mDNSResponder/) (another name for Bonjour)
- The [Catch](https://github.com/philsquared/Catch) automated test framework, for unit testing

## Preparation

The following instructions describe how to prepare these external dependencies when building this software.

On Windows, Visual Studio 2015 or higher is required.

On Linux, ``g++`` (the GNU project C++ compiler) is supported; versions including GCC 15 and GCC 11 have been tested.

Notes:
- C++11 [thread-safe function-local static initialization](https://en.cppreference.com/w/cpp/language/storage_duration#Static_local_variables) is required, so **Visual Studio 2013 is not supported**.
- For the same reason, Visual Studio 2015 onwards with ``/Zc:threadSafeInit-``, and GCC with ``--fno-threadsafe-statics``, are also not supported.

Specific instructions for [cross-compiling for Raspberry Pi](Raspberry-Pi.md) are also provided.

### CMake

1. Download and install a recent [CMake stable release](https://cmake.org/download/#latest) for your platform
   Notes:
   - Currently, CMake 3.24 or higher is required in order to use the Conan package manager; version 4.4.0 has been tested
     (CMake 4.2 or higher is required for the Visual Studio 18 2026 generator, but is not a hard project requirement)
   - Pre-built binary distributions are available for many platforms
   - On Linux distributions, the pre-built binary version available via ``apt-get`` may be too out-of-date, e.g. Ubuntu 22.04 LTS (long-term support) has CMake 3.22
     Fetch, build and install a suitable version:
     ```sh
     wget "https://cmake.org/files/v3.24/cmake-3.24.2.tar.gz"
     tar -zxvf cmake-3.24.2.tar.gz
     cd cmake-3.24.2
     ./bootstrap
     make
     sudo make install
     cd ..
     ```
   - Some CMake modules derived from third-party sources are supplied in the [third_party/cmake](../Development/third_party/cmake) directory

### Conan

By default nmos-cpp uses [Conan](https://conan.io) to download most of its dependencies.

1. Install Python 3 if necessary
   Note: The Python scripts directory needs to be added to the `PATH`, so the Conan executable can be found
2. Install or upgrade Conan using `pip install --upgrade conan~=2.20`
   Notes:
   - On some platforms with Python 2 and Python 3 both installed this may need to be `pip3 install --upgrade conan~=2.20`
   - Conan 2.2 or higher is required; dependencies may require a higher version; version 2.35.0 has been tested
   - Conan 1.X is no longer supported
3. Install a [DNS Service Discovery](#dns-service-discovery) implementation, since this isn't currently handled by Conan

Now follow the [Getting Started](Getting-Started.md) instructions directly. Conan is used to download the rest of the dependencies.

The [conanfile.py](../Development/conanfile.py) lists the versions of these dependencies that are tested in CI.
Each CI job that uses Conan prints the `conan.lock` for its resolved dependencies in the log of its "dump conan lockfile" step.
The conanfile is only used to download the dependencies when building nmos-cpp itself; it is not a Conan package recipe.
Other projects use the [nmos-cpp Conan package](https://conan.io/center/recipes/nmos-cpp) from Conan Center Index, whose recipe may require different versions.

If you prefer not to use Conan, you must install Boost, WebSocket++, OpenSSL and C++ REST SDK as detailed below.

### Boost C++ Libraries

If using Conan, this section can be skipped.
<details>
<summary>If not using Conan...</summary>

1. Download a [recent release](http://www.boost.org/users/download/)
   Notes:
   - Boost 1.66.0 or higher is required
   - Versions including 1.91.0 and 1.66.0 have been tested
   - On Linux distributions, a Boost libraries package may already be installed, e.g. Ubuntu 24.04 LTS has Version 1.83.0
2. Expand the archive so that, for example, the boost\_1\_91\_0 directory is at the same level as the nmos-cpp directory
3. Build and stage (or install) the following Boost libraries for your platform/toolset:
   - atomic
   - chrono
   - date_time
   - regex
   - system
   - thread

For example, on Windows, for Visual Studio 2022:
```sh
bootstrap
b2 toolset=msvc-14.3 ^
  --prefix=. ^
  --with-atomic ^
  --with-chrono ^
  --with-date_time ^
  --with-regex ^
  --with-system ^
  --with-thread ^
  --stagedir=x64 ^
  stage ^
  address-model=64
```

For example, on Linux:
```sh
./bootstrap.sh
sudo ./b2 \
  '--prefix=`pwd`' \
  --with-atomic \
  --with-chrono \
  --with-date_time \
  --with-filesystem \
  --with-random \
  --with-regex \
  --with-system \
  --with-thread \
  --stagedir=. \
  stage
```

</details>

### C++ REST SDK

If using Conan, this section can be skipped.
<details>
<summary>If not using Conan...</summary>

1. Get the source code
   - Clone the [repo](https://github.com/cpprest-lts/cpprestsdk/) and its submodules, and check out the v2.10.22+cpprest-lts tag
     The ``git clone`` command option ``--recurse-submodules`` (formerly ``--recursive``) simplifies [cloning a project with submodules](https://git-scm.com/book/en/v2/Git-Tools-Submodules#_cloning_submodules).
     For example:
     ```
     git clone --recurse-submodules --branch v2.10.22+cpprest-lts https://github.com/cpprest-lts/cpprestsdk <home-dir>/cpprestsdk
     ```
     Note: The downloadable archives created by GitHub cannot be used on their own since they don't include submodules.
2. Use CMake to configure for your platform
   - If you're not familiar with CMake, the CMake GUI may be helpful
     - Set the CMake source directory to the Release directory in the cpprestsdk source tree
     - Set the CMake build directory to an appropriate location, e.g. *``<home-dir>``*``/cpprestsdk/Release/build``
   - Set CMake variables to control building C++ REST SDK
   - On Windows:
     - Set ``CPPREST_PPLX_IMPL`` (STRING) to ``winpplx`` to solve a performance issue
     - Set ``CPPREST_EXCLUDE_COMPRESSION`` (BOOL) to ``1`` (true) to avoid [zlib](https://zlib.net/) being required
     - Set ``CMAKE_CONFIGURATION_TYPES`` (STRING) to ``Debug;Release`` to build only those configurations
     - Set ``Boost_USE_STATIC_LIBS`` (BOOL) to ``1`` (true)
   - If CMake cannot find it automatically, set hints for [finding Boost](https://cmake.org/cmake/help/latest/module/FindBoost.html), for example:
     - *Either* set ``Boost_DIR`` (PATH) to the location of the installed BoostConfig.cmake (since Boost 1.70.0)
     - *Or* set ``BOOST_INCLUDEDIR`` (PATH) and ``BOOST_LIBRARYDIR`` (PATH) to the appropriate full paths, e.g. *``<home-dir>``*``/boost_1_91_0``
       and *``<home-dir>``*``/boost_1_91_0/x64/lib`` respectively to match the suggested ``b2`` command
   - Due to interactions with other dependencies, it may also be necessary to explicitly set ``WERROR`` (BOOL) to ``0`` so that compiler warnings are not treated as errors
   - To speed up the build by omitting the C++ REST SDK sample apps and test suite, set ``BUILD_SAMPLES`` and ``BUILD_TESTS`` (BOOL) to ``0`` (false)
3. Use CMake to generate build/project files, and then build *and* install
   The Ninja generator and the Visual Studio generators can be used

**Windows**

For example, for Visual Studio 2022:
```
cd <home-dir>\cpprestsdk\Release
mkdir build
cd build
cmake .. ^
  -G "Visual Studio 17 2022" ^
  -DCPPREST_PPLX_IMPL:STRING="winpplx" ^
  -DCPPREST_EXCLUDE_COMPRESSION:BOOL="1" ^
  -DCMAKE_CONFIGURATION_TYPES:STRING="Debug;Release" ^
  -DBoost_USE_STATIC_LIBS:BOOL="1" ^
  -DBOOST_INCLUDEDIR:PATH="<home-dir>/boost_1_91_0" ^
  -DBOOST_LIBRARYDIR:PATH="<home-dir>/boost_1_91_0/x64/lib" ^
  -DWERROR:BOOL="0" ^
  -DBUILD_SAMPLES:BOOL="0" ^
  -DBUILD_TESTS:BOOL="0"
```

Then, open and build the INSTALL project in the generated cpprestsdk Visual Studio Solution.

Note: Depending on the current user permissions, Visual Studio may need to be run with administrator privileges in order to install C++ REST SDK.

Or on the Developer command line:
```sh
msbuild cpprestsdk.sln /p:Configuration=<Debug-or-Release>
msbuild INSTALL.vcxproj /p:Configuration=<Debug-or-Release>
```

Note: With the CMake configuration options for C++ REST SDK described above, **nmos-cpp** apps themselves may need to be run with administrator privileges on Windows.
This is because the C++ REST SDK implementation uses Windows HTTP Services (WinHTTP) by default, which enforces this requirement when using the "*" wildcard to listen on all interfaces.
Administrator privileges are not required if C++ REST SDK is built with ``CPPREST_HTTP_LISTENER_IMPL`` (STRING) set to ``asio`` (and for consistency ``CPPREST_HTTP_CLIENT_IMPL`` (STRING) also set to ``asio``).

**Linux**

For example, using the default toolchain and dependencies:

```sh
cd <home-dir>/cpprestsdk/Release
mkdir build
cd build
cmake .. \
  -DCMAKE_BUILD_TYPE:STRING="<Debug-or-Release>" \
  -DWERROR:BOOL="0" \
  -DBUILD_SAMPLES:BOOL="0" \
  -DBUILD_TESTS:BOOL="0"
make
sudo make install
```

(To speed up the build, the make ``-j`` option can be used to utilise multiple processor cores, e.g. ``make -j 4``.)

</details>

### WebSocket++

If using Conan, this section can be skipped.
<details>
<summary>If not using Conan...</summary>

WebSocket++ v0.8.4+cpprest-lts is included as a submodule within the C++ REST SDK source tree, so a separate installation is not necessary.

(The [Getting Started](Getting-Started.md) instructions explain how to set ``WEBSOCKETPP_INCLUDE_DIR`` in order to use the included version when building nmos-cpp.)

</details>

### OpenSSL

If using Conan, this section can be skipped.
<details>
<summary>If not using Conan...</summary>

The C++ REST SDK depends on [OpenSSL](https://www.openssl.org/) (to implement secure HTTP and/or secure WebSockets).
The nmos-cpp codebase also uses OpenSSL directly to implement the specific requirements of [AMWA BCP-003-01 Secure Communication in NMOS Systems](https://specs.amwa.tv/bcp-003-01/) and [AMWA BCP-003-02 Authorization in NMOS Systems](https://specs.amwa.tv/bcp-003-02/).

OpenSSL version 3 is recommended, and versions including 3.5.10 and 3.0.13 have been tested.
It is currently also possible to use OpenSSL v1.1.1, although [this OpenSSL release is now end of life](https://www.openssl.org/blog/blog/2023/09/11/eol-111/index.html).

1. Download and install a recent release
   Notes:
   - On Windows, an installer can be downloaded from [Shining Light Productions - Win32 OpenSSL](https://slproweb.com/products/Win32OpenSSL.html)
     The Win64 OpenSSL v3.5.10 installer (latest 3.5 LTS release at the time) has been tested
   - On Linux distributions, an OpenSSL package may already be available
     For example, Ubuntu 22.04 LTS includes OpenSSL v3.0.2

</details>

### Modern C++ JSON schema validator

If using Conan, this section can be skipped.
<details>
<summary>If not using Conan...</summary>

A copy of the source code necessary to use this library is supplied in the [third_party/nlohmann](../Development/third_party/nlohmann) directory.
No installation is necessary.

(The [Getting Started](Getting-Started.md) instructions explain how to set ``NMOS_CPP_USE_SUPPLIED_JSON_SCHEMA_VALIDATOR`` in order to use the supplied version when building nmos-cpp.)

</details>

### jwt-cpp

If using Conan, this section can be skipped.
<details>
<summary>If not using Conan...</summary>

A copy of the source code necessary to use this library is supplied in the [third_party/jwt-cpp](../Development/third_party/jwt-cpp) directory.
No installation is necessary.

(The [Getting Started](Getting-Started.md) instructions explain how to set ``NMOS_CPP_USE_SUPPLIED_JWT_CPP`` in order to use the supplied version when building nmos-cpp.)

</details>

### DNS Service Discovery

**Windows**

On Windows:

1. Download the [Bonjour SDK for Windows v3.0](https://developer.apple.com/download/more/?=Bonjour%20SDK%20for%20Windows) from Apple Developer Downloads
2. Run bonjoursdksetup.exe, which will install the necessary files in e.g. *C:\Program Files\Bonjour SDK*
3. The critical files for building this software are:
   - *Bonjour SDK\Include\dns_sd.h*
   - *Bonjour SDK\Lib\x64\dnssd.lib*
4. The Bonjour service itself needs to be installed on the system where this software is run
   The installer is included in the SDK:
   - *Bonjour SDK\Installer\Bonjour64.msi*

**Linux**

The [Avahi](https://www.avahi.org/) project provides a DNS-SD daemon for Linux, and the *avahi-compat-libdns_sd* library which enables applications to use the original Bonjour *dns_sd.h* API to communicate with the Avahi daemon.

For example, to install the Bonjour compatibility library, Name Service Switch module, and Avahi tools on Ubuntu:
```sh
sudo apt-get install -f libavahi-compat-libdnssd-dev libnss-mdns avahi-utils
```

Alternatively, [Apple's mDNSResponder (also known as ``mdnsd``)](https://github.com/apple-oss-distributions/mDNSResponder) can itself be built from source for Linux. Version 878.200.35 has been tested.

The ``mDNSResponder`` build instructions are quite straightforward. For example, to build and install:
```sh
cd mDNSPosix
make os=linux
sudo make os=linux install
```

(The [Getting Started](Getting-Started.md) instructions explain how to set ``NMOS_CPP_USE_AVAHI`` (BOOL) to ``0`` (false) in order to use ``mDNSResponder`` when building nmos-cpp.)

Notes:
- The [unicast](../Development/third_party/mDNSResponder/unicast.patch) and [permit-over-long-service-types](../Development/third_party/mDNSResponder/permit-over-long-service-types.patch) patches found in this repository is recommended to build the ``mdnsd`` daemon on Linux in order to support unicast DNS-SD.
  ```sh
  patch -p1 <unicast.patch
  patch -p1 <permit-over-long-service-types.patch
  ```
- The [poll-rather-than-select](../Development/third_party/mDNSResponder/poll-rather-than-select.patch) patch found in this repository is recommended to build the ``libdns_sd.lib`` client-side library to communicate successfully with the ``mdnsd`` daemon on Linux hosts where (even moderately) huge numbers of file descriptors may be in use.
  ```sh
  patch -p1 <poll-rather-than-select.patch
  ```
- On systems with IPv6 disabled, the default build of ``mdnsd`` may immediately stop (when run with ``-debug``, the error ``socket AF_INET6: Address family not supported by protocol`` is reported). Prefixing the ``make`` command above with ``HAVE_IPV6=0`` solves this issue at the cost of repeated warnings from the preprocessor during compilation.

### Catch

A copy of the single header version (v1.10.0) is supplied in the [third_party/catch](../Development/third_party/catch) directory.
No installation is necessary.

# What Next?

These [instructions](Getting-Started.md) explain how to build nmos-cpp itself, run the test suite, and try out the registry and node applications.
