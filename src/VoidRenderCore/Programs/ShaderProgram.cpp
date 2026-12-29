// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "ShaderProgram.h"
#include "VoidCore/Logging.h"

VOID_NAMESPACE_OPEN

namespace {

GLuint CompileShader(GLenum type, std::string_view source)
{
    GLuint shader = glCreateShader(type);
    const char* src = source.data();
    GLint length = static_cast<GLint>(source.size());

    glShaderSource(shader, 1, &src, &length);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char info[512];
        glGetShaderInfoLog(shader, 512, nullptr, info);

        VOID_LOG_ERROR("Unable to compile shader, Type: {}\nError Log: {}", static_cast<int>(type), info);
    }

    return shader;
}

} // namespace

ShaderProgram::~ShaderProgram()
{
    glDeleteProgram(m_Program);
}

bool ShaderProgram::Initialize()
{
    m_Program = glCreateProgram();
    return Setup();
}

bool ShaderProgram::Reinitialize()
{
    Release();
    glDeleteProgram(m_Program);
    return Initialize();
}

bool ShaderProgram::Compile(const std::string_view vertex, const std::string_view fragment)
{
    if (!m_Program) return false;
    GLuint vshader = CompileShader(GL_VERTEX_SHADER, vertex);
    GLuint fshader = CompileShader(GL_FRAGMENT_SHADER, fragment);

    if (!vshader) return false;
    if (!fshader)
    {
        glDeleteShader(vshader);
        return false;
    }

    glAttachShader(m_Program, vshader);
    glAttachShader(m_Program, fshader);

    glLinkProgram(m_Program);

    GLint success = GL_FALSE;
    glGetProgramiv(m_Program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char info[512];
        glGetProgramInfoLog(m_Program, 512, nullptr, info);

        VOID_LOG_ERROR("Unable to link program.\nError Log: {}", info);
    }

    glDeleteShader(vshader);
    glDeleteShader(fshader);

    return success == GL_TRUE;
}

VOID_NAMESPACE_CLOSE
