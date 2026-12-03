// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* STD */
#include <format>

/* Internal */
#include "ColorProcessor.h"
#include "VoidCore/Globals.h"
#include "VoidCore/Logging.h"

namespace OCIO = OCIO_NAMESPACE;

VOID_NAMESPACE_OPEN

static inline std::string s_Workingspace = OCIO::ROLE_SCENE_LINEAR;

ColorProcessor::ColorProcessor()
{
    SetConfig(Config::Builtin);
}

ColorProcessor& ColorProcessor::Instance()
{
    static ColorProcessor processor;
    return processor;
}

void ColorProcessor::SetConfig(const Config& type)
{
    if (type == Config::Builtin)
        m_Config = OCIO::Config::CreateFromBuiltinConfig("cg-config-v1.0.0_aces-v1.3_ocio-v2.1");
    else
        m_Config = OCIO::Config::CreateFromEnv();
    OCIO::SetCurrentConfig(m_Config);
}

void ColorProcessor::SetConfig(const std::string& path)
{
    m_Config = OCIO::Config::CreateFromFile(path.c_str());
    OCIO::SetCurrentConfig(m_Config);
}

void ColorProcessor::SetConfig(std::istream& stream)
{
    m_Config = OCIO::Config::CreateFromStream(stream);

    OCIO::SetCurrentConfig(m_Config);
}

std::vector<std::string> ColorProcessor::Displays() const
{
    std::vector<std::string> displays;
    int num = m_Config->getNumDisplays();
    displays.reserve(num);

    for (int i = 0; i < num; ++i)
        displays.emplace_back(m_Config->getDisplay(i));

    return displays;
}

std::vector<std::string> ColorProcessor::Views(const std::string& display) const
{
    std::vector<std::string> views;
    int num = m_Config->getNumViews(display.c_str());
    views.reserve(num);

    for (int i = 0; i < num; ++i)
        views.emplace_back(m_Config->getView(display.c_str(), i));

    return views;
}

std::vector<std::string> ColorProcessor::Colorspaces() const
{
    std::vector<std::string> colorspaces;
    int num = m_Config->getNumColorSpaces();
    colorspaces.reserve(num);

    for (int i = 0; i < num; ++i)
        colorspaces.emplace_back(m_Config->getColorSpaceNameByIndex(i));

    return colorspaces;
}

std::string ColorProcessor::WorkingSpace() const
{
    return s_Workingspace;
}

void ColorProcessor::Create()
{
    const char* display = m_Config->getDefaultDisplay();
    const char* view = m_Config->getDefaultView(display);

    OCIO::ConstProcessorRcPtr processor = m_Config->getProcessor(OCIO::ROLE_DEFAULT, display, view, OCIO::TRANSFORM_DIR_FORWARD);
    m_GProcessor = processor->getDefaultGPUProcessor();
}

void ColorProcessor::Create(const std::string& display)
{
    const char* view = m_Config->getDefaultView(display.c_str());

    OCIO::ConstProcessorRcPtr processor = m_Config->getProcessor(s_Workingspace.c_str(), display.c_str(), view, OCIO::TRANSFORM_DIR_FORWARD);
    m_GProcessor = processor->getDefaultGPUProcessor();
}

void ColorProcessor::Create(const std::string& source, const std::string& destination)
{
    OCIO::ConstProcessorRcPtr processor = m_Config->getProcessor(source.c_str(), destination.c_str());
    m_GProcessor = processor->getDefaultGPUProcessor();
}

void ColorProcessor::Create(const std::string& inputcolorspace, const std::string& display, const std::string& view)
{
    OCIO::ConstProcessorRcPtr processor = m_Config->getProcessor(inputcolorspace.c_str(), display.c_str(), view.c_str(), OCIO::TRANSFORM_DIR_FORWARD);
    m_GProcessor = processor->getDefaultGPUProcessor();
}

void ColorProcessor::Set(const std::string& display)
{
    Create(OCIO_NAMESPACE::ROLE_SCENE_LINEAR, display);
}

void ColorProcessor::Set(const std::string& display, const std::string& view, bool inverse)
{
    // Ensure that Colormanagement is enabled
    CoreGlobals::ToggleColorManagement(true);

    OCIO::ConstProcessorRcPtr processor = m_Config->getProcessor(
        s_Workingspace.c_str(),
        display.c_str(),
        view.c_str(),
        static_cast<OCIO::TransformDirection>(inverse)
    );
    m_GProcessor = processor->getDefaultGPUProcessor();
}

