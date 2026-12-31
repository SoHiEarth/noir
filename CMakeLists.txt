cmake_minimum_required(VERSION 3.10)
string(TIMESTAMP BUILD_TIMESTAMP "%Y%m%d-%H%M%S")
project(noir VERSION 1.0.0 LANGUAGES C CXX)

add_subdirectory(ion)
find_package(ImGui CONFIG REQUIRED)
add_executable(noir)

target_compile_features(noir PRIVATE cxx_std_20)
target_compile_definitions(noir PRIVATE BUILD_VERSION="${BUILD_TIMESTAMP}")
target_include_directories(noir PRIVATE ${CMAKE_SOURCE_DIR}/include)
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cc)
target_sources(noir PRIVATE ${SOURCES})
target_link_libraries(noir PRIVATE
  ion::base
  imgui::imgui
)
