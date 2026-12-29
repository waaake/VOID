// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _GRID_RENDER_LAYER_H
#define _GRID_RENDER_LAYER_H

/* STD */
#include <vector>

/* Internal */
#include "Definition.h"
#include "PixReader.h"
#include "Types.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderCore/Programs/ImageShaderProgram.h"
#include "VoidRenderCore/Renderer/Types.h"

VOID_NAMESPACE_OPEN

struct ImageData
{
    int width;
    int height;

    constexpr ImageData() : width(1), height(1) {}
    constexpr ImageData(int width, int height) : width(width), height(height) {}
};

class VOID_API GridRenderLayer
{
public:
    GridRenderLayer();
    ~GridRenderLayer();

    void Initialize(Renderer::RenderMatrix* rm);
    void Reset();

    void SetImages(const std::vector<FloatImage>& images);

    inline void SetExposure(const float exposure) { m_Exposure = exposure; }
    inline void SetGamma(const float gamma) { m_Gamma = gamma; }
    inline void SetGain(const float gain) { m_Gain = gain; }

    inline void SetChannelMode(const int mode) { m_ChannelMode = mode; }
    inline void SetChannelMode(const Renderer::ChannelMode& mode) { m_ChannelMode = static_cast<int>(mode); }

    void SetRows(int rows);
    void SetColumns(int columns);

    inline int Rows() const { return m_Rows; }
    inline int Columns() const { return m_Columns; }

    void ReinitShaderProgram();
    void Render();

private: /* Members */
    std::vector<unsigned int> m_Textures;
    std::vector<ImageData> m_TexData;
    ImageShaderProgram m_Shader;
    Renderer::RenderMatrix* m_RenderMatrix;
    Shader::ImageUniforms<1> m_Uniforms;

    /* Render Attributes affecting how the image is displayed */
    float m_Exposure;
    float m_Gamma;
    float m_Gain;
    int m_ChannelMode;

    float m_CellWidth, m_CellHeight;
    int m_Rows, m_Columns;
    unsigned int m_VAO, m_VBO, m_EBO;

private: /* Methods */
    void SetupBuffers();
};

VOID_NAMESPACE_CLOSE

#endif // _GRID_RENDER_LAYER_H
