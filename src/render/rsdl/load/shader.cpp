#include "veng/render/rsdl.hpp"

#include <SDL3/SDL_gpu.h>
#include <SDL3_shadercross/SDL_shadercross.h>

#include <string_view>
#include "veng/term.hpp"


class shaderLoadingCtx{
public:
    void compileText2SPIRV(std::string_view codeStr);
    void genMeta();
    void convert2CurFmt(std::string_view driverName);
    bool checkResult();

    [[nodiscard]]
    SDL_GPUShader* getResult() const { return m_result; }
    [[nodiscard]]
    metaNums getMetaNums() const { return {}; }
private:
    const SDL_ShaderCross_HLSL_Info m_hlslInfo = {};
    size_t m_bCodeSize = 0; // bCode -> byte code
    void* m_bCode = nullptr;
    SDL_ShaderCross_GraphicsShaderMetadata* m_meta = {}; // *

    SDL_GPUShader* m_result = nullptr;
};


void shaderLoadingCtx::compileText2SPIRV(std::string_view codeStr){
    m_bCode = SDL_ShaderCross_CompileSPIRVFromHLSL(
        &m_hlslInfo,
        &m_bCodeSize
    );
    if (m_bCode == nullptr){
        log(SDL_GetError(), "GPU", CLR_RED);
        return;
    }
    m_result = static_cast<SDL_GPUShader*>(m_bCode);
}

void shaderLoadingCtx::genMeta(){
    m_meta = SDL_ShaderCross_ReflectGraphicsSPIRV(
        static_cast<const Uint8*>(m_bCode), m_bCodeSize, 0
    );
}

void shaderLoadingCtx::convert2CurFmt(std::string_view driverName){
    if (driverName.empty()){
        log(SDL_GetError(), "GPU", CLR_RED);
        return;
    }
    if (driverName == "vulkan"){
        return;
    } else if (driverName == "direct3d11"){
        return; // PLACEHOLDER
    } else if (driverName == "metal"){
        return; // PLACEHOLDER
    } else{
        log("Man, idk what fucking driver do you use", "GPU", CLR_RED);
    }
}

bool shaderLoadingCtx::checkResult(){
    return (m_result != nullptr);
}

SDL_GPUShader* rSDLRender::loadShader(std::string_view codeStr, shaderFmt fmt){
    shaderLoadingCtx ctx;

    switch(fmt){
        case SHADER_HLSL : ctx.compileText2SPIRV(codeStr); break;
        case SHADER_SPIRV:
        default: break;
    }

    ctx.genMeta();

    const char* curDriverName = SDL_GetGPUDeviceDriver(m_gpuDevice);
    curDriverName = curDriverName != nullptr
        ? curDriverName
        : "";
    ctx.convert2CurFmt(curDriverName);

    if (ctx.checkResult()){
        return ctx.getResult();
    }

    return nullptr;
}


// * Деятельность компании Meta Platforms Inc. по реализации продуктов социальных сетей
// Facebook и Instagram признана экстремистской и запрещена на территории Российской
// Федерации (решение суда от 21.03.2022)