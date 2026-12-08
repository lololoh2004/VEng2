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

enum shaderFmt{
    SHADER_SPIRV,
    SHADER_HLSL
};
struct metaNums{
    int num_samplers;
    int num_storage_textures;
    int num_storage_buffers;
    int num_uniform_buffers;
};
struct shaderAsset{
    SDL_GPUShader* shader;
    metaNums meta;
};


class rSDLRender{
public:
    rSDLRender(SDL_Window* window) : m_window(window) {}
    ~rSDLRender() = default;

    bool initRender();

    void beginDraw();
    void endDraw();

    void setBgColor(colRGBA color) { m_bgColor = color; }

    SDL_GPUShader* loadShader(std::string_view codeStr, shaderFmt fmt);
    void destroyShader(SDL_GPUShader* shader);


    bool initIGUI();

    void updateIGUIEvents(const SDL_Event* rawEvent);

    void beginIGUI();
    void endIGUI();
    void showDemoIGUI();

    void submitGPUBuf();
private:
    SDL_GPUCommandBuffer* m_cmdBuffer  = nullptr;
    SDL_GPUTexture* m_swapchainTexture = nullptr;
    SDL_GPURenderPass* m_renderPass    = nullptr;

    SDL_GPUDevice*  m_gpuDevice = nullptr;
    SDL_Window*     m_window    = nullptr;

    colRGBA m_bgColor = { 255, 255, 255, 255 };

    void draw();
};
