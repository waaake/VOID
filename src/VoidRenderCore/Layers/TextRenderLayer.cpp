// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Internal */
#include "TextRenderLayer.h"
#include "VoidCore/Logging.h"
#include "VoidRenderCore/Internal/FontAtlas.h"
#include "VoidRenderCore/Internal/FontEngine.h"

VOID_NAMESPACE_OPEN

TextAnnotationsRenderLayer::TextAnnotationsRenderLayer()
    : m_Annotation(nullptr)
    , m_RenderMatrix(nullptr)
    , m_VAO(0)
    , m_VBO(0)
    , m_BoxVAO(0)
    , m_BoxVBO(0)
    , m_UProjection(-1)
    , m_UColor(-1)
    , m_UText(-1)
    , m_UBoxProjection(-1)
    , m_UBoxMin(-1)
    , m_UBoxMax(-1)
    , m_UResolution(-1)
    , m_Typing(false)
    , m_Color(1.f, 1.f, 1.f)
    , m_Size(40)
    , m_Scale(0.001f)
    , m_Scalex(0.001f)
    , m_CaretScalex(0.002f)
    , m_CaretIndex(0)
    , m_Caretxpos(0.f)
    , m_CaretOffset(4)
{
    m_Ft_Face = FontEngine::Instance().GetStandardFace();
}

void TextAnnotationsRenderLayer::Begin(const glm::vec2& position)
{
    if (!m_Annotation) return;

    /**
     * Check if there is any text annotation that already exists in the same position
     * if found, we edit that annotation else we create a new at the position
     */
    for (int i = 0; i < m_Annotation->texts.size(); ++i)
    {
        Renderer::RenderText& r = m_Annotation->texts[i];
        const glm::vec2& a = r.position;
        const glm::vec2 b = { r.position.x + r.length, r.position.y + (r.size * m_Scale) };

        if ( (position.x - a.x) * (position.x - b.x) <= 0 && (position.y - a.y) * (position.y - b.y) <= 0 )
        {
            m_Annotation->draft = std::move(r);
            m_Annotation->draft.active = true;
            m_Annotation->draft.editing = true;

            m_CaretIndex = static_cast<int>(m_Annotation->draft.text.size());
            m_Typing = true;
            m_EditText = m_Annotation->draft.text;

            // This does invalidate the iterator, so the last step before returning
            m_Annotation->texts.erase(m_Annotation->texts.begin() + i);
            return;
        }
    }

    m_Typing = true;

    /// Draft text
    m_Annotation->draft.color = m_Color;
    m_Annotation->draft.size = m_Size;
    m_Annotation->draft.position = position;
    m_Annotation->draft.active = true;
}

void TextAnnotationsRenderLayer::Type(const std::string& text)
{
    if (!m_Annotation) return;

    /// The caret | is currently not at the end of the current text
    /// and maybe somewhere in between
    if (m_CaretIndex < m_Annotation->draft.text.size())
        m_Annotation->draft.text.insert(m_CaretIndex, text);
    else
        m_Annotation->draft.text.append(text);

    m_CaretIndex++;
}

void TextAnnotationsRenderLayer::Backspace()
{
    if (!m_Annotation || m_Annotation->draft.text.empty())
        return;

    /// The caret | is currently not at the end of the current text
    /// and maybe somewhere in between
    if (m_CaretIndex < m_Annotation->draft.text.size())
        m_Annotation->draft.text.erase(m_CaretIndex - 1, 1);
    else
        m_Annotation->draft.text.pop_back();

    m_CaretIndex--;
}

void TextAnnotationsRenderLayer::Delete()
{
    if (!m_Annotation || m_Annotation->draft.text.empty())
        return;

    if (m_CaretIndex < m_Annotation->draft.text.size())
        m_Annotation->draft.text.erase(m_CaretIndex, 1);
}

void TextAnnotationsRenderLayer::Commit()
{
    if (!m_Annotation || m_Annotation->draft.Empty())
        return;

    m_Annotation->draft.active = false;
    m_Annotation->texts.push_back(std::move(m_Annotation->draft));

    m_Annotation->draft.Clear();
    /// Done typing on the current
    m_Typing = false;
    m_CaretIndex = 0;
}

void TextAnnotationsRenderLayer::Discard()
{
    if (!m_Annotation) return;

    if (m_Annotation->draft.editing)
    {
        m_Annotation->draft.editing = false;
        m_Annotation->draft.text = m_EditText;
        return Commit();
    }

    m_Annotation->draft.active = false;
    m_Annotation->draft.Clear();

    m_Typing = false;
}

void TextAnnotationsRenderLayer::MoveCaretHome()
{
    m_CaretIndex = 0;
}

