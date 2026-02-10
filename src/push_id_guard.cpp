#include "sfg_imgui_vendor/push_id_guard.hpp"

#include <imgui/imgui.h>

namespace sfg_imgui_vendor
{
    PushIdGuard::~PushIdGuard()
    {
        ImGui::PopID();
    }
}