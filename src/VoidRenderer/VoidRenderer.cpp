// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Qt */
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QPixmap>

/* Internal */
#include "VoidRenderer.h"
#include "VoidCore/Logging.h"
#include "VoidObjects/Preferences/Preferences.h"

constexpr float MAX_ZOOM = 12.8f;
constexpr float MIN_ZOOM = 0.1f;

VOID_NAMESPACE_OPEN

VoidRenderer::VoidRenderer(QWidget* parent)
    : BasicRenderWidget(parent)
    , CoreRenderer()
    , m_ImageA(nullptr)
    , m_ImageB(nullptr)
    , m_CompareMode(ComparisonMode::NONE)
    , m_BlendMode(BlendMode::UNDER)
    , m_DrawType(DrawType::NONE)
    , m_SwipeX(0.5f)
    , m_SwipeOffet(0.f)
    , m_Swiping(false)
    , m_ZoomFactor(1.f)
    , m_TranslateX(0.f)
    , m_TranslateY(0.f)
    , m_Pressed(false)
    , m_Annotating(false)
    , m_Ghosting(false)
    , m_Pan(0.f, 0.f)
{
    setFocusPolicy(Qt::StrongFocus);
    installEventFilter(this);
}

void VoidRenderer::Initialize()
{
    CoreRenderer::Init();
    ReloadTextures();

    const int bg = VoidPreferences::Instance().GetSetting(Settings::Background).toInt();
    ResetBackground(bg == 0 ? Renderer::DefaultBG : Renderer::DefaultCheckerBG);
}

void VoidRenderer::Draw()
{
    if (m_CompareMode == ComparisonMode::GRID)
    {
        CoreRenderer::RenderGrid(m_RenderMatrix);
        glUseProgram(0);
        return;
    }

    if (m_ImageA && !m_ImageA->Empty())
    {
        const float w = m_CompareMode == ComparisonMode::HORIZONTAL ? width() * 0.5f : width();
        const float h = m_CompareMode == ComparisonMode::VERTICAL ? height() * 0.5f : height();

        m_RenderMatrix.projections[0]   = ModelViewProjectionMat(m_ImageA, w, h, m_ZoomFactor, m_Pan);
        m_RenderMatrix.inversions[0]    = glm::inverse(m_RenderMatrix.projections[0]);

        // Render Layers
        if (m_CompareMode == ComparisonMode::NONE)
        {
            RenderImage(m_RenderMatrix);
            if (m_Annotating)
            {
                if (HasGhosts()) RenderGhosts(m_RenderMatrix);
                if (HasAnnotation()) RenderAnnotations(m_RenderMatrix);
            }
        }
        else
        {
            if (m_ImageB)
            {
                m_RenderMatrix.projections[1]   = ModelViewProjectionMat(m_ImageB, w, h, m_ZoomFactor, m_Pan);
                m_RenderMatrix.inversions[1]    = glm::inverse(m_RenderMatrix.projections[1]);
            }

            RenderComparison(m_RenderMatrix, m_CompareMode);
        }

        RenderGuide(m_RenderMatrix);
        glUseProgram(0);
    }
    else
    {
        RenderBg();
        RenderGuide(m_RenderMatrix);
        glUseProgram(0);
    }
}

void VoidRenderer::Resized(int w, int h)
{
    m_RenderMatrix.viewRes = glm::vec2(static_cast<float>(w), static_cast<float>(h));
}

void VoidRenderer::mousePressEvent(QMouseEvent* event)
{
    m_Pressed = true;

    #if _QT6    /* Qt6 Compat */
    m_LastMouse = event->position();
    #else
    m_LastMouse = event->pos();
    #endif // _QT6

    if (m_CompareMode == ComparisonMode::WIPE)
    {
        const float swipex = SwipeX();
        if (std::abs(m_LastMouse.x() - swipex) < 10.f)
            m_Swiping = true;
    }

    if (m_Annotating)
    {
        const float glX = ((m_LastMouse.x() / float(width())) * 2.f) - 1.f;
        const float glY = 1.f - (m_LastMouse.y() / float(height()) * 2.f);

        const glm::vec2 p = InverseWorldPoint(m_RenderMatrix.inversions[0], {glX, glY});
        if (m_DrawType == DrawType::BRUSH)
        {
            EnsureHasAnnotation();
            DrawPoint(p);
        }
        else if (m_DrawType == DrawType::ERASER)
        {
            EraseStroke(p);
        }
        else if (m_DrawType == DrawType::TEXT)
        {
            EnsureCanType(p);
            setFocus();
        }
    }
}

