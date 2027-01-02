#include "noir/application.h"

#include <glad/glad.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <ion/api.h>

#include <format>

#include "noir/ui.h"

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
  noir::ui::Init();
  ion::systems::RegisterSystem({
      .name = "Script System",
      .phase = ion::systems::UpdatePhase::kUpdate,
      .condition = ion::systems::UpdateCondition::kWhenPlaying,
      .function = ion::script::Update,
  });
  ion::systems::RegisterSystem({
      .name = "Physics System",
      .phase = ion::systems::UpdatePhase::kUpdate,
      .condition = ion::systems::UpdateCondition::kWhenPlaying,
      .function = ion::physics::Update,
  });
  ion::systems::RegisterSystem({
      .name = "Noir UI (Pre-Update)",
      .phase = ion::systems::UpdatePhase::kPreUpdate,
      .condition = ion::systems::UpdateCondition::kAlways,
      .function = noir::ui::NewFrame,
  });
  ion::systems::RegisterSystem({
      .name = "Noir UI (Update)",
      .phase = ion::systems::UpdatePhase::kUpdate,
      .condition = ion::systems::UpdateCondition::kAlways,
      .function = noir::ui::Update,
  });
  ion::systems::RegisterSystem({
      .name = "Noir UI (Render)",
      .phase = ion::systems::UpdatePhase::kLateUpdate,
      .condition = ion::systems::UpdateCondition::kAlways,
      .function = noir::ui::Render,
  });
  world = World::Create("assets/Default.world");
}

void noir::Application::Run() {
  ion::log::Info("Building pipeline.");
  auto pipeline_settings = PipelineSettings{
      .render_to_output_buffer = true,
  };
  auto pipeline = BasePipeline{};
  auto defaults = Defaults{};

  ion::log::Info("Entering main loop.");
  while (!glfwWindowShouldClose(ion::render::GetWindow())) {
    glfwPollEvents();
    ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kPreUpdate);
    ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kUpdate);
    pipeline.Render(world, pipeline_settings);
    ion::render::UnbindFramebuffer();
    ion::render::Clear();
    ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kLateUpdate);
    ion::render::Present();
  }
}

void noir::Application::Quit() {
  ion::log::Info("Terminating.");
  noir::ui::Quit();
  ion::physics::Quit();
  ion::script::Quit();
  ion::render::Quit();
}