void TextAnnotationsRenderLayer::MoveCaretLeft()
{
    m_CaretIndex = std::max(m_CaretIndex - 1, 0);
}

void TextAnnotationsRenderLayer::MoveCaretRight()
{
    m_CaretIndex = std::min(m_CaretIndex + 1, static_cast<int>(m_Annotation->draft.text.size()));
}

void TextAnnotationsRenderLayer::MoveCaretEnd()
{
    m_CaretIndex = static_cast<int>(m_Annotation->draft.text.size());
}

void TextAnnotationsRenderLayer::SetAspect(float aspect)
{
    m_Scalex = m_Scale / aspect;
    m_CaretScalex = 0.0012 / aspect;
}

void TextAnnotationsRenderLayer::Initialize(Renderer::RenderMatrix* rm)
{
    m_RenderMatrix = rm;
    m_Shader.Initialize();
    m_BoxShader.Initialize();

    SetupBuffers();
    FontEngine::Instance().ClearTextures();

    m_UProjection       = m_Shader.UniformLocation(Shader::u_mvp);
    m_UColor            = m_Shader.UniformLocation(Shader::u_color);
    m_UText             = m_Shader.UniformLocation(Shader::u_text);

    m_UBoxProjection    = m_BoxShader.UniformLocation(Shader::u_mvp);
    m_UBoxMin           = m_BoxShader.UniformLocation(Shader::u_min);
    m_UBoxMax           = m_BoxShader.UniformLocation(Shader::u_max);
    m_UResolution       = m_BoxShader.UniformLocation(Shader::u_resolution);
}

void TextAnnotationsRenderLayer::Render()
{
    /// For now we set this everything before we render, later we may look at event based handling of it...
    SetAspect(m_RenderMatrix->ImageAspect());

    if (PreDraw())
        Draw();

    PostDraw();
}

void TextAnnotationsRenderLayer::SetupBuffers()
{
    glGenVertexArrays(1, &m_VAO);
    glGenBuffers(1, &m_VBO);

    glBindVertexArray(m_VAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

    /* Buffer Data -- To be actually filled in when we're rendering dynamically */
    /**
     * 6 Vertices per quad
     * 4 floats per vertex (position and texture coordinates)
     */
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, nullptr, GL_DYNAMIC_DRAW);

    // (location 0) position
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // (Location 1) texCoord
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    /// Textbox
    glGenVertexArrays(1, &m_BoxVAO);
    glGenBuffers(1, &m_BoxVBO);

    glBindVertexArray(m_BoxVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_BoxVBO);

    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 8, nullptr, GL_DYNAMIC_DRAW);

    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

bool TextAnnotationsRenderLayer::PreDraw()
{
    m_Shader.Bind();

    glBindVertexArray(m_VAO);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    return (bool)m_RenderMatrix;
}

void TextAnnotationsRenderLayer::Draw()
{
    m_Shader.SetUniform(m_UProjection, 1, false, m_RenderMatrix->projections[0]);
    for (const Renderer::RenderText& text: m_Annotation->texts)
        DrawText(text);

    if (m_Annotation->draft.Active())
        DrawCurrent(m_Annotation->draft);
}

void TextAnnotationsRenderLayer::DrawText(const Renderer::RenderText& text)
{
    float x = text.position.x;
    float y = text.position.y;

    std::vector<float> vertices;
    vertices.reserve(6 * 4 * text.text.size());

    FontAtlas& atlas = FontStore::Instance().Atlas(static_cast<int>(text.size));

    for (char c : text.text)
    {
        const FChar& fc = atlas.GetChar(c);

        float xpos = x + fc.bearing.x * m_Scalex;
        float ypos = y - (fc.size.y - fc.bearing.y) * m_Scale;
        float w = fc.size.x * m_Scalex;
        float h = fc.size.y * m_Scale;

        float quad[6][4] = {
            { xpos,     ypos + h,   fc.uMin, fc.vMin },
            { xpos,     ypos,       fc.uMin, fc.vMax },
            { xpos + w, ypos,       fc.uMax, fc.vMax },

            { xpos,     ypos + h,   fc.uMin, fc.vMin },
            { xpos + w, ypos,       fc.uMax, fc.vMax },
            { xpos + w, ypos + h,   fc.uMax, fc.vMin }
        };

        vertices.insert(vertices.end(), &quad[0][0], &quad[0][0] + 6 * 4);
        x += fc.advance * m_Scalex;
    }

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, atlas.TextureId());

    m_Shader.SetUniform(m_UColor, 1, text.color);
    m_Shader.SetUniform(m_UText, 0);

    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_DYNAMIC_DRAW);

    glDrawArrays(GL_TRIANGLES, 0, 6 * text.text.size());
}

