#include "sfg_imgui_vendor/gui_element.hpp"

#include <imgui/imgui.h>
#include <uuid.h>

#include "sfg_imgui_vendor/push_id_guard.hpp"

namespace sfg_imgui_vendor
{
    GuiElement::GuiElement() : m_uuid(uuids::to_string(uuids::uuid_system_generator{}()))
    {
    }

    void GuiElement::render()
    {
        PushIdGuard guard(m_uuid.c_str());
        render_internal();
    }
}