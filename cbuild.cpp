#define CBUILD_IMPLEMENTATION
#include "cbuild.h"
#include <vector>
#include <iostream>
#include <chrono>
#include <unordered_map>
#include <filesystem>

// Settings
#define OUT_DIR "bin"
#define COMMON_FLAGS \
    "-std=c++23", \
    "-Wl,-rpath,$ORIGIN", \
    "-ggdb" \

// Checking for platform
#if defined(__linux__)
  #define LIBF OUT_DIR "/libcore.so"
  #define LIBS linux_libs
  #define LIBV OUT_DIR "/libvendors.so"
#else
  #define LIBF OUT_DIR "/libcore.dll"
  #define LIBS windows_libs
  #define LIBV OUT_DIR "/libvendors.dll"
#endif

namespace fs = std::filesystem;

// The list of libraries to be copied from vendors to the executable directory
std::unordered_map<std::string, std::string> linux_libs = {
  { "./vendors/SDL2/lib/libSDL2-2.0.so.0", "./bin/libSDL2-2.0.so.0" },
  { "./vendors/SDL2/lib/libSDL2_mixer-2.0.so.0", "./bin/libSDL2_mixer-2.0.so.0" },
  { "./vendors/SDL2/lib/libSDL2_ttf-2.0.so.0", "./bin/libSDL2_ttf-2.0.so.0" },
};

std::unordered_map<std::string, std::string> windows_libs = {
  {"./vendors/SDL2/lib/SDL2.dll", "./bin/SDL2.dll"},
  {"./vendors/SDL2/lib/SDL2_mixer.dll", "./bin/SDL2_mixer.dll"},
  {"./vendors/SDL2/lib/SDL2_ttf.dll", "./bin/SDL2_ttf.dll"}
};


// :core
void build_core() {
  CBuild build = {0};
  cbuild_cc(&build, "g++");
  cbuild_jobs(&build, 8);
  cbuild_out(&build, LIBF);
  cbuild_flags(
    &build,
    "-fPIC",
    "-shared",
    COMMON_FLAGS
  #if defined(__linux__)
  #else
    , "-DAPIENTRY"
  #endif
  );
  cbuild_include_paths(
    &build,
    ".",
    "./vendors/glad/include",
    "./vendors/imgui/include",
    "./vendors/json",
    "./vendors/stb",
    "./vendors/glm",
    "./vendors/SDL2",
    "./core"
  );
  cbuild_lib_paths(
    &build,
    "./bin/",
    "./vendors/SDL2/lib/"
  );

#if defined(__linux__)
  cbuild_libs(
    &build,
    "vendors",
    "GL",
    "GLU",
    "m",
    "SDL2",
    "SDL2_mixer",
    "SDL2_ttf"
  );
#else
  cbuild_libs(
    &build,
    "vendors",
    "mingw32",
    "SDL2",
    "opengl32",
    "SDL2_mixer",
    "SDL2_ttf",
    "gdi32",
    "glu32"
  );
#endif
  cbuild_srcs(
    &build,
    "./core/ecs/ecs.cpp",
    "./core/spritesheet/spritesheet.cpp",
    "./core/animator/animator.cpp",
    "./core/base/utils.cpp",
    "./core/base/error.cpp",
    "./core/window/window.cpp",
    "./core/audio/audio.cpp",
    "./core/imgui/core_imgui.cpp",
    "./core/shader/shader.cpp",
    "./core/texture/texture.cpp",
    "./core/buffers/vertex_buffer.cpp",
    "./core/buffers/index_buffer.cpp",
    "./core/buffers/vertex_array.cpp",
    "./core/buffers/frame_buffer.cpp",
    "./core/renderer/renderer.cpp",
    "./core/renderer/scene_renderer.cpp",
    "./core/camera/camera.cpp",
    "./core/font/font.cpp",
    "./core/ui/ui.cpp",
    "./core/scene/scene.cpp",
    "./core/frame_controller/frame_controller.cpp",
    "./core/rect/rect.cpp"
  );
  cbuild_execute(&build);
}

