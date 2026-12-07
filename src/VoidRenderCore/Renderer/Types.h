// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _RENDERER_TYPES_H
#define _RENDERER_TYPES_H

/* GLM */
#include <glm/mat4x4.hpp>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

namespace Renderer {

struct RenderMatrix
{
    const glm::mat4& projectionA;
    const glm::mat4& projectionB;

    float width;
    float height;
    float imageWidth;
    float imageHeight;

    constexpr RenderMatrix(const glm::mat4& proj, float w, float h)
        : RenderMatrix(proj, proj, w, h, 0, 0) {}

    constexpr RenderMatrix(const glm::mat4& proj, float w, float h, float imw, float imh)
        : RenderMatrix(proj, proj, w, h, imw, imh) {}

    constexpr RenderMatrix(const glm::mat4& a, const glm::mat4 b, float w, float h, float imw, float imh)
        : projectionA(a), projectionB(b), width(w), height(h), imageWidth(imw), imageHeight(imh) {}
};

} // namespace Renderer

VOID_NAMESPACE_CLOSE

#endif // _RENDERER_TYPES_H
