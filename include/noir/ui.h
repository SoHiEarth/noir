#ifndef NOIR_UI_H
#define NOIR_UI_H

#include <ion/api.h>

namespace noir::ui {
void Init();
void NewFrame(std::shared_ptr<World>&);
void Update(std::shared_ptr<World>&);
void Render(std::shared_ptr<World>&);
void Quit();
}  // namespace noir::ui

#endif  // NOIR_UI_H
