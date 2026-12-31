// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* STD */
#include <algorithm>

/* Qt */
#include <QLabel>

/* Internal */
#include "ViewerGuides.h"
#include "VoidBridge/Globals.h"
#include "VoidIconForge/IconForge.h"
#include "VoidObjects/Viewer/Guides.h"
#include "VoidQExtensions/Frame.h"
#include "VoidQExtensions/Utility.h"

VOID_NAMESPACE_OPEN

/// ViewerGuidesController

ViewerGuidesController::ViewerGuidesController(QWidget* parent)
    : QWidget(parent)
{
    Setup();
}

ViewerGuidesController::~ViewerGuidesController()
{
    m_Layout->deleteLater();
    delete m_Layout;
    m_Layout = nullptr;
}

void ViewerGuidesController::Setup()
{
    m_GuidesSelector = new ViewerGuidesSelector(m_Guides, this);

    m_Layout = new QVBoxLayout(this);
    m_GuidesButton = new QToolButton;
    m_GuidesButton->setIcon(IconForge::GetIcon(IconType::icon_width_wide, _DARK_COLOR(QPalette::Text, 100)));
    m_GuidesButton->setAutoRaise(true);

    m_Layout->setContentsMargins(0, 0, 0, 0);
    m_Layout->addWidget(m_GuidesButton);

    connect(m_GuidesButton, &QToolButton::clicked, this, [this]() -> void
    {
        const QSize s = m_GuidesSelector->sizeHint();
		Qtlity::Move(m_GuidesSelector, mapToGlobal(QPoint(-s.width() * 0.5, y() + height())));
        m_GuidesSelector->exec();
    });
    connect(m_GuidesSelector, &ViewerGuidesSelector::updated, this, [this]() -> void
    {
        emit viewerGuidesChanged(&m_Guides);
    });
}

/// GuideSwitch

GuideSwitch::GuideSwitch(FrameGuide& guide, QWidget* parent)
    : QToolButton(parent)
    , m_Guide(std::move(guide))
{
    Setup();
}

void GuideSwitch::Setup()
{
    QIcon icon;
    QString name;
    if (m_Guide.aspect.Square())
    {
        name = QString("%1:%2").arg(m_Guide.aspect.num).arg(m_Guide.aspect.den);
        icon.addPixmap(IconForge::GetPixmap(IconType::icon_crop_square, _DARK_COLOR(QPalette::Text, 120)), QIcon::Normal, QIcon::Off);
        icon.addPixmap(IconForge::GetPixmap(IconType::icon_crop_square, _COLOR(QPalette::Highlight)), QIcon::Normal, QIcon::On);
    }
    else
    {
        if (m_Guide.aspect.den > 1)
            name = QString("%1:%2").arg(m_Guide.aspect.num).arg(m_Guide.aspect.den);
        else
            name = QString::number(m_Guide.aspect.num);

        if (m_Guide.aspect.Horizontal())
        {
            icon.addPixmap(IconForge::GetPixmap(IconType::icon_crop_16_9, _DARK_COLOR(QPalette::Text, 120)), QIcon::Normal, QIcon::Off);
            icon.addPixmap(IconForge::GetPixmap(IconType::icon_crop_16_9, _COLOR(QPalette::Highlight)), QIcon::Normal, QIcon::On);
        }
        else
        {
            icon.addPixmap(IconForge::GetPixmap(IconType::icon_crop_9_16, _DARK_COLOR(QPalette::Text, 120)), QIcon::Normal, QIcon::Off);
            icon.addPixmap(IconForge::GetPixmap(IconType::icon_crop_9_16, _COLOR(QPalette::Highlight)), QIcon::Normal, QIcon::On);
        }
    }

    setText(name);
    setIcon(icon);

    setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    setCheckable(true);
    setAutoRaise(true);
}

/// ViewerGuidesSelector

ViewerGuidesSelector::ViewerGuidesSelector(Renderer::ViewerGuides& guides, QWidget* parent)
    : TranslucentDialog(parent)
    , m_Guides(guides)
{
    Build();
    Setup();
}

ViewerGuidesSelector::~ViewerGuidesSelector()
{
    m_Layout->deleteLater();
    delete m_Layout;
    m_Layout = nullptr;
}

void ViewerGuidesSelector::Build()
{
    m_Layout = new QVBoxLayout(this);
    m_GuideGrid = new QGridLayout;

    SetupGuides();

    /// Basic Components
    QHBoxLayout* safeLayout = new QHBoxLayout;

    m_TitleSafe = new QCheckBox("Title Safe", this);
    m_ActionSafe = new QCheckBox("Action Safe", this);

    safeLayout->addWidget(m_TitleSafe);
    safeLayout->addWidget(m_ActionSafe);

    QGridLayout* opacityLayout = new QGridLayout;
    m_OpacitySlider = new QSlider(Qt::Horizontal, this);

    opacityLayout->addWidget(new QLabel("External Opacity", this), 0, 0);
    opacityLayout->addWidget(m_OpacitySlider, 0, 1, 1, -1);

    m_GridOpacitySlider = new QSlider(Qt::Horizontal, this);

    opacityLayout->addWidget(new QLabel("Line Opacity", this), 1, 0);
    opacityLayout->addWidget(m_GridOpacitySlider, 1, 1, 1, -1);

    QHBoxLayout* colorLayout = new QHBoxLayout;

    m_GuideColorButton = new ColorSelectionButton;
    m_TitleSafeColorButton = new ColorSelectionButton;
    m_ActionSafeColorButton = new ColorSelectionButton;

    colorLayout->addWidget(new QLabel("Guide Color", this));
    colorLayout->addWidget(m_GuideColorButton);
    colorLayout->addWidget(new QLabel("Title Safe Color", this));
    colorLayout->addWidget(m_TitleSafeColorButton);
    colorLayout->addWidget(new QLabel("Action Safe Color", this));
    colorLayout->addWidget(m_ActionSafeColorButton);

    m_Layout->addLayout(m_GuideGrid);
    m_Layout->addWidget(new HLine(this));
    m_Layout->addLayout(safeLayout);
    m_Layout->addLayout(opacityLayout);
    m_Layout->addLayout(colorLayout);
}

