#include "Input.hpp"

#include <windows.h>

namespace renderer {

void Input::beginFrame()
{
    for (int key = 0; key < static_cast<int>(current_.size()); ++key) {
        current_[static_cast<size_t>(key)] = (GetAsyncKeyState(key) & 0x8000) != 0;
    }
}

bool Input::down(int key) const
{
    return key >= 0 && key < static_cast<int>(current_.size()) && current_[static_cast<size_t>(key)];
}

bool Input::pressed(int key) const
{
    return key >= 0 && key < static_cast<int>(current_.size()) && down(key) && !previous_[static_cast<size_t>(key)];
}

void Input::endFrame()
{
    previous_ = current_;
}

} // namespace renderer
