#include "veng/engine.hpp"

#include "veng/common/color_presets.hpp"
#include "veng/window/sdl.hpp"
#include "veng/render/rsdl.hpp"
#include "veng/term.hpp"
#include "veng/script/lua_jit.hpp"


void vEngine::updateEvent(const SDL_Event* event) const{
    if (m_render){
        m_render->updateIGUIEvents(event);
    }
}

void vEngine::updateLogic() const{
    m_scriptSys->callHooks();
}

void vEngine::updateFrame() const{
    updateLogic();
    if (!m_window->windowShouldClose()){
        m_render->setBgColor(CLR_DARKGRAY);

        m_window->updateTime();

        m_render->beginDraw();
        m_render->endDraw();

        m_render->beginIGUI();
        m_render->showDemoIGUI();
        m_render->endIGUI();

        m_render->submitGPUBuf();

        m_window->sleepBeforeNextFrame();
    }
}
