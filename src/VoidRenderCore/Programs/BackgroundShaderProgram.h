// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _BACKGROUND_SHADER_PROGRAM_H
#define _BACKGROUND_SHADER_PROGRAM_H

/* Internal */
#include "Definition.h"
#include "ShaderProgram.h"

VOID_NAMESPACE_OPEN

class VOID_API BackgroundShaderProgram : public ShaderProgram
{
public:
    bool Setup() override;
};

VOID_NAMESPACE_CLOSE

#endif // _BACKGROUND_SHADER_PROGRAM_H
