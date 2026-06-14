#pragma once

#include <array>

namespace renderer {

class Input {
public:
    void beginFrame();
    bool down(int key) const;
    bool pressed(int key) const;
    void endFrame();

private:
    std::array<bool, 256> current_ = {};
    std::array<bool, 256> previous_ = {};
};

} // namespace renderer