void ColorProcessor::Disable()
{
    VOID_LOG_INFO("Disabling Color Management");
    m_GProcessor.reset();
    CoreGlobals::ToggleColorManagement(false);
}

void ColorProcessor::SetWorkingSpace(const std::string& colorspace)
{
    s_Workingspace = colorspace;

    // Reset any color processors that have been set as they now need to work with the updated working space
    MediaColorProcessor::Instance().Reset();
}

void ColorProcessor::ResetDisplay()
{
    Create(OCIO_NAMESPACE::ROLE_SCENE_LINEAR, m_Config->getDefaultDisplay());
}

std::string ColorProcessor::Shader(const std::string& function) const
{
    if (CoreGlobals::ColorManagementEnabled())
    {
        OCIO::GpuShaderDescRcPtr shaderDesc = OCIO::GpuShaderDesc::CreateShaderDesc();
        shaderDesc->setLanguage(OCIO::GPU_LANGUAGE_GLSL_1_3);
        shaderDesc->setFunctionName(function.c_str());
        m_GProcessor->extractGpuShaderInfo(shaderDesc);
        return shaderDesc->getShaderText();
    }

    return DefaultShader(function);
}

void ColorProcessor::ProcessImage(float* pixels, int width, int height, int channels, const std::string& outcolorspace) const
{
    OCIO::ConstProcessorRcPtr processor = m_Config->getProcessor(s_Workingspace.c_str(), outcolorspace.c_str());
    OCIO::ConstCPUProcessorRcPtr cpuproc = processor->getDefaultCPUProcessor();

    OCIO::PackedImageDesc imgdesc(pixels, width, height, channels);
    cpuproc->apply(imgdesc);
}

// void ColorProcessor::ProcessImage(float* pixels, int width, int height, int channels, const ColorSpace& colorspace, const std::string& outcolorspace) const
// {
//     OCIO::ConstProcessorRcPtr processor = nullptr;
//     switch (colorspace)
//     {
//         case ColorSpace::Linear:
//             processor = m_Config->getProcessor(OCIO::ROLE_SCENE_LINEAR, outcolorspace.c_str());
//             break;
//         case ColorSpace::sRGB:
//             processor = m_Config->getProcessor("None", outcolorspace.c_str());
//             break;
//         default:
//             processor = m_Config->getProcessor(OCIO::ROLE_DEFAULT, outcolorspace.c_str());
//     }

//     OCIO::ConstCPUProcessorRcPtr cpuproc = processor->getDefaultCPUProcessor();

//     OCIO::PackedImageDesc imgdesc(pixels, width, height, channels);
//     cpuproc->apply(imgdesc);
// }

std::string ColorProcessor::DefaultShader(const std::string& function) const
{
    return std::format("vec4 {}(vec4 color) {{ return color; }}", function);
}

/// MediaColorProcessor

MediaColorProcessor::ProcessorEntry::ProcessorEntry(const MediaColor& color, const OCIO::ConstConfigRcPtr& config)
    : color(color)
{
    if (color.colorspace == Colorspace::Custom && !color.custom.empty())
        processor = config->getProcessor(color.custom.c_str(), s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::LinearSRGB || color.colorspace == Colorspace::LinearRec709)
        processor = config->getProcessor("Linear Rec.709 (sRGB)", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::Rec709) // Need to handle transfer function with Gamma 2.2 and Gamma 2.4
        processor = config->getProcessor("Camera Rec.709", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::Rec2020) // Linear, need to test this
        processor = config->getProcessor("Linear Rec.2020", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::ACES2065_1)
        processor = config->getProcessor("ACES2065-1", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::ACEScg)
        processor = config->getProcessor("ACEScg", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::ARRI_LogC3)
        processor = config->getProcessor("ARRI LogC3 (EI800)", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::ARRI_LogC4)
        processor = config->getProcessor("ARRI LogC4", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::Sony_SLog3)
        processor = config->getProcessor("S-Log3 S-Gamut3.Cine", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::Panasonic_VLog)
        processor = config->getProcessor("V-Log V-Gamut", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::Canon_Log3)
        processor = config->getProcessor("CanonLog3 CinemaGamut D55", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::ST2084_PQ)
        processor = config->getProcessor("ST2084-P3-D65 - Display", s_Workingspace.c_str());
    else if (color.colorspace == Colorspace::HLG)
        processor = config->getProcessor("Rec.2100-HLG - Display", s_Workingspace.c_str());
    else /// For now, going with SRGB as default
        processor = config->getProcessor("sRGB - Texture", s_Workingspace.c_str());
}

