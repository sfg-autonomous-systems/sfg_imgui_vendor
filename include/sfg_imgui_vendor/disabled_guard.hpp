#pragma once

namespace sfg_imgui_vendor
{
    class DisabledGuard
    {
    public:
        DisabledGuard(bool condition = true);
        ~DisabledGuard();

    private:
        bool m_condition;
    };
}