#include "sfg_imgui_vendor/push_id_guard.hpp"

namespace sfg_imgui_vendor
{
    template <typename... Args>
    PushIdGuard::PushIdGuard(Args &&...args)
    {
        ImGui::PushID(std::forward<Args>(args)...);
    }

    PushIdGuard::~PushIdGuard()
    {
        ImGui::PopID();
    }
}