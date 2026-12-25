// Copyright (c) 2025 waaake
// Licensed under the MIT License

#include "ViewerGuideRenderLayer.h"
#include "VoidRenderCore/Internal/Error.h"

VOID_NAMESPACE_OPEN

ViewerGuideRenderLayer::ViewerGuideRenderLayer()
    : m_Guides(nullptr)
    , m_Color(1.f, 1.f, 1.f, 1.f)
    , m_Resolution(1920.0, 1080.0)
    , m_Aspect(2.39f / 1.f)
    , m_VAO(0)
    , m_VBO(0)
{
}

void ViewerGuideRenderLayer::Initialize()
{
    m_Shader.Initialize();
    SetupBuffers();

    m_Uniforms.resolution       = m_Shader.UniformLocation(Shader::u_resolution);
    m_Uniforms.aspect           = m_Shader.UniformLocation(Shader::u_aspect_ratio);
    m_Uniforms.color1           = m_Shader.UniformLocation(Shader::u_color1);
    m_Uniforms.color2           = m_Shader.UniformLocation(Shader::u_color2);
    m_Uniforms.color3           = m_Shader.UniformLocation(Shader::u_color3);
    m_Uniforms.opacity          = m_Shader.UniformLocation(Shader::u_opacity_);
    m_Uniforms.actionSafe       = m_Shader.UniformLocation(Shader::u_action_safe);
    m_Uniforms.titleSafe        = m_Shader.UniformLocation(Shader::u_title_safe);
    m_Uniforms.showActionSafe   = m_Shader.UniformLocation(Shader::u_show_action_safe);
    m_Uniforms.showTitleSafe    = m_Shader.UniformLocation(Shader::u_show_title_safe);
}

void ViewerGuideRenderLayer::Render(const Renderer::RenderMatrix& rm)
{
    m_Resolution.x = rm.width;
    m_Resolution.y = rm.height;

    if (PreDraw())
        Draw();
    PostDraw();
}

void ViewerGuideRenderLayer::SetupBuffers()
{
    /// 0 1 2    2 3 0
    float vertices[] = {
        -1.0f, -1.0f,
         1.0f, -1.0f,
         1.0f,  1.0f,

        -1.0f, -1.0f,
         1.0f,  1.0f,
        -1.0f,  1.0f
    };

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

bool ViewerGuideRenderLayer::PreDraw()
{
    m_Shader.Bind();

    glBindVertexArray(m_VAO);
    glEnableVertexAttribArray(0);

    return (bool)m_Guides;
}

void ViewerGuideRenderLayer::Draw()
{
    const int size = static_cast<int>(m_Guides->guides.size());

    const glm::vec4 color1 = glm::vec4(m_Guides->color1, m_Guides->colorOpacity);
    const glm::vec4 color2 = glm::vec4(m_Guides->color2, m_Guides->colorOpacity);
    const glm::vec4 color3 = glm::vec4(m_Guides->color3, m_Guides->colorOpacity);

    for (int i = 0; i < size; ++i)
    {
        FrameGuide& f = m_Guides->guides[i];

        m_Shader.SetUniform(m_Uniforms.resolution, 1, m_Resolution);
        m_Shader.SetUniform(m_Uniforms.aspect, f.aspect.Ratio());

        m_Shader.SetUniform(m_Uniforms.color1, 1, color1);
        m_Shader.SetUniform(m_Uniforms.color2, 1, color2);
        m_Shader.SetUniform(m_Uniforms.color3, 1, color3);
        m_Shader.SetUniform(m_Uniforms.opacity, m_Guides->opacity);

        m_Shader.SetUniform(m_Uniforms.actionSafe, f.actionsafe);
        m_Shader.SetUniform(m_Uniforms.titleSafe, f.titlesafe);

        /// We want to show the action and title safe only when they are enabled and we're only
        /// rendering one grid, having multiple grids with action and title safes enabled causes too much confusion
        m_Shader.SetUniform(m_Uniforms.showTitleSafe, m_Guides->showActionSafe && size == 1);
        m_Shader.SetUniform(m_Uniforms.showActionSafe, m_Guides->showTitleSafe && size == 1);
    
        glDrawArrays(GL_TRIANGLES, 0, 6);
    }
}

void ViewerGuideRenderLayer::PostDraw()
{
    glBindVertexArray(0);
    m_Shader.Release();
}

VOID_NAMESPACE_CLOSE
