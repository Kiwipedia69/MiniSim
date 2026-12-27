from conan import ConanFile


class MiniSimRecipe(ConanFile):
    name = "minisim"
    version = "0.1.0"

    settings = "os", "compiler", "build_type", "arch"

    generators = "CMakeDeps", "CMakeToolchain"

    def build_requirements(self):
        self.test_requires("gtest/1.18.0")