MediaColorProcessor::MediaColorProcessor()
    : m_Processor(nullptr)
{
    m_Config = OCIO::Config::CreateFromBuiltinConfig("studio-config-v1.0.0_aces-v1.3_ocio-v2.1");
}

MediaColorProcessor& MediaColorProcessor::Instance()
{
    static MediaColorProcessor instance;
    return instance;
}

std::vector<std::string> MediaColorProcessor::Colorspaces() const
{
    std::vector<std::string> colorspaces;
    int num = m_Config->getNumColorSpaces();
    colorspaces.reserve(num);

    for (int i = 0; i < num; ++i)
        colorspaces.emplace_back(m_Config->getColorSpaceNameByIndex(i));

    return colorspaces;
}

void MediaColorProcessor::Process(const MediaColor& color, const FloatImage& image)
{
    /// OCIO PackadImageDesc only works for channels >=3 and channels greater than 4 are ignored
    /// but it actually throws if channels are anything apart from these two values
    if (CoreGlobals::ColorManagementEnabled() && (image->channels == 3 || image->channels == 4))
    {
        OCIO::ConstProcessorRcPtr processor = Processor(color);
    
        OCIO::PackedImageDesc desc(image->Writable(), image->width, image->height, image->channels);
        processor->getDefaultCPUProcessor()->apply(desc);
        // processor->getOptimizedCPUProcessor(OCIO::OptimizationFlags::OPTIMIZATION_LOSSLESS)->apply(desc);
    }
}

std::string MediaColorProcessor::FromMediaColorspace(const MediaColor& color) const
{
    /// TODO: Need to check on how to get individiual mapping based on any color.ocio file set in the config...
    if (color.colorspace == Colorspace::Custom && !color.custom.empty())
        return color.custom.c_str();
    else if (color.colorspace == Colorspace::LinearSRGB || color.colorspace == Colorspace::LinearRec709)
        return "Linear Rec.709 (sRGB)";
    else if (color.colorspace == Colorspace::Rec709) // Need to handle transfer function with Gamma 2.2 and Gamma 2.4
        return "Camera Rec.709";
    else if (color.colorspace == Colorspace::Rec2020) // Linear, need to test this
        return "Linear Rec.2020";
    else if (color.colorspace == Colorspace::ACES2065_1)
        return "ACES2065-1";
    else if (color.colorspace == Colorspace::ACEScg)
        return "ACEScg";
    else if (color.colorspace == Colorspace::ARRI_LogC3)
        return "ARRI LogC3 (EI800)";
    else if (color.colorspace == Colorspace::ARRI_LogC4)
        return "ARRI LogC4";
    else if (color.colorspace == Colorspace::Sony_SLog3)
        return "S-Log3 S-Gamut3.Cine";
    else if (color.colorspace == Colorspace::Panasonic_VLog)
        return "V-Log V-Gamut";
    else if (color.colorspace == Colorspace::Canon_Log3)
        return "CanonLog3 CinemaGamut D55";
    else if (color.colorspace == Colorspace::ST2084_PQ)
        return "ST2084-P3-D65 - Display";
    else if (color.colorspace == Colorspace::HLG)
        return "Rec.2100-HLG - Display";
    else /// For now, going with SRGB as default
        return "sRGB - Texture";
}

void MediaColorProcessor::Reset()
{
    m_Processor = nullptr;
    m_Processors.clear();
}

OCIO::ConstProcessorRcPtr MediaColorProcessor::Processor(const MediaColor& color)
{
    if (m_Processor && m_Processor->color == color)
        return m_Processor->processor;

    /// Check if we have that color processor already constructred
    for (auto& processor : m_Processors)
    {
        if (processor.color == color)
        {
            m_Processor = &processor;
            return m_Processor->processor;
        }
    }

    /// We don't have it constructed before
    m_Processors.emplace_back(color, m_Config);
    m_Processor = &m_Processors.back();

    return m_Processor->processor;
}

VOID_NAMESPACE_CLOSE
