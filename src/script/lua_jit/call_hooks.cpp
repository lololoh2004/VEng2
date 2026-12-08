#include "veng/script/lua_jit.hpp"


void luaScriptSys::callHooks(){
    m_hookCallSV.push("think").runFunc();
}
