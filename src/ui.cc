#include "noir/ui.h"

#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>

#include "ion/render.h"

namespace {
ImGuiContext* context = nullptr;
constexpr float kGuiRoundingMore = 14.0F;
constexpr float kGuiRoundingLess = 8.0F;
ImFont* font = nullptr;
}  // namespace

void noir::ui::Init() {
  IMGUI_CHECKVERSION();
  void* user_data = nullptr;
  context = ImGui::CreateContext();
  ImGui::SetCurrentContext(context);
  ImGuiIO& imgui_io = ImGui::GetIO();
  imgui_io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
  imgui_io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  imgui_io.ConfigFlags |= ImGuiConfigFlags_IsSRGB;
  font = imgui_io.Fonts->AddFontFromFileTTF("assets/ui.ttf", 24.0F);
  ImGui::PushFont(font);
  ImGuiStyle& style = ImGui::GetStyle();
  style.WindowRounding = kGuiRoundingMore;
  style.ChildRounding = kGuiRoundingMore;
  style.FrameRounding = kGuiRoundingLess;
  style.PopupRounding = kGuiRoundingLess;
  style.ScrollbarRounding = kGuiRoundingLess;
  style.GrabRounding = kGuiRoundingLess;
  style.TabRounding = kGuiRoundingLess;
  style.ScrollbarRounding = 0;
  ImVec4* colors = style.Colors;

  colors[ImGuiCol_Text] = ImVec4(0.92F, 0.92F, 0.92F, 1.00F);
  colors[ImGuiCol_TextDisabled] = ImVec4(0.45F, 0.45F, 0.45F, 1.00F);
  colors[ImGuiCol_WindowBg] = ImVec4(0.10F, 0.10F, 0.10F, 1.00F);
  colors[ImGuiCol_ChildBg] = ImVec4(0.12F, 0.12F, 0.12F, 1.00F);
  colors[ImGuiCol_PopupBg] = ImVec4(0.11F, 0.11F, 0.11F, 0.96F);
  colors[ImGuiCol_Border] = ImVec4(0.24F, 0.24F, 0.24F, 1.00F);
  colors[ImGuiCol_BorderShadow] = ImVec4(0.00F, 0.00F, 0.00F, 0.00F);

  colors[ImGuiCol_FrameBg] = ImVec4(0.17F, 0.17F, 0.17F, 1.00F);
  colors[ImGuiCol_FrameBgHovered] = ImVec4(0.24F, 0.24F, 0.24F, 1.00F);
  colors[ImGuiCol_FrameBgActive] = ImVec4(0.30F, 0.30F, 0.30F, 1.00F);

  colors[ImGuiCol_TitleBg] = ImVec4(0.08F, 0.08F, 0.08F, 1.00F);
  colors[ImGuiCol_TitleBgActive] = ImVec4(0.14F, 0.14F, 0.14F, 1.00F);
  colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.08F, 0.08F, 0.08F, 0.75F);
  colors[ImGuiCol_MenuBarBg] = ImVec4(0.13F, 0.13F, 0.13F, 1.00F);

  colors[ImGuiCol_ScrollbarBg] = ImVec4(0.09F, 0.09F, 0.09F, 1.00F);
  colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.28F, 0.28F, 0.28F, 1.00F);
  colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.38F, 0.38F, 0.38F, 1.00F);
  colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.48F, 0.48F, 0.48F, 1.00F);

  colors[ImGuiCol_CheckMark] = ImVec4(0.90F, 0.90F, 0.90F, 1.00F);
  colors[ImGuiCol_SliderGrab] = ImVec4(0.55F, 0.55F, 0.55F, 1.00F);
  colors[ImGuiCol_SliderGrabActive] = ImVec4(0.80F, 0.80F, 0.80F, 1.00F);

  colors[ImGuiCol_Button] = ImVec4(0.20F, 0.20F, 0.20F, 1.00F);
  colors[ImGuiCol_ButtonHovered] = ImVec4(0.28F, 0.28F, 0.28F, 1.00F);
  colors[ImGuiCol_ButtonActive] = ImVec4(0.36F, 0.36F, 0.36F, 1.00F);

  colors[ImGuiCol_Header] = ImVec4(0.22F, 0.22F, 0.22F, 1.00F);
  colors[ImGuiCol_HeaderHovered] = ImVec4(0.30F, 0.30F, 0.30F, 1.00F);
  colors[ImGuiCol_HeaderActive] = ImVec4(0.38F, 0.38F, 0.38F, 1.00F);

  colors[ImGuiCol_Separator] = ImVec4(0.24F, 0.24F, 0.24F, 1.00F);
  colors[ImGuiCol_SeparatorHovered] = ImVec4(0.45F, 0.45F, 0.45F, 1.00F);
  colors[ImGuiCol_SeparatorActive] = ImVec4(0.65F, 0.65F, 0.65F, 1.00F);

  colors[ImGuiCol_ResizeGrip] = ImVec4(0.30F, 0.30F, 0.30F, 0.50F);
  colors[ImGuiCol_ResizeGripHovered] = ImVec4(0.55F, 0.55F, 0.55F, 0.80F);
  colors[ImGuiCol_ResizeGripActive] = ImVec4(0.80F, 0.80F, 0.80F, 1.00F);

  colors[ImGuiCol_Tab] = ImVec4(0.14F, 0.14F, 0.14F, 1.00F);
  colors[ImGuiCol_TabHovered] = ImVec4(0.28F, 0.28F, 0.28F, 1.00F);
  colors[ImGuiCol_TabDimmed] = ImVec4(0.23F, 0.23F, 0.23F, 1.00F);

  colors[ImGuiCol_PlotLines] = ImVec4(0.75F, 0.75F, 0.75F, 1.00F);
  colors[ImGuiCol_PlotLinesHovered] = ImVec4(0.95F, 0.95F, 0.95F, 1.00F);
  colors[ImGuiCol_PlotHistogram] = ImVec4(0.70F, 0.70F, 0.70F, 1.00F);
  colors[ImGuiCol_PlotHistogramHovered] = ImVec4(0.90F, 0.90F, 0.90F, 1.00F);

  colors[ImGuiCol_TextSelectedBg] = ImVec4(0.45F, 0.45F, 0.45F, 0.45F);
  colors[ImGuiCol_DragDropTarget] = ImVec4(0.85F, 0.85F, 0.85F, 0.90F);
  colors[ImGuiCol_NavHighlight] = ImVec4(0.75F, 0.75F, 0.75F, 1.00F);

  ImGui_ImplGlfw_InitForOpenGL(ion::render::GetWindow(), true);
  ImGui_ImplOpenGL3_Init("#version 150");
}

