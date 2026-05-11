from conan import ConanFile
from conan.tools.cmake import CMakeToolchain

BOOST_LIBS = (
    "atomic",
    "charconv",
    "chrono",
    "cobalt",
    "container",
    "context",
    "contract",
    "coroutine",
    "date_time",
    "exception",
    "fiber",
    "filesystem",
    "graph",
    "graph_parallel",
    "iostreams",
    "json",
    "locale",
    "log",
    "math",
    "mpi",
    "nowide",
    "process",
    "program_options",
    "python",
    "random",
    "regex",
    "serialization",
    "stacktrace",
    "system",
    "test",
    "thread",
    "timer",
    "type_erasure",
    "url",
    "wave",
)

BOOST_OPTIONS = {
    f"without_{_name}": True
    for _name in BOOST_LIBS
    if _name
    not in [
        "date_time",
        "process",
        "system",
        "filesystem",
        "atomic",
        "context",
    ]
}
BOOST_OPTIONS.update({"shared": False})


class ExampleRecipe(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    generators = "CMakeDeps"

    def requirements(self):
        self.requires("glaze/6.0.1")
        self.requires("cli11/2.6.0")
        self.requires("magic_enum/0.9.7")
        # self.requires("boost/1.90.0", options=BOOST_OPTIONS)
        self.requires("fmt/12.1.0", options={"header_only": True})

    def generate(self):
        tc = CMakeToolchain(self)
        tc.user_presets_path = ""
        tc.generate()
