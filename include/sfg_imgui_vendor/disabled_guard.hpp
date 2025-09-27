#pragma once

namespace sfg_imgui_vendor
{
    class DisabledGuard
    {
    public:
        DisabledGuard(bool condition = true);
        ~DisabledGuard();
        DisabledGuard(const DisabledGuard &) = delete;
        DisabledGuard &operator=(const DisabledGuard &) = delete;
        DisabledGuard(DisabledGuard &&) = delete;
        DisabledGuard &operator=(DisabledGuard &&) = delete;

    private:
        bool m_condition;
    };
}