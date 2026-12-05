cmake_minimum_required(VERSION 3.20)
project(ParticlePlayground VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 生成 compile_commands.json，供 clangd 等编辑器工具读取真实编译参数
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# MinGW 版 CMake 自带的下载器没有根证书，必须显式指定，否则 FetchContent 会 SSL 报错。
# 这一行必须在任何 FetchContent_Declare 之前。
set(CMAKE_TLS_CAINFO "${CMAKE_CURRENT_SOURCE_DIR}/cmake/cacert.pem")

include(FetchContent)

# 只编译 raylib 本体，不编译它自带的示例和游戏
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)

FetchContent_Declare(raylib
  URL https://codeload.github.com/raysan5/raylib/tar.gz/refs/tags/6.2
  URL_HASH SHA256=df7a13129b1bec9e73a6962efff170beba310ee6eab8f94cd000b7316b4db5ee
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(raylib)

# 把 raylib 的头文件当作系统头文件：只报告我们自己代码的警告，
# 不报告第三方库内部的警告（例如 raymath.h 的初始化列表风格）。
set_target_properties(raylib PROPERTIES
  INTERFACE_SYSTEM_INCLUDE_DIRECTORIES $<TARGET_PROPERTY:raylib,INTERFACE_INCLUDE_DIRECTORIES>
)

add_executable(particle_playground
  src/main.cpp
  src/Particle.cpp
)

target_link_libraries(particle_playground PRIVATE raylib)

# 编译警告：让编译器帮忙发现问题
if(MSVC)
  target_compile_options(particle_playground PRIVATE /W4)
else()
  target_compile_options(particle_playground PRIVATE -Wall -Wextra -Wpedantic)
endif()

# 在 Windows 上以 GUI 子系统链接会隐藏控制台；这里保留控制台，方便看 printf 调试输出。
if(WIN32)
  set_target_properties(particle_playground PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}"
  )
endif()
