// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Qt */
#include <QSignalBlocker>

/* Internal */
#include "ColorController.h"
#include "VoidCore/Processors/ColorProcessor.h"
#include "VoidIconForge/IconForge.h"
#include "VoidColor/ColorEngine.h"
#include "VoidQExtensions/Tooltip.h"

VOID_NAMESPACE_OPEN

ColorController::ColorController(QWidget* parent)
    : ControlCombo(parent)
{
    Setup();
    connect(this, &QComboBox::currentTextChanged, this, [this](const QString& value) { emit colorDisplayChanged(value.toStdString());});
}

void ColorController::Setup()
{
    ColorProcessor& proc = ColorProcessor::Instance();
    for (std::string& display : proc.Displays())
        addItem(display.c_str());

    setCurrentText(proc.DefaultDisplay().c_str());
}

ColorController2::ColorController2(QWidget* parent)
    : QWidget(parent)
{
    Build();
}

ColorController2::~ColorController2()
{
    m_Layout->deleteLater();
    delete m_Layout;
    m_Layout = nullptr;
}

void ColorController2::Setup(ColorEngine* engine)
{
    m_Engine = engine;
    Reset();

    connect(m_ViewController, &QComboBox::currentTextChanged, engine, &ColorEngine::SetView);
    connect(m_SettingsButton, &QToolButton::clicked, this, [this]() -> void
    {
        emit editColorSettingsRequested(m_Engine);
    });
    
    connect(m_Engine, &ColorEngine::displayChanged, this, &ColorController2::Reset);
    connect(m_Engine, &ColorEngine::viewChanged, this, [this]() -> void
    {
        const QSignalBlocker blocker(m_ViewController);
        m_ViewController->setCurrentText(m_Engine->ActiveView());
    });
}

void ColorController2::Build()
{
    m_Layout = new QHBoxLayout(this);
    m_ViewController = new ControlCombo(this);
    m_ViewController->setSizeAdjustPolicy(QComboBox::AdjustToContents);

    m_SettingsButton = new QToolButton(this);
    m_SettingsButton->setAutoRaise(true);

    QIcon icon;
	icon.addPixmap(
        IconForge::GetPixmap(IconType::icon_manufacturing, _DARK_COLOR(QPalette::Text, 190)), QIcon::Disabled
    );
	icon.addPixmap(
        IconForge::GetPixmap(IconType::icon_manufacturing, _DARK_COLOR(QPalette::Text, 120)), QIcon::Normal
    );
    m_SettingsButton->setIcon(icon);

    m_Layout->addWidget(m_ViewController);
    m_Layout->addWidget(m_SettingsButton);
    m_Layout->setContentsMargins(0, 0, 0, 0);
}

void ColorController2::Reset()
{
    const QSignalBlocker blocker(m_ViewController);
    m_ViewController->clear();

    if (m_Engine->Enabled())
    {
        m_ViewController->addItems(m_Engine->Views());
        m_ViewController->setCurrentText(m_Engine->ActiveView());

        setEnabled(true);
        m_ViewController->setToolTip(ToolTipString("View Transform", "Select OCIO display view transform to apply."));
        m_SettingsButton->setToolTip(ToolTipString("OCIO Display Settings", "Configure OCIO Settings"));
    }
    else
    {
        setEnabled(false);
        m_ViewController->setToolTip(
            ToolTipString(
                "View Transform",
                "Color Management is currently Disabled. Enable them via VOID Preferences."
            )
        );
        m_SettingsButton->setToolTip(
            ToolTipString(
                "OCIO Display Settings",
                "Color Management is currently Disabled. Enable them via VOID Preferences."
            )
        );
    }
}

VOID_NAMESPACE_CLOSE