void ViewerGuidesSelector::Setup()
{
    for (auto*& w : findChildren<GuideSwitch*>())
    {
        auto it = std::find(m_Guides.guides.begin(), m_Guides.guides.end(), w->Guide());
        if (it != m_Guides.guides.end())
            w->setChecked(true);
    }

    m_OpacitySlider->setValue(m_Guides.opacity * 100);
    m_GridOpacitySlider->setValue(m_Guides.colorOpacity * 100);

    m_TitleSafe->setChecked(m_Guides.showTitleSafe);
    m_ActionSafe->setChecked(m_Guides.showActionSafe);

    m_GuideColorButton->SetColor(ToQColor(m_Guides.color1));
    m_GuideColorButton->setFixedSize(QSize(20, 20));

    m_TitleSafeColorButton->SetColor(ToQColor(m_Guides.color2));
    m_TitleSafeColorButton->setFixedSize(QSize(20, 20));

    m_ActionSafeColorButton->SetColor(ToQColor(m_Guides.color3));
    m_ActionSafeColorButton->setFixedSize(QSize(20, 20));

    connect(m_TitleSafe, &QCheckBox::toggled, this, [this](bool checked) -> void
    {
        m_Guides.showTitleSafe = checked;
        emit updated();
    });
    connect(m_ActionSafe, &QCheckBox::toggled, this, [this](bool checked) -> void
    {
        m_Guides.showActionSafe = checked;
        emit updated();
    });
    connect(m_OpacitySlider, &QSlider::valueChanged, this, [this](int val) -> void
    {
        m_Guides.opacity = val / 100.f;
        emit updated();
    });
    connect(m_GridOpacitySlider, &QSlider::valueChanged, this, [this](int val) -> void
    {
        m_Guides.colorOpacity = val / 100.f;
        emit updated();
    });

    /// Color
    connect(m_GuideColorButton, &ColorSelectionButton::colorChanged, this, [this](const QColor& color) -> void
    {
        m_Guides.color1 = ToVec3Color(color);
        emit updated();
    });
    connect(m_TitleSafeColorButton, &ColorSelectionButton::colorChanged, this, [this](const QColor& color) -> void
    {
        m_Guides.color2 = ToVec3Color(color);
        emit updated();
    });
    connect(m_ActionSafeColorButton, &ColorSelectionButton::colorChanged, this, [this](const QColor& color) -> void
    {
        m_Guides.color3 = ToVec3Color(color);
        emit updated();
    });

    connect(EngineGlobals::GetViewerGuideRegistry(), &ViewerGuideRegistry::updated, this, &ViewerGuidesSelector::ResetGuides);
}

void ViewerGuidesSelector::SetupGuides()
{
    std::vector<FrameGuide> guides = EngineGlobals::GetViewerGuideRegistry()->Guides();

    const int gcount = static_cast<int>(guides.size());
    const int colcount = gcount > 5 ? std::ceil(gcount / 2) : gcount;

    for (int i = 0; i < gcount; ++i)
    {
        GuideSwitch* s = new GuideSwitch(guides[i], this);
        s->setFixedSize(QSize(50, 50));

        connect(s, &GuideSwitch::toggled, this, [=, this](bool checked) -> void
        {
            FrameGuide f = s->Guide();

            if (checked)
            {
                m_Guides.guides.push_back(std::move(f));
                emit updated();
                return;
            }

            auto it = std::find(m_Guides.guides.begin(), m_Guides.guides.end(), f);
            if (it != m_Guides.guides.end())
                m_Guides.guides.erase(it);

            emit updated();
        });

        int row = i / colcount;
        int col = i % colcount;
        m_GuideGrid->addWidget(s, row, col);
    }
}

void ViewerGuidesSelector::ResetGuides()
{
    for (auto* w : m_GuideGrid->findChildren<GuideSwitch*>())
    {
        w->hide();
        w->setParent(nullptr);
        w->deleteLater();
        delete w;
        w = nullptr;
    }

    SetupGuides();
}

QColor ViewerGuidesSelector::ToQColor(const glm::vec3& color) const
{
    return QColor(color.x * 255.f, color.y * 255.f, color.z * 255.f);
}

glm::vec3 ViewerGuidesSelector::ToVec3Color(const QColor& color) const
{
    return glm::vec3(color.red() / 255.f, color.green() / 255.f, color.blue() / 255.f);
}

VOID_NAMESPACE_CLOSE
