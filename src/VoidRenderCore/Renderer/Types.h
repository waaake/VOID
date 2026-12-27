// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _RENDERER_TYPES_H
#define _RENDERER_TYPES_H

/* GLM */
#include <glm/mat4x4.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

namespace Renderer {

struct RenderMatrix
{
    glm::mat4 projections[2];
    glm::mat4 inversions[2]; // glm::inverse of the projections

    glm::vec2 imageRes[2];
    glm::vec2 viewRes;

    float pixelAspect;

    // constexpr RenderMatrix()
    //     : pixelAspect(1.f) {}

    // constexpr RenderMatrix(const glm::mat4& proj, glm::vec2& res, glm::vec2& a)
    //     : RenderMatrix(proj, proj, res, a, a, 1.f) {}

    // constexpr RenderMatrix(const glm::mat4& proj, glm::vec2& res, glm::vec2& a, glm::vec2& b)
    //     : RenderMatrix(proj, proj, res, a, b, 1.f) {}

    // constexpr RenderMatrix(const glm::mat4& a, const glm::mat4 b, glm::vec2& res, glm::vec2& ima, glm::vec2& imb, float pa)
    //     : projections{a , b}, viewRes(res), imageRes{ima, imb}, pixelAspect(pa) {}

    inline float ViewAspect() const { return (viewRes.x / (viewRes.y ? viewRes.y : 1.f)); }
    inline float ImageAspect() const { return (imageRes[0].x / (imageRes[0].y ? imageRes[0].y : 1.f)) * pixelAspect; }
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