void noir::ui::NewFrame(std::shared_ptr<World>&) {
  ImGui::SetCurrentContext(context);
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplGlfw_NewFrame();
  ImGui::NewFrame();
}

void noir::ui::Update(std::shared_ptr<World>&) {
  noir::ui::Begin("Hello", kDialog);
  ImVec2 window_size = ImGui::GetWindowSize();
  ImVec2 text_size = ImGui::CalcTextSize("Noir is a game about death.");
  ImGui::SetCursorPos(ImVec2((window_size.x - text_size.x) * 0.5F,
                             (window_size.y - text_size.y) * 0.5F));
  ImGui::Text("Noir is a game about death.");
  float button_width = ImGui::CalcTextSize("Start").x +
                       (ImGui::GetStyle().FramePadding.x * 2.0F);
  ImGui::SetCursorPosX(ImGui::GetCursorPosX() +
                       ImGui::GetContentRegionAvail().x - button_width);
  ImGui::Button("Start");
  ImGui::End();
}

void noir::ui::Render(std::shared_ptr<World>&) {
  ImGui::SetCurrentContext(context);
  ImGui::Render();
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void noir::ui::Quit() {
  ImGui::PopFont();
  ImGui::SetCurrentContext(context);
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext(context);
}

void noir::ui::Begin(const std::string& name, WindowType type) {
  auto size = ion::render::GetWindowSize();
  switch (type) {
    case kDialog:
    default:
      ImGui::SetNextWindowPos(ImVec2(0.2 * size.x, 0.7 * size.y),
                              ImGuiCond_Always);
      ImGui::SetNextWindowSize(ImVec2(0.6 * size.x, 0.2 * size.y),
                               ImGuiCond_Always);
  }
  ImGui::Begin(name.c_str(), nullptr, ImGuiWindowFlags_NoDecoration);
}