// :vendors
void build_vendors() {
  CBuild build = {0};
  cbuild_cc(&build, "g++");
  cbuild_jobs(&build, 8);
  cbuild_out(&build, LIBV);
  cbuild_flags(
    &build,
    "-fPIC",
    "-shared",
    COMMON_FLAGS
  );
  cbuild_include_paths(
    &build,
    ".",
    "./vendors/glad/include",
    "./vendors/imgui/include",
    "./vendors/json",
    "./vendors/stb",
    "./vendors/glm",
    "./vendors/SDL2",
    "./core"
  );
  cbuild_lib_paths(
    &build,
    "./bin/",
    "./vendors/SDL2/lib/"
  );
#if defined(__linux__)
  cbuild_libs(
    &build,
    "vendors",
    "GL",
    "GLU",
    "m",
    "SDL2",
    "SDL2_mixer",
    "SDL2_ttf"
  );
#else
  cbuild_libs(
    &build,
    "mingw32",
    "SDL2",
    "opengl32",
    "SDL2_mixer",
    "SDL2_ttf"
  );
#endif
  cbuild_srcs(
    &build,
    "vendors/glad/src/gl.c",
    "vendors/stb/stb_image.c",
    "./vendors/imgui/src/imgui.cpp",
    "./vendors/imgui/src/imgui_demo.cpp",
    "./vendors/imgui/src/imgui_draw.cpp",
    "./vendors/imgui/src/imgui_impl_opengl3.cpp",
    "./vendors/imgui/src/imgui_impl_sdl2.cpp",
    "./vendors/imgui/src/imgui_tables.cpp",
    "./vendors/imgui/src/imgui_widgets.cpp",
    "./vendors/imgui/src/imgui_stdlib.cpp",
    "./vendors/json/json/json_reader.cpp",
    "./vendors/json/json/json_value.cpp",
    "./vendors/json/json/json_writer.cpp"
  );
  cbuild_execute(&build);
}

// :game
void build_game(int argc, char** argv) {
  CBuild build = {0};
  cbuild_cc(&build, "g++");
  cbuild_jobs(&build, 8);
  cbuild_out(&build, OUT_DIR "/game");
  cbuild_flags(
    &build,
    COMMON_FLAGS
  );
  cbuild_include_paths(
    &build,
    ".",
    "./vendors/glad/include",
    "./vendors/imgui/include",
    "./vendors/json",
    "./vendors/stb",
    "./vendors/glm",
    "./core",
    "./game/",
    "./vendors/SDL2"
  );
  cbuild_lib_paths(
    &build,
    "./bin/",
    "./vendors/SDL2/lib/"
  );
#if defined(__linux__)
  cbuild_libs(
    &build,
    "vendors",
    "core",
    "SDL2main",
    "GL",
    "GLU",
    "m",
    "SDL2",
    "SDL2_mixer",
    "SDL2_ttf"
  );
#else
  cbuild_libs(
    &build,
    "mingw32",
    "SDL2",
    "opengl32",
    "SDL2_mixer",
    "SDL2_ttf",
    "vendors",
    "core"
  )
#endif
  // :src
  cbuild_srcs(
    &build,
    "./game/map/map_renderer.cpp",
    "./game/main.cpp"
  );
  cbuild_execute(&build);
  cbuild_run_bin(&build, argc, argv);
}

void move_libraries() {
  printf("\n");
  cbuild_log("Copying over the library files.\n");
  cbuild_mkdir(OUT_DIR);
  for (const auto& [from, to] : LIBS) {
    cbuild_log("Copying: %s -> %s\n", from.c_str(), to.c_str());
    fs::copy_file(from, to, fs::copy_options::overwrite_existing);
  }
}

void print_usage() {
  std::cout << "[Usage]: ./cbuild [options]" << std::endl;
  std::cout << "[Options]:\n";
  std::cout << "  vendors: Builds vendors\n";
  std::cout << "  core: Builds core\n";
  std::cout << "  game: Builds testbed\n";
  std::cout << "  all: Builds everything\n";
}

int main(int argc, char** argv) {
  cbuild_rebuild_itself(argc, argv, "g++");

  std::vector<std::string> args(argv, argv + argc);

  args.erase(args.begin());

  if (!args.size())
    print_usage();

  auto start = std::chrono::high_resolution_clock::now();

  move_libraries();

  for (auto& arg : args) {
    if (arg == "vendors") {
      build_vendors();
    } else if (arg == "core") {
      build_core();
    } else if (arg == "game") {
      build_game(argc, argv);
    } else if (arg == "all") {
      build_vendors();
      build_core();
      build_game(argc, argv);
    }
  }

  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> duration = end - start;
  std::cout << "[LOG]: Build took: " << duration.count() << " seconds" << std::endl;

  return 0;
}
