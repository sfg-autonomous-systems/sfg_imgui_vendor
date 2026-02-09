#include "sfg_imgui_vendor/disabled_guard.hpp"

#include <imgui/imgui.h>

namespace sfg_imgui_vendor
{
    DisabledGuard::DisabledGuard(bool condition) : m_condition(condition)
    {
        if (m_condition)
        {
            ImGui::BeginDisabled();
        }
    }

    DisabledGuard::~DisabledGuard()
    {
        if (m_condition)
        {
            ImGui::EndDisabled();
        }
    }
}