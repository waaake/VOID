// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_ANNOTATION_STROKE_RENDERER_H
#define _VOID_ANNOTATION_STROKE_RENDERER_H

/* Glew */
#include <GL/glew.h>

/* STD */
#include <vector>

/* GLM */
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

/* Internal */
#include "Definition.h"
#include "Types.h"
#include "VoidRenderCore/Renderer/Types.h"
#include "VoidRenderCore/Internal/RenderTypes.h"
#include "VoidRenderCore/Programs/StrokeShaderProgram.h"

VOID_NAMESPACE_OPEN

class StrokeRenderLayer
{
public:
    StrokeRenderLayer();

    void Initialize();

    void DrawPoint(const glm::vec2& point);
    void CommitStroke();
    void EraseStroke(const glm::vec2& point);
    void Render(const Renderer::RenderMatrix& rm);

    bool HasAnnotation() { return bool(m_Annotation); }

    inline void DeleteAnnotation() { m_Annotation.reset(); }
    inline void ClearGhosted() { m_Ghosted.Clear(); }
    inline void SetAnnotation(const Renderer::SharedAnnotation& annotation) { m_Annotation = annotation; }
    inline void Set(const Renderer::GhostedAnnotations& ghosted) { m_Ghosted = ghosted; }
    
    inline void SetColor(const glm::vec3& color) { m_Color = color; }
    inline glm::vec3 Color() const { return m_Color; }

    inline void SetBrushSize(const float size) { m_Size = size * 0.002; }
    inline float BrushSize() const { return m_Size; }

    void SetOpacity(const float opacity) { m_Opacity = opacity; }
    float Opacity() const { return m_Opacity; }

private: /* Members */
    glm::mat4 m_Projection;
    Renderer::GhostedAnnotations m_Ghosted;
    Renderer::SharedAnnotation m_Annotation;
    StrokeShaderProgram m_Shader;
    Shader::AnnotationUniforms m_Uniforms;

    unsigned int m_VAO;
    unsigned int m_VBO;

    glm::vec2 m_LastPoint;
    glm::vec3 m_Color;

    float m_Size;
    float m_Opacity;
    bool m_Drawing;

private: /* Methods */
    void SetupBuffers();
    bool PreDraw();
    void Draw();
    void PostDraw();
    void DrawStroke(const Renderer::Stroke& stroke);
    void DrawStroke(const Renderer::Stroke& stroke, float opacity, const glm::vec3& color);
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_ANNOTATION_STROKE_RENDERER_H
