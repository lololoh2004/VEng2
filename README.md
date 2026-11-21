<img src="resources/.build_res/veng_banner.png" alt="OldEngineIcon" width="400">

###### ( Actually, it's my third try, but the first version had a different name )

[![C++](https://img.shields.io/badge/C++-%2300599C.svg?logo=c%2B%2B&logoColor=white)](#)
![C++23](https://img.shields.io/badge/IDE-CLion-black?logo=clion)
[![Git](https://img.shields.io/badge/Git-F05032?logo=git&logoColor=fff)](#)
[![GitHub](https://img.shields.io/badge/GitHub-%23121011.svg?logo=github&logoColor=white)](#)
[![MIT License](https://img.shields.io/badge/MIT%20License-FFFFFF)](#)


### What is the project idea ??
I want to create a launcher for Minecraft


### Description of engine modules

<table>
  <thead>
    <tr>
      <th>Module</th>
      <th>Libs. used</th>
      <th>Description</th>
    </tr>
  </thead>
  <tbody>
    <tr>
      <td rowspan="2">File system</td>
      <td><b><a href="https://icculus.org">PhysFS</a></b></td>
      <td>Used to gain access to resources and to easily modify them</td>
    </tr>
    <tr>
      <td><b><a href="https://www.libsdl.org/">SDL3 ( Filesystem )</a></b></td>
      <td>Used in cases where access to the native file system is required</td>
    </tr>
    <tr>
      <td>Script system</td>
      <td><b><a href="https://luajit.org/">LuaJIT</a></b></td>
      <td>Used for executing project code ( <code>bprint</code> )</td>
    </tr>
    <tr>
      <td>Input system</td>
      <td><b><a href="https://www.libsdl.org/">SDL3 ( Input )</a></b></td>
      <td></td>
    </tr>
    <tr>
      <td>Window system</td>
      <td><b><a href="https://www.libsdl.org/">SDL3 ( Window )</a></b></td>
      <td></td>
    </tr>
    <tr>
      <td rowspan="4">Render system</td>
      <td><b><a href="https://www.libsdl.org/">SDL3 ( Render )</a></b></td>
      <td>Used as the primary backend for rendering</td>
    </tr>
    <tr>
      <td><b><a href="https://github.com/libsdl-org/SDL_shadercross/">SDL3 Shadercross</a></b></td>
      <td>Used when working with shaders</td>
    </tr>
    <tr>
      <td><b><a href="https://github.com/ocornut/imgui/">ImGUI</a></b></td>
      <td>Used as a lib for creating the main UI / debug UI</td>
    </tr>
    <tr>
      <td><b><a href="https://github.com/cimgui/cimgui/">cImGUI</a></b></td>
      <td>Used as a compatibility layer for LuaJIT</td>
    </tr>
  </tbody>
</table>

###### * The list may change when creating a new module or adding logic to an existing empty module


### Description of the use of programming languages


| Language                  | Description                                                                                                                                          |
|:--------------------------|:-----------------------------------------------------------------------------------------------------------------------------------------------------|
| **CXX ( C++ )**           | The engine's primary language, in which almost the entire backend is written                                                                         |
| **CMake**                 | CMakeLists.txt file and common code in ./cmake                                                                                                       |
| **Lua**                   | Important scripts for the engine to function                                                                                                         |
| **Batch / Shell scripts** | Small utility scripts. Example: a script for creating a user build (a release version stripped of debug files and etc.) ( in resources/.build_res/ ) |


### "How can I build it ??"


#### Option 1: Using a JetBrains Clion IDE
1. Clone the repository:
   ```bash
   git clone https://github.com/lololoh2004/VEng2
   ```
2. Open the "VEng2" folder in your IDE ( CMake is the default for CLion )
3. Wait for CMake to configure the project and download dependencies, then press **Build** button


#### Option 2: Using terminal
> <b> Note : I don’t use CMake or Git manually, so I honestly have no fucking clue if the information I have entered here is correct </b>

```bash
git clone https://github.com/lololoh2004/VEng2
cd VEng2
cmake -B build
cmake --build build --config Release
```




<details>
  <summary>Honorable mention</summary>
  <p align="center">
    <img src="https://media.tenor.com/HZxmXhOu9xkAAAAj/fish-spinning-spinning-fish.gif" alt="Spinning Salmon" width="300">
  </p>
</details>