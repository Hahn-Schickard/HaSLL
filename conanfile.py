from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.files import load, copy, collect_libs
from conan.tools.cmake import cmake_layout, CMake, CMakeToolchain
import re
import os


class PackageConan(ConanFile):
    # @+ START USER META CONFIG
    license = "Apache 2.0"
    url = "https://git.hahn-schickard.de/software-sollutions/application-enginnering/internal/hasll/"
    description = "A Logging library based on SPD Log."
    topics = ("conan", "spdlog", "logging")
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False],
               "fPIC": [True, False],
               "async_logging": [True, False]}
    default_options = {"shared": True,
                       "fPIC": True,
                       "async_logging": True}
    default_user = "Hahn-Schickard"
    # @- END USER META CONFIG
    exports = [
        "CMakeLists.txt",
        "conanfile.py"
    ]
    exports_sources = [
        "cmake*",
        "includes*",
        "sources*",
        "CMakeLists.txt",
        "conanfile.py",
        # @+ START USER EXPORTS
        "exampleConfig.json"
        # @- END USER EXPORTS
    ]
    generators = "CMakeDeps"
    package_type = "library"
    short_paths = True

    @property
    def cwd(self):
        return os.path.dirname(os.path.realpath(__file__))

    @property
    def full_name(self):
        content = load(self, path=os.path.join(
            self.recipe_folder, 'CMakeLists.txt'))
        return re.search('set\(THIS (.*)\)', content).group(1).strip()

    def set_name(self):
        self.name = self.full_name.lower()

    def validate(self):
        if self.settings.compiler.get_safe("cppstd"):
            check_min_cppstd(self, "17")

    def requirements(self):
        # @+ START USER REQUIREMENTS
        self.requires("fmt/[~12.1]",
                      headers=True,
                      libs=True,
                      transitive_headers=True,
                      transitive_libs=True
                      )
        self.requires("spdlog/[~1.17]",
                      visible=False
                      )
        self.requires("nlohmann_json/[~3.12]",
                      visible=False
                      )
        # @- END USER REQUIREMENTS

    def build_requirements(self):
        # @+ START USER BUILD REQUIREMENTS
        self.test_requires("gtest/[~1.17]")
        # @- END USER BUILD REQUIREMENTS

    def configure(self):
        # @+ START USER REQUIREMENTS OPTION CONFIGURATION
        self.options["gtest/*"].shared = True
        self.options["fmt/*"].header_only = True
        self.options["spdlog/*"].header_only = True
        # @- END USER REQUIREMENTS OPTION CONFIGURATION

    def layout(self):
        cmake_layout(self)

    def config_options(self):
        if self.settings.os == 'Windows':
            del self.options.fPIC

    def generate(self):
        tc = CMakeToolchain(self)
        tc.user_presets_path = False
        tc.variables['STATIC_CODE_ANALYSIS'] = False
        tc.variables['RUN_TESTS'] = False
        tc.variables['COVERAGE_TRACKING'] = False
        tc.variables['CMAKE_CONAN'] = False
        tc.variables['VERBOSE_FILE_INCLUSION'] = False
        # @+ START USER CMAKE OPTIONS
        tc.variables['ENABLE_ASYNC_LOGGING'] = self.options.async_logging
        # @- END USER CMAKE OPTIONS
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        cmake = CMake(self)
        cmake.install()
        copy(self, pattern='LICENSE', dst='licenses', src=self.cwd)
        copy(self, pattern='NOTICE', dst='licenses', src=self.cwd)
        copy(self, pattern='AUTHORS', dst='licenses', src=self.cwd)

    def package_info(self):
        self.cpp_info.libs = ["HaSLL_Interface", "HaSLL_SPD_Repo"]
        self.cpp_info.set_property("cmake_find_mode", "both")
        # @+ START USER DEFINES
        if self.options.async_logging:
            self.cpp_info.defines.append("ASYNC_LOGGING")
        self.cpp_info.requires = ["fmt::fmt"]
        # @- END USER DEFINES
        self.cpp_info.set_property("cmake_file_name", self.full_name)
        cmake_target_name = self.full_name + "::" + self.full_name
        self.cpp_info.set_property("cmake_target_name", cmake_target_name)
