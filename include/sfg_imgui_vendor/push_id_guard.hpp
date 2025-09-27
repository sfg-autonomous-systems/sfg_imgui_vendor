#pragma once

namespace sfg_imgui_vendor
{
    class PushIdGuard
    {
    public:
        template <typename... Args>
        PushIdGuard(Args &&...args);

        ~PushIdGuard();
        PushIdGuard(const PushIdGuard &) = delete;
        PushIdGuard &operator=(const PushIdGuard &) = delete;
        PushIdGuard(PushIdGuard &&) = delete;
        PushIdGuard &operator=(PushIdGuard &&) = delete;
    };
}

#include "sfg_imgui_vendor/push_id_guard.tpp"