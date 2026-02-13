#pragma once

#include <string>

namespace sfg_imgui_vendor
{
    class GuiElement
    {
    public:
        GuiElement();
        virtual ~GuiElement() = default;
        GuiElement(const GuiElement &) = delete;
        GuiElement &operator=(const GuiElement &) = delete;
        GuiElement(GuiElement &&) = delete;
        GuiElement &operator=(GuiElement &&) = delete;

        void render();

    protected:
        virtual void render_internal() = 0;

    private:
        std::string m_uuid;
    };
}