void VoidRenderer::mouseReleaseEvent(QMouseEvent* event)
{
    m_Pressed = false;
    m_Swiping = false;

    if (m_Annotating)
    {
        CommitStroke();
        update();
    }
}

void VoidRenderer::mouseMoveEvent(QMouseEvent* event)
{
    // Fetch the mouse position
    #if _QT6    /* Qt6 Compat */
    int x = event->position().x();
    int y = event->position().y();
    #else
    int x = event->x();
    int y = event->y();
    #endif // _QT6

    if (m_Annotating && m_Pressed)
    {
        const float glX = ((x / float(width())) * 2.f) - 1.f;
        const float glY = 1.f - (y / float(height()) * 2.f);

        if (m_DrawType == DrawType::BRUSH)
        {
            DrawPoint(InverseWorldPoint(m_RenderMatrix.inversions[0], {glX, glY}));
            update();
        }
        else if (m_DrawType == DrawType::ERASER)
        {
            EraseStroke(InverseWorldPoint(m_RenderMatrix.inversions[0], {glX, glY}));
            update();
        }
        return;
    }

    if (m_CompareMode == ComparisonMode::WIPE)
    {
        const float swipex = SwipeX();
        VOID_LOG_INFO("SwipeX: {}", swipex);
        if (std::abs(x - swipex) < 10.f)
            setCursor(Qt::SizeHorCursor);
        else
            unsetCursor();

        if (m_Swiping)
        {
            SetSwipeX(x);
            update();
            return;
        }
    }

    /**
     * If the mouse is currently Pressed
     * track how much we have moved it, this will translate into the panning factor
     * which moves the image around
     */
    if (m_Pressed)
    {
        #if _QT6
        _QPoint delta = event->position() - m_LastMouse;
        m_LastMouse = event->position();
        #else
        _QPoint delta = event->pos() - m_LastMouse;
        m_LastMouse = event->pos();
        #endif // _QT6

        /* Calculate the delta for the movement in screen view space */
        const float dx = float(delta.x()) / width();
        const float dy = float(delta.y()) / height();

        /**
         * Pan speed scales the movement to match the translated OpenGL normalized
         * coordinates which has happened over Screen-space units (or pixels)
         * This speed is also governed by how much we have zoomed in
         */
        float speed = 2.f / m_ZoomFactor;

        /**
         * Update the offset with which the swipe handle needs to be moved to maintain a 1:1
         * placement with the panned texture
         */
        m_SwipeOffet += dx;

        /**
         * Open GL expects the 0, 0 of the texture on the bottom left
         * where we're rendering the image upside down to compensate that
         * hence the negated delta y so that the mouse movement correctly corresponds
         * to the movement
         */
        m_Pan += glm::vec2(dx * speed, -dy * speed);
        update();
    }

    // Update the X and Y Coordinates for the mouse movements
    m_RenderStatus->SetMouseCoordinates(x, y);

    // Fetch color values at the given point
    float pixels[4] = { 0.f }; /* R G B A*/
    #if _QT6
    glReadPixels(event->globalPosition().x(), height() - y + pos().y(), 1, 1, GL_RGBA, GL_FLOAT, pixels);
    #else
    glReadPixels(event->globalX(), height() - y + pos().y(), 1, 1, GL_RGBA, GL_FLOAT, pixels);
    #endif // _QT6

    /* Update the Pixel values on the Renderer Status bar */
    m_RenderStatus->SetColourValues(pixels[0], pixels[1], pixels[2], pixels[3]);
}

