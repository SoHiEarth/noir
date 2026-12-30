#include "noir/application.h"

#include <glad/glad.h>

// Include block to load glfw3 after glad

#include <AL/al.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "ion/base_pipeline.h"
#include "ion/defaults.h"
#include "ion/log.h"
#include "ion/physics.h"
#include "ion/render.h"
#include "ion/script.h"
#include "ion/systems.h"
#include "ion/world.h"

namespace {
std::shared_ptr<World> world = nullptr;
}  // namespace

void noir::Application::Init() {
  ion::log::Info(std::format("Noir v{}, on ion-base v{}, build {}",
                             BUILD_VERSION, ION_BUILD_VERSION,
                             ION_BUILD_TIMESTAMP));
  ion::render::Init();
  ion::script::Init();
  ion::physics::Init();
  ion::systems::RegisterSystem(
      {.name="Script System", .phase=ion::systems::UpdatePhase::kUpdate,
       .condition=ion::systems::UpdateCondition::kWhenPlaying, .function=ion::script::Update,});
  ion::systems::RegisterSystem(
      {.name="Physics System", .phase=ion::systems::UpdatePhase::kUpdate,
       .condition=ion::systems::UpdateCondition::kWhenPlaying, .function=ion::physics::Update,});

  IMGUI_CHECKVERSION();
  ImGui::SetCurrentContext(ImGui::CreateContext());
  auto& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  io.ConfigFlags |= ImGuiConfigFlags_IsSRGB;
  ImGui::StyleColorsDark();
  ImGui_ImplGlfw_InitForOpenGL(ion::render::GetWindow(), true);
  ImGui_ImplOpenGL3_Init("#version 330");
}

void noir::Application::Run() {
  auto pipeline_settings = PipelineSettings{};
  auto pipeline = BasePipeline{};
  auto defaults = Defaults{};

  while (!glfwWindowShouldClose(ion::render::GetWindow())) {
    glfwPollEvents();
    ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kPreUpdate);

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // Render OpenGL content here
    ImGui::Begin("Scene Manager");
    ImGui::Text("Noir v%s", BUILD_VERSION);
    ImGui::End();

    ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kUpdate);
    pipeline.Render(world, pipeline_settings);
    ion::render::UnbindFramebuffer();
    ion::render::Clear();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    ion::render::Present();
    ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kLateUpdate);
  }
}

void noir::Application::Quit() {
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  ion::physics::Quit();
  ion::script::Quit();
  ion::render::Quit();
}
