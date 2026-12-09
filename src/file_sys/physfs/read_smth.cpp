#include "veng/file_sys.hpp"

#include <physfs.h>

#include <string>
#include <string_view>

std::string virtualFileSys::readStr(std::string_view vPath){
    PHYSFS_File* file = PHYSFS_openRead(vPath.data());
    if (file == nullptr){
        return "";
    }

    PHYSFS_sint64 length = PHYSFS_fileLength(file);
    if (length < 0){
        PHYSFS_close(file);
        return "";
    }

    std::string result;
    result.resize(static_cast<size_t>(length));

    if (length > 0){
        PHYSFS_sint64 bytes = PHYSFS_readBytes(
            file, result.data(), static_cast<PHYSFS_uint64>(length)
        );
        if (bytes < length){
            PHYSFS_close(file);
            return "";
        }
    }

    PHYSFS_close(file);
    return result;
}