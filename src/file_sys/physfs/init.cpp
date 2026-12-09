#include "veng/file_sys.hpp"

#include <physfs.h>

#include "veng/term.hpp"
#include "veng/common/color_presets.hpp"


fileSys::~fileSys(){
    PHYSFS_deinit();
}

bool virtualFileSys::init(const char *argv0){
    if (PHYSFS_init(argv0)){
        log("Virtual filesystem init. successfully", "VFS", CLR_GREEN);
        return true;
    }
    log(PHYSFS_getErrorByCode(PHYSFS_getLastErrorCode()), "VFS", CLR_RED);
    return false;
}


