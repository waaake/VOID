// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _SHADER_TYPES_H
#define _SHADER_TYPES_H

/* STD */
#include <concepts>

/* Internal */
#include "Definition.h"
#include "Image.h"

VOID_NAMESPACE_OPEN

namespace Shader {

struct BufferDesc
{
    unsigned int format;
    unsigned int pixformat;
    std::size_t size;

    constexpr BufferDesc() : BufferDesc(0, 0, 0) {}
    constexpr BufferDesc(unsigned int f, unsigned int pixf, std::size_t s)
        : format(f), pixformat(pixf), size(s) {}

    template <typename _Ty> requires (std::integral<_Ty> || std::floating_point<_Ty>)
    bool IsSameAs(const std::shared_ptr<Image<_Ty>>& image) const
    {
        return image->format == format && image->pixfmt == pixformat && image->Size() == size;
    }

    template <typename _Ty> requires (std::integral<_Ty> || std::floating_point<_Ty>)
    static BufferDesc FromImage(const std::shared_ptr<Image<_Ty>>& image)
    {
        return BufferDesc(image->format, image->pixfmt, image->Size());
    }
};

} // namespace Shader

VOID_NAMESPACE_CLOSE

#endif // _SHADER_TYPES_H
