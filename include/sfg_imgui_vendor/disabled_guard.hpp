#pragma once

namespace sfg_imgui_vendor
{
    class DisabledGuard
    {
    public:
        DisabledGuard(bool condition = true);
        DisabledGuard(const DisabledGuard &) = delete;
        DisabledGuard &operator=(const DisabledGuard &) = delete;
        DisabledGuard(DisabledGuard &&) = delete;
        DisabledGuard &operator=(DisabledGuard &&) = delete;
        ~DisabledGuard();

    private:
        bool m_condition;
    };
}