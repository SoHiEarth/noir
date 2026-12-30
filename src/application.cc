#include "noir/application.h"
#include <glad/glad.h>

// Include block to load glfw3 after glad

#include "noir/assets.h"
#include "noir/log.h"
#include <AL/al.h>
#include <GLFW/glfw3.h>
#include <box2d/box2d.h>
#include <entt/entt.hpp>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <stb_image.h>
#include <string>

namespace {
ImFont *font;
bool imgui_initialized = false;
} // namespace

void noir::Application::Init() {
  noir::Log(noir::INFO, std::format("Noir v{}", BUILD_VERSION));
  if (!glfwInit()) {
    throw std::runtime_error("Failed to initialize GLFW");
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  GLFWmonitor *monitor = glfwGetPrimaryMonitor();
  this->window = glfwCreateWindow(
      640, 480, ("Noir" + std::string(BUILD_VERSION)).c_str(), monitor, NULL);
  if (!window) {
    glfwTerminate();
    throw std::runtime_error("Failed to create GLFW window");
  }

  glfwMakeContextCurrent(window);
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    throw std::runtime_error("Failed to initialize GLAD");
  }
  glEnable(GL_DEPTH_TEST);
  glDisable(GL_BLEND);
  glfwSetFramebufferSizeCallback(window,
                                 [](GLFWwindow *window, int width, int height) {
                                   glViewport(0, 0, width, height);
                                 });
  noir::Log(noir::INFO, "Initialized OpenGL");

  noir::AssetPack core_assets =
      noir::LoadAssets(std::filesystem::path("assets/core.xml"));

  IMGUI_CHECKVERSION();
  ImGui::SetCurrentContext(ImGui::CreateContext());
  auto &io = ImGui::GetIO();
  font = io.Fonts->AddFontFromFileTTF(core_assets.GetPath("core_font").c_str(),
                                      16.0f);
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  io.ConfigFlags |= ImGuiConfigFlags_IsSRGB;
  ImGui::StyleColorsDark();
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init("#version 330");
  imgui_initialized = true;
}

void noir::Application::Run() {
  ImGui::PushFont(font);
  while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    glClear(GL_COLOR_BUFFER_BIT);

    // Render OpenGL content here
    ImGui::Begin("Scene Manager");
    ImGui::Text("Noir v%s", BUILD_VERSION);
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
  }
  ImGui::PopFont();
}

void noir::Application::Quit() {
  if (imgui_initialized) {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
  }
  glfwDestroyWindow(window);
  glfwTerminate();
}
