#include "veng/file_sys.hpp"

#include "SDL3/SDL_filesystem.h"
#include <string>


std::string nativeFileSys::getExePath(){
    const char* path = SDL_GetBasePath();
    if (path == nullptr) return "";
    return path;
}
