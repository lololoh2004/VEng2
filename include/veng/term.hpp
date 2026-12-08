#pragma once

#include <thread>
#include "common/structs.hpp"
#include "common/color_presets.hpp"


// class termSys{
//     std::vector<std::string> m_logQueue;
//     std::jthread m_logThread;
// public:
//     termSys();
//     ~termSys() = default;
//
//     // [[deprecated]]
//     void log(std::string_view content, const char* entryPoint, colRGBA color);
//
//     void clear(bool deleteWin32Folder = false);
// };

void termInit();
// [[deprecated]]
void log(std::string_view content, const char* entryPoint, colRGBA color=CLR_WHITE);
void clear(bool deleteWin32Folder = false);