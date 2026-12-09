#include "veng/render/rsdl.hpp"

#include <SDL3/SDL_gpu.h>
#include <SDL3_shadercross/SDL_shadercross.h>

#include <string_view>
#include <string>
#include "veng/term.hpp"


#define VERTEX_MAIN   "mainVS"
#define FRAGMENT_MAIN "mainFS"

#define STEP1_DESC     " (step1 : text compilation)"
#define STEP1_ALT_DESC " (step1 : SPIRV insertion)"
#define STEP2_DESC     " (step2 : generation of meta info.)"
#define STEP3_DESC     " (step3 : converting a shader to the required format)"

namespace
{
class shaderLoadingCtx{
public:
    // Small class setup
    shaderLoadingCtx() = default;
    ~shaderLoadingCtx() { _clearAll(); }

    shaderLoadingCtx(const shaderLoadingCtx&)            = delete;
    shaderLoadingCtx& operator=(const shaderLoadingCtx&) = delete;

    // First step
    void compileText2SPIRV(std::string_view codeStr, SDL_ShaderCross_ShaderStage stage);
    void setSPIRV(std::string_view spvBytes, SDL_ShaderCross_ShaderStage stage);
    // Second step
    void genMeta();
    // Third step
    void convert2CurFmt(SDL_GPUDevice* device);

    // nodiscard getters
    [[nodiscard]]
    SDL_GPUShader* getRawShader() const { return m_result; }
    [[nodiscard]]
    metaNums getMetaNums() const;
private:
    void _clearAll() const;

    size_t m_bCodeSize = 0; // bCode -> byte code
    void* m_bCode = nullptr;
    SDL_ShaderCross_GraphicsShaderMetadata* m_meta = nullptr; // *
    const char* m_entryPoint = nullptr;
    bool m_ownBCode = false;
    SDL_ShaderCross_ShaderStage m_shaderStage = SDL_SHADERCROSS_SHADERSTAGE_VERTEX;

    SDL_GPUShader* m_result = nullptr;
};
}


void shaderLoadingCtx::_clearAll() const{
    if (m_meta)
        SDL_free(m_meta);
    if (m_bCode && m_ownBCode)
        SDL_free(m_bCode);
}

metaNums shaderLoadingCtx::getMetaNums() const{
    if (!m_meta) return {};
    return {
        .samplersCount        = m_meta->resource_info.num_samplers,
        .storageTexturesCount = m_meta->resource_info.num_storage_textures,
        .storageBuffersCount  = m_meta->resource_info.num_storage_buffers,
        .uniformBuffersCount  = m_meta->resource_info.num_uniform_buffers,
    };
}


void shaderLoadingCtx::compileText2SPIRV(std::string_view codeStr, SDL_ShaderCross_ShaderStage stage){
    if (codeStr.empty()){
        log("An empty shader text was passed" STEP1_DESC, "GPU", CLR_RED);
        return;
    }

    m_shaderStage = stage;
    switch (stage){
        case SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT: m_entryPoint = FRAGMENT_MAIN; break;
        case SDL_SHADERCROSS_SHADERSTAGE_VERTEX:
        default: m_entryPoint = VERTEX_MAIN;   break;
    }
    // Using a "stage" argument instead of a class field seems to be faster idk
    std::string nulltermCode(codeStr);
    const SDL_ShaderCross_HLSL_Info hlslInfo = {
        .source = nulltermCode.c_str(),
        .entrypoint = m_entryPoint,
        .shader_stage = stage,
    };

    m_bCode = SDL_ShaderCross_CompileSPIRVFromHLSL(&hlslInfo, &m_bCodeSize);
    if (m_bCode == nullptr){
        log(std::string("SDL ShaderCross error" STEP1_DESC " : ") + SDL_GetError(), "GPU", CLR_RED);
        return;
    }
    m_ownBCode = true;
}
void shaderLoadingCtx::setSPIRV(std::string_view spvBytes, SDL_ShaderCross_ShaderStage stage){
    m_shaderStage = stage;
    if (spvBytes.empty()){
        log("An empty shader byte code was passed" STEP1_ALT_DESC, "GPU", CLR_RED);
        return;
    }

    // "ctx" has a strictly shorter lifetime than "codeStr", so there are no leaks
    m_bCode = const_cast<char*>(spvBytes.data()); // NOLINT
    m_bCodeSize = spvBytes.size();
    m_ownBCode = false;

    switch (stage){
        case SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT: m_entryPoint = FRAGMENT_MAIN; break;
        case SDL_SHADERCROSS_SHADERSTAGE_VERTEX:
        default: m_entryPoint = VERTEX_MAIN;   break;
    }
}

void shaderLoadingCtx::genMeta(){
    if (!m_bCode || m_bCodeSize == 0) return;

    m_meta = SDL_ShaderCross_ReflectGraphicsSPIRV(
        static_cast<const Uint8*>(m_bCode), m_bCodeSize, 0
    );

    if (m_meta == nullptr){
        log(std::string("SPIRV shader reflection error" STEP2_DESC " : ") + SDL_GetError(), "GPU", CLR_RED);
    }
}

void shaderLoadingCtx::convert2CurFmt(SDL_GPUDevice* device){
    if (!m_bCode || !m_meta) return;
    if (!device){
        log("Unable to obtain GPU handle (SDL_GPUDevice*)" STEP3_DESC, "GPU", CLR_RED);
        return;
    }

    SDL_ShaderCross_SPIRV_Info spirvInfo = {
        .bytecode = static_cast<const Uint8*>(m_bCode),
        .bytecode_size = m_bCodeSize,
        .entrypoint = m_entryPoint,
        .shader_stage = m_shaderStage,
        .props = 0,
    };
    m_result = SDL_ShaderCross_CompileGraphicsShaderFromSPIRV(
        device,
        &spirvInfo,
        &m_meta->resource_info,
    0
    );

    if (!m_result){
        log(std::string("Invalid shader" STEP3_DESC " : ") + SDL_GetError(), "GPU", CLR_RED);
    }
}

shaderAsset rSDLRender::loadShaderStr(std::string_view codeStr, shaderStageEnum stage, shaderFmt fmt) const{
    shaderLoadingCtx ctx;
    auto sdlStage = static_cast<SDL_ShaderCross_ShaderStage>(stage);
    if (sdlStage == SDL_SHADERCROSS_SHADERSTAGE_COMPUTE) {
        log("Compute shaders are not supported in loadShader", "GPU", CLR_RED);
        return shaderAsset{};
    }

    switch(fmt){
        case SHADER_HLSL :
            ctx.compileText2SPIRV(codeStr, sdlStage);
            break;
        case SHADER_SPIRV:
            ctx.setSPIRV(codeStr, sdlStage);
            break;
        default:
            log("Unknown shader format passed to loadShader", "GPU", CLR_RED);
            return shaderAsset{};
    }

    ctx.genMeta();
    ctx.convert2CurFmt(m_gpuDevice);

    SDL_GPUShader* rawShader = ctx.getRawShader();
    return rawShader != nullptr
        ? shaderAsset{ rawShader, ctx.getMetaNums(), stage }
        : shaderAsset{};
}


// * Деятельность компании Meta Platforms Inc. по реализации продуктов социальных сетей
// Facebook и Instagram признана экстремистской и запрещена на территории Российской
// Федерации (решение суда от 21.03.2022)