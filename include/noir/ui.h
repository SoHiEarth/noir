#ifndef NOIR_UI_H
#define NOIR_UI_H

#include <ion/api.h>

namespace noir::ui {

enum WindowType {
  kDialog,
};

void Init();
void NewFrame(std::shared_ptr<World>&);
void Update(std::shared_ptr<World>&);
void Render(std::shared_ptr<World>&);
void Quit();

void Begin(const std::string& name, WindowType type);
}  // namespace noir::ui

#endif  // NOIR_UI_H
