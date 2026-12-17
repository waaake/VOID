// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _RENDERER_TYPES_H
#define _RENDERER_TYPES_H

/* GLM */
#include <glm/mat4x4.hpp>
#include <glm/vec3.hpp>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

namespace Renderer {

struct RenderMatrix
{
    glm::mat4 projectionA;
    glm::mat4 projectionB;

    float width;
    float height;
    float imageWidth;
    float imageHeight;
    float pixelAspect;

    constexpr RenderMatrix()
        : width(0.f), height(0.f), imageWidth(0.f), imageHeight(0.f), pixelAspect(1.f) {}

    constexpr RenderMatrix(const glm::mat4& proj, float w, float h)
        : RenderMatrix(proj, proj, w, h, 0.f, 0.f, 1.f) {}

    constexpr RenderMatrix(const glm::mat4& proj, float w, float h, float imw, float imh)
        : RenderMatrix(proj, proj, w, h, imw, imh, 1.f) {}

    constexpr RenderMatrix(const glm::mat4& a, const glm::mat4 b, float w, float h, float imw, float imh, float pa)
        : projectionA(a), projectionB(b), width(w), height(h), imageWidth(imw), imageHeight(imh), pixelAspect(pa) {}

    inline float ViewAspect() const { return (width / (height ? height : 1.f)); }
    inline float ImageAspect() const { return (imageWidth / (imageHeight ? imageHeight : 1.f)) * pixelAspect; }
};

struct RenderBackground
{
    enum class Type { SOLID, CHECKER };

    const glm::vec3 color1;
    const glm::vec3 color2;

    const Type type;
    float size = 50.f;

    constexpr RenderBackground()
        : color1(0.f, 0.f, 0.f), color2(1.f, 1.f, 1.f), type(Type::SOLID) {}
    
    constexpr RenderBackground(const glm::vec3& c1, const glm::vec3& c2, Type&& type, float size)
        : color1(c1), color2(c2), type(std::move(type)), size(size) {}
};

inline constexpr RenderBackground DefaultBG;
inline constexpr RenderBackground DefaultCheckerBG({0.14f, 0.13f, 0.14f}, {0.2f, 0.19f, 0.2f}, RenderBackground::Type::CHECKER, 30.f);

} // namespace Renderer

VOID_NAMESPACE_CLOSE

#endif // _RENDERER_TYPES_H
