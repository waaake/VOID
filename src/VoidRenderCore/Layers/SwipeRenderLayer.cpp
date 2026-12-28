// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* GLEW */
#include <GL/glew.h>

/* GLM */
#include <glm/gtc/type_ptr.hpp>

/* Internal */
#include "SwipeRenderLayer.h"

VOID_NAMESPACE_OPEN

SwipeRenderLayer::SwipeRenderLayer()
    : m_Color(1.f, 1.f, 1.f)
    , m_SwipeX(1.f)
    , m_VAO(0)
    , m_VBO(0)
    , m_UProjection(-1)
    , m_UColor(-1)
{
}

void SwipeRenderLayer::Initialize(Renderer::RenderMatrix* rm)
{
    m_RenderMatrix = rm;
    m_Shader.Initialize();
    SetupBuffers();

    m_UProjection   = m_Shader.UniformLocation(Shader::u_mvp);
    m_UColor        = m_Shader.UniformLocation(Shader::u_color);
}

void SwipeRenderLayer::Render()
{
    if (PreDraw())
        Draw();

    PostDraw();
}

void SwipeRenderLayer::ReinitShaderProgram()
{
    m_Shader.Reinitialize();

    m_UProjection   = m_Shader.UniformLocation(Shader::u_mvp);
    m_UColor        = m_Shader.UniformLocation(Shader::u_color);
}

void SwipeRenderLayer::UpdateProjectionMatrix()
{
    const float normalized = ((m_SwipeX / m_RenderMatrix->viewRes.x) * 2.f) - 1.f;
    const glm::mat4 projection = glm::ortho(-1.f, 1.f, -1.f, 1.f);
    const glm::mat4 model = glm::translate(glm::mat4(1.f), glm::vec3(normalized, 0.f, 0.f));
    m_Projection = projection * model;
}

void SwipeRenderLayer::SetupBuffers()
{
    float vertices[6] = {
        0.f, -1.f, 0.f,
        0.f,  1.f, 0.f
    };

    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    /* Bind */
    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    /* Buffer data */
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);

    /* Unbind */
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

bool SwipeRenderLayer::PreDraw()
{
    m_Shader.Bind();

    glBindVertexArray(m_VAO);
    glEnableVertexAttribArray(0);
    return (bool)m_RenderMatrix;
}

void SwipeRenderLayer::Draw()
{
    UpdateProjectionMatrix();
    m_Shader.SetUniform(m_UProjection, 1, false, m_Projection);
    m_Shader.SetUniform(m_UColor, 1, m_Color);

    glDrawArrays(GL_LINES, 0, 2);
}

void SwipeRenderLayer::PostDraw()
{
    glBindVertexArray(0);
    m_Shader.Release();
}

VOID_NAMESPACE_CLOSE
