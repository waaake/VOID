// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_BASIC_SHADER_PROGRAM_H
#define _VOID_BASIC_SHADER_PROGRAM_H

/* GLEW */
#include <GL/glew.h>

/* STD */
#include <string_view>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

class ShaderProgram
{
public:
    virtual ~ShaderProgram();

    bool Initialize();
    bool Reinitialize();

    unsigned int Id() const { return m_Program; }
    bool Bind() { glUseProgram(m_Program); return true; }
    void Release() { glUseProgram(0); }

protected:
    virtual bool Setup() = 0;
    bool Compile(const std::string_view vertex, const std::string_view fragment);

protected:
    unsigned int m_Program;
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_BASIC_SHADER_PROGRAM_H
