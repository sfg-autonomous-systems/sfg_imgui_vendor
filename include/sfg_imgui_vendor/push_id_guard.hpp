#pragma once

namespace sfg_imgui_vendor
{
    class PushIdGuard
    {
    public:
        template <typename... Args>
        PushIdGuard(Args &&...args);
        ~PushIdGuard();
    };
}

#include "sfg_imgui_vendor/push_id_guard.tpp"