void VoidRenderer::wheelEvent(QWheelEvent* event)
{
    // Normalize to GL Coords
    #if _QT6_COMPAT        /* Qt6 Compat */
    m_TranslateX = (2.f * event->position().x() / width()) - 1.f;
    m_TranslateY = 1.f - (2.f * event->position().y() / height());
    #else
    m_TranslateX = (2.f * event->pos().x() / width()) - 1.f;
    m_TranslateY = 1.f - (2.f * event->pos().y() / height());
    #endif // _QT6_COMPAT

    if (event->angleDelta().y() > 0)
    {
        /* +ve or Zoom In */
        m_ZoomFactor *= 1.1f;
        m_ZoomFactor = std::min(m_ZoomFactor, MAX_ZOOM);
    }
    else
    {
        /* Zoom out */
        m_ZoomFactor *= 0.9091f;
        m_ZoomFactor = std::max(m_ZoomFactor, MIN_ZOOM);
    }

    emit zoomChanged(Zoom());
    update();
}

void VoidRenderer::keyPressEvent(QKeyEvent* event)
{
    if (m_Annotating && Typing())
    {
        HandleAnnotationTyping(event);
        return;
    }

    BasicRenderWidget::keyPressEvent(event);
}

bool VoidRenderer::eventFilter(QObject* object, QEvent* event)
{
    if (event->type() == QEvent::ShortcutOverride)
    {
        /**
         * We don't want any shorcuts to get triggered while the Renderer is open
         * for taking in Text annotation, this means the user is typing something
         * to be taken in as annotations for the current media, we certainly don't want
         * the pressed key to start invoking any shortcuts and make the player behave
         * in a funny manner, hence accept the event which was going to be passed on
         * to the Shortcut, to now be a keyPressEvent in the focussed widget i.e. this
         */
        if (Typing())
            event->accept();
    }

    return BasicRenderWidget::eventFilter(object, event);
}

void VoidRenderer::Render(const FloatImage& image)
{
    m_ImageA = image;
    m_ImageB = nullptr;

    m_CompareMode = ComparisonMode::NONE;

    if (m_ImageA)
    {
        m_RenderStatus->SetRenderResolution(m_ImageA->width, m_ImageA->height);
        m_RenderMatrix.imageRes[0] = glm::vec2(static_cast<float>(m_ImageA->width), static_cast<float>(m_ImageA->height));
        m_RenderMatrix.pixelAspect = m_ImageA->pixaspect;
    }

    RemoveAnnotation();
    Push(image);
    update();
}

void VoidRenderer::Render(const FloatImage& image, const SharedAnnotation& annotation)
{
    m_ImageA = image;
    m_ImageB = nullptr;
    // SetMessage("");

    m_CompareMode = ComparisonMode::NONE;

    if (m_ImageA)
    {
        m_RenderStatus->SetRenderResolution(m_ImageA->width, m_ImageA->height);
        m_RenderMatrix.imageRes[0] = glm::vec2(static_cast<float>(m_ImageA->width), static_cast<float>(m_ImageA->height));
        m_RenderMatrix.pixelAspect = m_ImageA->pixaspect;
    }

    SetAnnotation(annotation);
    Push(image);

    update();
}

void VoidRenderer::Render(const FloatImage& image, const SharedAnnotation& annotation, const SharedAnnotationGhosts& ghosts)
{
    m_ImageA = image;
    m_ImageB = nullptr;
    // SetMessage("");

    m_CompareMode = ComparisonMode::NONE;

    if (m_ImageA)
    {
        m_RenderStatus->SetRenderResolution(m_ImageA->width, m_ImageA->height);
        m_RenderMatrix.imageRes[0] = glm::vec2(static_cast<float>(m_ImageA->width), static_cast<float>(m_ImageA->height));
        m_RenderMatrix.pixelAspect = m_ImageA->pixaspect;
    }

    SetAnnotation(annotation);
    Push(image);
    Push(ghosts);

    update();
}

