#include "noir/application.h"

#include <glad/glad.h>
#include <ion/api.h>

#include <format>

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
}

void noir::Application::Run() {
  auto pipeline_settings = PipelineSettings{
      .render_to_output_buffer = true,
  };
  auto pipeline = BasePipeline{};
  auto defaults = Defaults{};

  while (!glfwWindowShouldClose(ion::render::GetWindow())) {
    glfwPollEvents();
    ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kPreUpdate);
    ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kUpdate);
    pipeline.Render(world, pipeline_settings);
    ion::render::UnbindFramebuffer();
    ion::render::Clear();
    ion::render::Present();
    ion::systems::UpdateSystems(world, ion::systems::UpdatePhase::kLateUpdate);
  }
}

void noir::Application::Quit() {
  ion::physics::Quit();
  ion::script::Quit();
  ion::render::Quit();
}
