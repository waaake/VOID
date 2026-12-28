// Copyright (c) 2025 waaake
// Licensed under the MIT License

#include "BackgroundRenderLayer.h"

VOID_NAMESPACE_OPEN

BackgroundRenderLayer::BackgroundRenderLayer()
    : m_Color1(1.f, 0.f, 0.f)
    , m_Color2(1.f, 1.f, 1.f)
    , m_Type(0)
    , m_Size(50.f)
    , m_VAO(0)
    , m_VBO(0)
    , m_UBGType(-1)
    , m_UBGColor1(-1)
    , m_UBGColor2(-1)
    , m_UCheckerSize(-1)
{
}

void BackgroundRenderLayer::Initialize(Renderer::RenderMatrix*)
{
    m_Shader.Initialize();
    SetupBuffers();

    m_UBGType       = m_Shader.UniformLocation("u_bg_type");
    m_UBGColor1     = m_Shader.UniformLocation("u_bg_color1");
    m_UBGColor2     = m_Shader.UniformLocation("u_bg_color2");
    m_UCheckerSize  = m_Shader.UniformLocation("u_checker_size");
}

void BackgroundRenderLayer::Reset(const Renderer::RenderBackground& bg)
{
    m_Color1    = bg.color1;
    m_Color2    = bg.color2;
    m_Type      = static_cast<int>(bg.type);
    m_Size      = bg.size;
}

void BackgroundRenderLayer::Render()
{
    if (PreDraw())
        Draw();
    PostDraw();
}

void BackgroundRenderLayer::SetupBuffers()
{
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

bool BackgroundRenderLayer::PreDraw()
{
    m_Shader.Bind();

    glBindVertexArray(m_VAO);
    glEnableVertexAttribArray(0);

    return true;
}

void BackgroundRenderLayer::Draw()
{
    m_Shader.SetUniform(m_UBGType, m_Type);
    m_Shader.SetUniform(m_UBGColor1, 1, m_Color1);
    m_Shader.SetUniform(m_UBGColor2, 1, m_Color2);
    m_Shader.SetUniform(m_UCheckerSize, m_Size);

    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void BackgroundRenderLayer::PostDraw()
{
    glBindVertexArray(0);
    m_Shader.Release();
}

VOID_NAMESPACE_CLOSE