void VoidRenderer::Compare(const FloatImage& a, const FloatImage& b, const ComparisonMode& comparison, const BlendMode& blend)
{
    m_ImageA = a;
    m_ImageB = b;

    m_CompareMode = comparison;
    m_BlendMode = blend;

    // SetMessage("");
    if (m_ImageA)
    {
        m_RenderStatus->SetRenderResolution(m_ImageA->width, m_ImageA->height);
        m_RenderMatrix.imageRes[0] = glm::vec2(static_cast<float>(m_ImageA->width), static_cast<float>(m_ImageA->height));
        m_RenderMatrix.pixelAspect = m_ImageA->pixaspect;
    }

    if (m_ImageB)
        m_RenderMatrix.imageRes[1]      = glm::vec2(static_cast<float>(m_ImageB->width), static_cast<float>(m_ImageB->height));

    Push(a, b, comparison, blend);

    update();
}

void VoidRenderer::RenderGrid(const std::vector<FloatImage>& grid)
{
    Push(grid);
    // Hide the Error Label
    // SetMessage("");

    m_CompareMode = ComparisonMode::GRID;

    m_RenderStatus->SetRenderResolution(width(), height());
    update();
}

void VoidRenderer::Clear()
{
    m_ImageA = nullptr;
    m_ImageB = nullptr;

    ClearFrame();
    // SetMessage("");

    // CoreRenderer::Reset();
    update();
}

Renderer::RenderData<unsigned char> VoidRenderer::FrameBuffer()
{
    Renderer::RenderData<unsigned char> r;

    // This is temporary, till we get to do this ourselves
    // The main prob is that the glReadPixels are giving wrong values at the moment
    // Need to see how qt does that correctly
    QImage image = grabFramebuffer();
    QImage rgbimage(image.convertToFormat(QImage::Format::Format_RGBA8888));

    r.width = rgbimage.width();
    r.height = rgbimage.height();
    r.channels = 4;

    r.pixels.assign(rgbimage.constBits(), rgbimage.constBits() + rgbimage.sizeInBytes());
    return r;
}

void VoidRenderer::SetZoom(float zoom)
{
    if (m_ImageA)
    {
        m_ZoomFactor = float(m_ImageA->width) * zoom / (width() * 100);
        update();
    }
}

void VoidRenderer::ZoomToFit()
{
    m_ZoomFactor = 1.f;
    m_TranslateX = 0.f;
    m_TranslateY = 0.f;

    m_Pan = {0.f, 0.f};
    m_SwipeOffet = 0.f;
    emit zoomChanged(Zoom());
    update();
}

float VoidRenderer::MinZoom() const
{
    return m_ImageA ? (float)width() / m_ImageA->width * MIN_ZOOM * 100 : 0.f;
}

float VoidRenderer::MaxZoom() const
{
    return m_ImageA ? (float)width() / m_ImageA->width * MAX_ZOOM * 100 : 0.f;
}

void VoidRenderer::SetRows(int rows)
{
    ResetGridRows(rows);
    update();
}

void VoidRenderer::SetColumns(int columns)
{
    ResetGridColumns(columns);
    update();
}

void VoidRenderer::SetExposure(const float exposure)
{
    ResetExposure(exposure);
    update();
}

void VoidRenderer::SetGamma(const float gamma)
{
    ResetGamma(gamma);
    update();
}

void VoidRenderer::SetGain(const float gain)
{
    ResetGain(gain);
    update();
}

void VoidRenderer::SetChannelMode(int mode)
{
    ResetChannels(mode);
    update();
}

void VoidRenderer::SetPeelFactor(float factor)
{
    ResetPeelFactor(factor);
    update();
}

void VoidRenderer::SetViewerGuides(Renderer::ViewerGuides* guides)
{
    ResetGuides(guides);
    update();
}

void VoidRenderer::Reinit()
{
    ReinitShaders();
    update();
}

void VoidRenderer::ReloadTextures()
{
    if (m_CompareMode != ComparisonMode::NONE)
    {
        // Set The Image Buffer with the Images
        Push(m_ImageA, m_ImageB);
        ResetGrid();
    }
    else
    {
        // Update Image Render Buffer
        Push(m_ImageA);
    }
}

void VoidRenderer::ToggleAnnotation(bool t)
{
    m_Annotating = t;
    ResetAnnotationCursor();
}

void VoidRenderer::SetStrokeOpacity(float opacity)
{
    SetBrushOpacity(opacity);
    ResetAnnotationCursor();
}

