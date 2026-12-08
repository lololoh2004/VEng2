#pragma once

#include <string>
#include <string_view>


struct virtualFileSys{
    bool init(const char* argv0);
    void mount(std::string_view nPath, std::string_view vPath, int appendToPath);
    void unmount(std::string_view path);
    std::string readStr(std::string_view vPath);
};

struct nativeFileSys{
    std::string getExePath();
};

class fileSys{
public:
    fileSys() = default;
    ~fileSys();

    virtualFileSys vfs;
    nativeFileSys  nfs;

    bool init(const char* argv0) { return vfs.init(argv0); }
    void mountBase(std::string_view bPrintPath);
private:
};