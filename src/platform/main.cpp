#include <game_main.h>
#include <imgui.h>
#include <iostream>
#include <raylib.h>
#include <rlImGui.h>

#define SCREEN_WIDTH        800
#define SCREEN_HEIGHT       600

int main() {
#if PRODUCTION_BUILD == 1
  SetTraceLogLevel(LOG_NONE);
#endif
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Cpp Terraria Clone");
  SetExitKey(KEY_NULL); // disable ESC key from closing the window
  SetTargetFPS(240);

#pragma region "imgui setup"
  rlImGuiSetup(true);
  ImGuiIO &io = ImGui::GetIO();
  io.ConfigFlags += ImGuiConfigFlags_DockingEnable;
  io.FontGlobalScale = 2.0f;
#pragma endregion

  if (!game_start()) {
    return 0;
  }

  while (!WindowShouldClose()) {
    BeginDrawing();

#pragma region "imgui setup"
    rlImGuiBegin();
    // docking styling
    ImGui::PushStyleColor(ImGuiCol_WindowBg, {});
    ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, {});
    ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
    ImGui::PopStyleColor(2);
#pragma endregion

    if (!game_update()) {
      CloseWindow();
    }

    rlImGuiEnd();
    EndDrawing();
  }

  rlImGuiShutdown();
  CloseWindow();
  close_game();
  return 0;
}