void VoidRenderer::SetAnnotationColor(const glm::vec3& color)
{
    ResetAnnotationColor(color);
    ResetAnnotationCursor();
}
void VoidRenderer::SetAnnotationColor(const QColor& color)
{
    // This Renderer accepts colors normalized to 0.f - 1.f
    // const glm::vec3 c = { color.red() / 255.f, color.green() / 255.f, color.blue() / 255.f };
    ResetAnnotationColor({ color.red() / 255.f, color.green() / 255.f, color.blue() / 255.f });
    ResetAnnotationCursor();
}

void VoidRenderer::SetAnnotationSize(const float size)
{
    ResetAnnotationSize(size);
    ResetAnnotationCursor();
}

void VoidRenderer::SetAnnotationDrawType(const int type)
{
    m_DrawType = static_cast<Renderer::DrawType>(type);
    ResetAnnotationCursor();
}

void VoidRenderer::ClearAnnotations()
{
    m_Annotation = nullptr;
    DeleteAnnotation();
    update();

    emit annotationDeleted();
}

void VoidRenderer::ResetAnnotationCursor()
{
    if (!m_Annotating)
    {
        unsetCursor();
        return;
    }

    const int diameter = (BrushSize() * 500) + 4; // 4 units for boundaries

    if (m_DrawType == Renderer::DrawType::BRUSH)
    {
        QPixmap p(diameter, diameter);
        p.fill(Qt::transparent);

        QPainter painter(&p);
        painter.setRenderHint(QPainter::Antialiasing);

        const glm::vec3& color = BrushColor();
        painter.setBrush(QColor(color[0] * 255, color[1] * 255, color[2] * 255, BrushOpacity() * 255));
        painter.drawEllipse(0, 0, diameter, diameter);

        const int hotspot = diameter * 0.5;
        setCursor(QCursor(p, hotspot, hotspot));
    }
    else if (m_DrawType == Renderer::DrawType::ERASER)
    {
        QPixmap p(diameter + 4, diameter + 4);
        p.fill(Qt::transparent);

        QPainter painter(&p);
        painter.setRenderHint(QPainter::Antialiasing);

        painter.setPen(QPen(Qt::white, 2));
        painter.drawEllipse(2, 2, diameter, diameter);

        const int hotspot = diameter * 0.5;
        setCursor(QCursor(p, hotspot, hotspot));
    }
    else if (m_DrawType == Renderer::DrawType::TEXT)
    {
        setCursor(Qt::IBeamCursor);
    }
    else
    {
        unsetCursor();
    }
}

void VoidRenderer::HandleAnnotationTyping(QKeyEvent* event)
{
    switch (event->key())
    {
        case Qt::Key_Delete:
            DeleteChar();
            break;
        case Qt::Key_Backspace:
            BackspaceChar();
            break;
        case Qt::Key_Home:
            MoveCaretHome();
            break;
        case Qt::Key_Left:
            MoveCaretLeft();
            break;
        case Qt::Key_Right:
            MoveCaretRight();
            break;
        case Qt::Key_End:
            MoveCaretEnd();
            break;
        case Qt::Key_Return:
        case Qt::Key_Enter:
            CommitText();
            clearFocus();
            break;
        case Qt::Key_Escape:
            DiscardText();
            clearFocus();
            break;
        default:
            Type(event->text().toStdString());
    }

    update();
}

void VoidRenderer::EnsureHasAnnotation()
{
    if (!m_Annotation)
    {
        SetAnnotation(std::make_shared<Renderer::Annotation>());
        emit annotationCreated(m_Annotation);
    }
}

void VoidRenderer::EnsureCanType(const glm::vec2& p)
{
    if (!m_Annotation)
    {
        SetAnnotation(std::make_shared<Renderer::Annotation>());
        emit annotationCreated(m_Annotation);
    }

    if (!Typing())
        BeginTyping(p);
}

void VoidRenderer::SetAnnotation(const Renderer::SharedAnnotation& annotation)
{
    m_Annotation = annotation;
    Push(annotation);
}

void VoidRenderer::RemoveAnnotation()
{
    m_Annotation = nullptr;
    CoreRenderer::DeleteAnnotation();
}

VOID_NAMESPACE_CLOSE
