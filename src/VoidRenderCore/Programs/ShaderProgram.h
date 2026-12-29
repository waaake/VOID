// Copyright (c) 2025 waaake
// Licensed under the MIT License

#ifndef _VOID_BASIC_SHADER_PROGRAM_H
#define _VOID_BASIC_SHADER_PROGRAM_H

/* GLEW */
#include <GL/glew.h>

/* GLM */
#include <glm/gtc/type_ptr.hpp>

/* STD */
#include <string_view>

/* Internal */
#include "Definition.h"

VOID_NAMESPACE_OPEN

class VOID_API ShaderProgram
{
public:
    virtual ~ShaderProgram();

    bool Initialize();
    bool Reinitialize();

    unsigned int Id() const { return m_Program; }
    bool Bind() { glUseProgram(m_Program); return true; }
    void Release() { glUseProgram(0); }

    int UniformLocation(const std::string_view name) { return glGetUniformLocation(m_Program, name.data()); }

    void SetUniform(int location, int value) { glUniform1i(location, value); }
    void SetUniform(int location, float value) { glUniform1f(location, value); }
    void SetUniform(int location, float v1, float v2) { glUniform2f(location, v1, v2); }
    void SetUniform(int location, int count, const glm::vec2& value)
    {
        glUniform2fv(location, count, glm::value_ptr(value));
    }

    void SetUniform(int location, int count, const glm::vec3& value)
    {
        glUniform3fv(location, count, glm::value_ptr(value));
    }

    void SetUniform(int location, int count, const glm::vec4& value)
    {
        glUniform4fv(location, count, glm::value_ptr(value));
    }

    void SetUniform(int location, int count, bool transpose, const glm::mat4& value)
    {
        glUniformMatrix4fv(location, count, transpose, glm::value_ptr(value));
    }

protected:
    virtual bool Setup() = 0;
    bool Compile(const std::string_view vertex, const std::string_view fragment);

protected:
    unsigned int m_Program;
};

VOID_NAMESPACE_CLOSE

#endif // _VOID_BASIC_SHADER_PROGRAM_H
