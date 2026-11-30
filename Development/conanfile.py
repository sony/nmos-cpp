from conan import ConanFile


class NmosCppConan(ConanFile):
    settings = "os", "arch", "compiler", "build_type"
    generators = "CMakeDeps"
    default_options = {
        "boost/*:shared": False,
    }

    def requirements(self):
        self.requires("boost/1.91.0")
        self.requires("cpprestsdk/2.10.21+cpprest-lts")
        self.requires("websocketpp/0.8.4+cpprest-lts")
        self.requires("openssl/3.5.7")
        self.requires("json-schema-validator/2.4.0")
        self.requires("nlohmann_json/3.12.0")
        self.requires("zlib/1.3.2")
        self.requires("jwt-cpp/0.7.2")