void TextAnnotationsRenderLayer::DrawCurrent(Renderer::RenderText& text)
{
    float x = text.position.x;
    float y = text.position.y;

    m_Caretxpos = x - (m_CaretOffset * m_Scalex);

    m_Shader.SetUniform(m_UColor, 1, text.color);
    m_Shader.SetUniform(m_UText, 0);

    FT_Set_Pixel_Sizes(m_Ft_Face, 0, static_cast<int>(text.size));

    int count = 0;

    for (char c : text.text)
    {
        DrawChar(c, x, y);

        if (count < m_CaretIndex)
        {
            m_Caretxpos = x - (m_CaretOffset * m_Scalex);
            count++;
        }
    }

    text.length = std::abs(x - text.position.x);

    DrawCaret(m_Caretxpos, y);
    DrawTextbox();
}

void TextAnnotationsRenderLayer::PostDraw()
{
    glBindVertexArray(0);
    m_Shader.Release();
}

void TextAnnotationsRenderLayer::DrawChar(char& c, float& x, float y)
{
    const Character& ch = FontEngine::Instance().GetChar(m_Ft_Face, static_cast<FT_ULong>(c));

    float xpos = x + ch.bearing.x * m_Scalex;
    float ypos = y - (ch.size.y - ch.bearing.y) * m_Scale;

    float w = ch.size.x * m_Scalex;
    float h = ch.size.y * m_Scale;

    float vertices[6][4] = {
        { xpos,     ypos + h,   0.f, 0.f },
        { xpos,     ypos,       0.f, 1.f },
        { xpos + w, ypos,       1.f, 1.f },

        { xpos,     ypos + h,   0.f, 0.f },
        { xpos + w, ypos,       1.f, 1.f },
        { xpos + w, ypos + h,   1.f, 0.f }
    };

    glActiveTexture(GL_TEXTURE0);
    // Bind the Texture of the glyph to be rendered
    glBindTexture(GL_TEXTURE_2D, ch.textureId);

    // Bind the Vertex Buffer & Setup data
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), &vertices[0][0]);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    /**
     * Update the xpos for the next character to be drawn
     * Freetype stores the advance in 26.6 fixed point format (Due to it's efficiency)
     * which is 64 times the amount of pixels to advance
     */
    x += (ch.advance >> 6) * m_Scalex;
}

void TextAnnotationsRenderLayer::DrawCaret(float x, float y)
{
    /// Caret
    const Character& ch = FontEngine::Instance().GetChar(m_Ft_Face, static_cast<FT_ULong>('|'));

    float xpos = x + ch.bearing.x * m_Scalex;
    float ypos = y - (ch.size.y - ch.bearing.y) * m_Scale;

    float w = ch.size.x * m_Scalex;
    float h = ch.size.y * m_Scale;

    float vertices[6][4] = {
        { xpos,     ypos + h,   0.f, 0.f },
        { xpos,     ypos,       0.f, 1.f },
        { xpos + w, ypos,       1.f, 1.f },

        { xpos,     ypos + h,   0.f, 0.f },
        { xpos + w, ypos,       1.f, 1.f },
        { xpos + w, ypos + h,   1.f, 0.f }
    };

    glActiveTexture(GL_TEXTURE0);
    // Bind the Texture of the glyph to be rendered
    glBindTexture(GL_TEXTURE_2D, ch.textureId);

    // Bind the Vertex Buffer & Setup data
    glBindBuffer(GL_ARRAY_BUFFER, m_VBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), &vertices[0][0]);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void TextAnnotationsRenderLayer::DrawTextbox()
{
    m_BoxShader.Bind();

    const Renderer::RenderText& r = m_Annotation->draft;

    const float halfsize = r.size * 0.5 * m_Scale;
    const glm::vec2 a = { r.position.x - halfsize, r.position.y - halfsize };
    const glm::vec2 b = { r.position.x + r.length + halfsize , r.position.y + (r.size * m_Scale) };

    /**
     * a ________
     *  |        |
     *  |________|
     *            b
     */
    float vertices[8] = {
        a.x, a.y,
        b.x, a.y,
        b.x, b.y,
        a.x, b.y
    };

    m_BoxShader.SetUniform(m_UBoxProjection, 1, false, m_RenderMatrix->projections[0]);
    m_BoxShader.SetUniform(m_UBoxMin, a.x, a.y);
    m_BoxShader.SetUniform(m_UBoxMax, b.x, b.y);
    m_BoxShader.SetUniform(m_UResolution, 1, m_RenderMatrix->viewRes);

    glBindVertexArray(m_BoxVAO);

    glBindBuffer(GL_ARRAY_BUFFER, m_BoxVBO);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);

    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
    glBindVertexArray(0);

    m_BoxShader.Release();
}

VOID_NAMESPACE_CLOSE
