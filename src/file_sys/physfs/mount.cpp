#include "veng/file_sys.hpp"

#include <physfs.h>
#include <string>

#include "veng/term.hpp"
#include "veng/common/color_presets.hpp"


void virtualFileSys::mount(std::string_view nPath, std::string_view vPath, int appendToPath){
    PHYSFS_mount(nPath.data(), vPath.data(), appendToPath);
}

void fileSys::mountBase(std::string_view bPrintPath){
    std::string bPrintDir = nfs.getExePath().append(bPrintPath);
    log("Mounting your bprint. Details : \n - Path : " + bPrintDir, "VFS", CLR_GRAY);
    vfs.mount(bPrintDir, "/bprint", 1);
    std::string baseDir = nfs.getExePath();
    log("Mounting your root. Details : \n - Path : " + baseDir, "VFS", CLR_GRAY);
    vfs.mount(baseDir, "/", 1);
}
