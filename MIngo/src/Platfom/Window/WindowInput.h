#pragma once
#include "Mingo/input.h"
namespace Mingo {
    class WindowInput:public Input
    {
    protected:
        bool IsKeyPressedImp(int keycode) override;
        bool IsMousePressedImp(int button) override;
        std::pair<float, float> GetMousePositionImp() override;
        float GetMouseXImp() override;
        float GetMouseYImp() override;
    };
}