// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_IMAGE_COMPARISON_SHADER_PROGRAM_H
#define _VOID_IMAGE_COMPARISON_SHADER_PROGRAM_H

/* Internal */
#include "Definition.h"
#include "ShaderProgram.h"

VOID_NAMESPACE_OPEN

class VOID_API ImageComparisonShaderProgram : public ShaderProgram
{
public:
    // ImageComparisonShaderProgram() = default;
    bool Setup() override;
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_IMAGE_COMPARISON_SHADER_PROGRAM_H
