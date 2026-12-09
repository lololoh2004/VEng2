#pragma once

#include "veng/common/structs.hpp"
#include <string_view>


struct SDL_GPUDevice;
struct SDL_Window;
struct SDL_GPUCommandBuffer;
struct SDL_GPUTexture;
struct SDL_GPUShader;
struct SDL_GPURenderPass;
union  SDL_Event;
enum shaderStageEnum {
    SHADER_VERTEX,
    SHADER_FRAGMENT,
    SHADER_COMPUTE
};

enum shaderFmt{
    SHADER_SPIRV,
    SHADER_HLSL
};
struct metaNums{
    unsigned int samplersCount;
    unsigned int storageTexturesCount;
    unsigned int storageBuffersCount;
    unsigned int uniformBuffersCount;
};
struct shaderAsset{
    SDL_GPUShader* shader = nullptr;
    metaNums meta = {};
    shaderStageEnum stage = SHADER_VERTEX;

    [[nodiscard]] bool isValid() const { return shader != nullptr; }
};


class rSDLRender{
public:
    rSDLRender(SDL_Window* window) : m_window(window) {}
    ~rSDLRender() { _destroyAllAndQuit(); }

    bool initRender();

    void beginDraw();
    void endDraw();

    void setBgColor(colRGBA color) { m_bgColor = color; }

    [[nodiscard]]
    shaderAsset loadShaderStr(std::string_view codeStr, shaderStageEnum stage, shaderFmt fmt) const;
    void destroyShader(shaderAsset shader);


    bool initIGUI();

    void updateIGUIEvents(const SDL_Event* rawEvent);

    void beginIGUI();
    void endIGUI();
    void showDemoIGUI();

    void submitGPUBuf();
private:
    void _destroyAllAndQuit();

    SDL_GPUCommandBuffer* m_cmdBuffer  = nullptr;
    SDL_GPUTexture* m_swapchainTexture = nullptr;
    SDL_GPURenderPass* m_renderPass    = nullptr;

    SDL_GPUDevice*  m_gpuDevice = nullptr;
    SDL_Window*     m_window    = nullptr;

    colRGBA m_bgColor = { 255, 255, 255, 255 };

    void draw();
};
