from conan import ConanFile
from conan.tools.cmake import CMakeToolchain


class ExampleRecipe(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps"

    def requirements(self):
        self.requires("glaze/6.0.1")
        self.requires("cli11/2.6.0")
        self.requires("magic_enum/0.9.7")
        self.requires("fmt/12.1.0", options={"header_only": True})
        self.requires("centipede/[*]")
        self.requires("spdlog/1.16.0", options={"use_std_fmt": True})  # type: ignore

    def generate(self):
        tc = CMakeToolchain(self)
        tc.user_presets_path = ""
        tc.generate()
