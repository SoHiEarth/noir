cmake_minimum_required(VERSION 3.10)
project(noir VERSION 1.0.0 LANGUAGES CXX)
find_package(OpenAL CONFIG REQUIRED)
find_package(box2d CONFIG REQUIRED)
find_package(EnTT CONFIG REQUIRED)
find_package(Freetype REQUIRED)
find_package(fmt CONFIG REQUIRED)
find_package(glad CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(ImGui CONFIG REQUIRED)
find_package(OpenGL REQUIRED)
find_package(Stb REQUIRED)
find_package(pugixml CONFIG REQUIRED)
add_executable(noir)
target_compile_features(noir PRIVATE cxx_std_20)
string(TIMESTAMP BUILD_TIMESTAMP "%Y%m%d-%H%M%S")
target_compile_definitions(noir PRIVATE BUILD_VERSION="${BUILD_TIMESTAMP}")
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cc)
target_sources(noir PRIVATE ${SOURCES})
target_include_directories(noir PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(noir PRIVATE
  box2d::box2d
  EnTT::EnTT
  Freetype::Freetype
  fmt::fmt
  glad::glad
  glfw
  glm::glm
  imgui::imgui
  OpenGL::GL
  OpenAL::OpenAL
  pugixml::pugixml
)
