// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "StrokeRenderLayer.h"
#include "VoidCore/Logging.h"

VOID_NAMESPACE_OPEN

StrokeRenderLayer::StrokeRenderLayer()
    : m_Annotation(nullptr)
    , m_VAO(0)
    , m_VBO(0)
    , m_Color(1.f, 1.f, 1.f)
    , m_Size(0.004f)
    , m_Opacity(1.f)
    , m_Drawing(false)
{
}

void StrokeRenderLayer::DrawPoint(const glm::vec2& point)
{
    if (!m_Annotation) return;

    if (!m_Drawing)
    {
        m_LastPoint = point;
        m_Drawing = true;

        m_Annotation->current.color     = m_Color;
        m_Annotation->current.thickness = m_Size;
        m_Annotation->current.opacity   = m_Opacity;

        return;
    }

    glm::vec2 direction = glm::normalize(point - m_LastPoint);
    glm::vec2 normal = glm::vec2(-direction.y, direction.x);

    float halfThickness = m_Size * 0.5f;

    /* The Annotated Vertex */
    Renderer::AnnotatedVertex v1 = { m_LastPoint + normal * halfThickness, normal};
    Renderer::AnnotatedVertex v2 = { m_LastPoint - normal * halfThickness, -normal};
    Renderer::AnnotatedVertex v3 = { point + normal * halfThickness, normal};
    Renderer::AnnotatedVertex v4 = { point - normal * halfThickness, -normal};

    m_Annotation->current.vertices.push_back(v1);
    m_Annotation->current.vertices.push_back(v2);
    m_Annotation->current.vertices.push_back(v3);
    m_Annotation->current.vertices.push_back(v4);

    m_LastPoint = point;
    return;
}

void StrokeRenderLayer::EraseStroke(const glm::vec2& point)
{
    if (!m_Annotation) return;

    auto colliding = [&](const Renderer::Stroke& stroke) -> bool 
    {
        for (const Renderer::AnnotatedVertex& vertex: stroke.vertices)
        {
            if (glm::distance(vertex.position, point) < 0.05)   // If the point is closer than the threshold
                return true;
        }

        /* Not Colliding */
        return false;
    };

    /* Erase if the point collides on the stroke */
    m_Annotation->strokes.erase(std::remove_if(m_Annotation->strokes.begin(), m_Annotation->strokes.end(), colliding), m_Annotation->strokes.end());
}

void StrokeRenderLayer::CommitStroke()
{
    if (!m_Annotation || m_Annotation->current.Empty()) return;

    m_Annotation->strokes.push_back(std::move(m_Annotation->current));
    m_Annotation->current.Clear();
    m_Drawing = false;
}

void StrokeRenderLayer::Initialize()
{
    m_Shader.Initialize();
    SetupBuffers();

    m_Uniforms.projection   = m_Shader.UniformLocation(Shader::u_mvp);
    m_Uniforms.color        = m_Shader.UniformLocation(Shader::u_color);
    m_Uniforms.thickness    = m_Shader.UniformLocation(Shader::u_thickness);
    m_Uniforms.opacity      = m_Shader.UniformLocation(Shader::u_opacity);
}

void StrokeRenderLayer::Render(const Renderer::RenderMatrix& rm)
{
    m_Projection = rm.projectionA;
    if (PreDraw())
        Draw();

    PostDraw();
}

void StrokeRenderLayer::SetupBuffers()
{
    /* Gen Array */
    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    /* Bind */
    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    /* Positions */
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Renderer::AnnotatedVertex), nullptr);
    glEnableVertexAttribArray(0);

    /* Normals */
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Renderer::AnnotatedVertex), nullptr);
    glEnableVertexAttribArray(1);

    /* Unbind */
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

bool StrokeRenderLayer::PreDraw()
{
    m_Shader.Bind();

    glBindVertexArray(m_VAO);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    // Smoother strokes
    glEnable(GL_MULTISAMPLE);

    return true;
}

void StrokeRenderLayer::Draw()
{
    m_Shader.SetUniform(m_Uniforms.projection, 1, GL_FALSE, m_Projection);
    for (const Renderer::Stroke& stroke: m_Annotation->strokes)
        DrawStroke(stroke);

    if (!m_Annotation->current.Empty())
        DrawStroke(m_Annotation->current);

    // Ghosted ---
    /// TODO: Does this need to be another layer???
    if (m_Ghosted.Valid())
    {
        VOID_LOG_INFO("Trying to render...{} -- {}", m_Ghosted.previous.size(), m_Ghosted.next.size());
        /// This is the least amount of opacity that'll be used
        /// if we're showing 10 annotations from the previous frames
        /// the least will be 10.f, and the first of the 10 frames will have that as the opacity
        /// and this will increment as we progress further
        float delta = 100.f / m_Ghosted.previous.size();
        for (int i = 0; i < static_cast<int>(m_Ghosted.previous.size()); ++i)
        {
            const float opacity = delta * i;
            // const Renderer::SharedAnnotation& annotation = m_Ghosted.previous[i]
            for (const Renderer::Stroke& stroke : m_Ghosted.previous[i]->strokes)
                DrawStroke(stroke, opacity, {1.f, 0.f, 0.f});
        }

        delta = 100.f / m_Ghosted.next.size();
        for (int i = 0; i < static_cast<int>(m_Ghosted.next.size()); ++i)
        {
            const float opacity = 100 - (delta * i);
            for (const Renderer::Stroke& stroke : m_Ghosted.next[i]->strokes)
                DrawStroke(stroke, opacity, {0.f, 1.f, 1.f});
        }
    }
}

void StrokeRenderLayer::DrawStroke(const Renderer::Stroke& stroke)
{
    m_Shader.SetUniform(m_Uniforms.color, 1, stroke.color);
    m_Shader.SetUniform(m_Uniforms.thickness, stroke.thickness);
    m_Shader.SetUniform(m_Uniforms.opacity, stroke.opacity);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Renderer::AnnotatedVertex) * stroke.Size(), stroke.Data(), GL_DYNAMIC_DRAW);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, stroke.Size());
}

void StrokeRenderLayer::DrawStroke(const Renderer::Stroke& stroke, float opacity, const glm::vec3& color)
{
    m_Shader.SetUniform(m_Uniforms.color, 1, color);
    m_Shader.SetUniform(m_Uniforms.thickness, stroke.thickness);
    m_Shader.SetUniform(m_Uniforms.opacity, opacity);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(Renderer::AnnotatedVertex) * stroke.Size(), stroke.Data(), GL_DYNAMIC_DRAW);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, stroke.Size());
}

void StrokeRenderLayer::PostDraw()
{
    glDisable(GL_MULTISAMPLE);

    glBindVertexArray(0);
    m_Shader.Release();
}

VOID_NAMESPACE_CLOSE
