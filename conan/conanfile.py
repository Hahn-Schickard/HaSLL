from conans import ConanFile, CMake, tools
from conans.tools import load, os_info
import re
import os


class PackageConan(ConanFile):
    license = "LICENSE"
    url = "https://git.hahn-schickard.de/software-sollutions/application-enginnering/internal/hasll/"
    description = "A Logging library based on SPD Log."
    topics = ("conan", "spdlog", "logging")
    build_requires = "gtest/1.8.1@bincrafters/stable", "nlohmann_json/3.7.3"
    requires = "spdlog/1.5.0"
    settings = "cppstd", "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False],
               "fPIC": [True, False],
               "async_logging": [True, False]}
    default_options = {"shared": True,
                       "fPIC": True,
                       "async_logging": True}
    default_user = "Hahn-Schickard"
    exports_sources = "../*", "!../conan/*", "!../build/*", "!../.vscode/*", "!../.gitlab/*", "!../log/*",
    _cmake = None

    @property
    def _source_directory(self):
        return ".."

    def set_name(self):
        content = load(os.path.join(self._source_directory, "CMakeLists.txt"))
        name = re.search("set\(THIS (.*)\)", content).group(1)
        self.name = name.strip()

    def set_version(self):
        git = tools.Git(folder=self._source_directory)
        tag = git.get_tag()
        if tag is not None and "Release_" in tag:
            self.version = tag.removeprefix("Release_")
            self.default_channel = "stable"
        else:
            self.version = git.get_revision()
            self.default_channel = "development"

    def config_options(self):
        if self.settings.os == "Windows":
            del self.options.fPIC

    def _configure_cmake(self):
        if self._cmake:
            return self._cmake
        self._cmake = CMake(self)
        self._cmake.verbose = True
        self._cmake.definitions["ENABLE_ASYNC_LOGGING"] = self.options.async_logging
        self._cmake.configure()
        return self._cmake

    def build(self):
        cmake = self._configure_cmake()
        cmake.build()

    def test(self):
        cmake = self._configure_cmake()
        cmake.test()
        self.run(os.sep.join(["unit_tests", "Unit_Tests_Runner --verbose"]))

    def package(self):
        cmake = self._configure_cmake()
        cmake.install()

    def package_info(self):
        self.cpp_info.names["cmake_find_package"] = self.name
        self.cpp_info.names["cmake_find_package_multi"] = self.name
        self.cpp_info.libs = tools.collect_libs(self)
