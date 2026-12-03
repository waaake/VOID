// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Qt */
#include <QFileDialog>

/* Internal */
#include "ColorPreferences.h"
#include "VoidObjects/Preferences/Preferences.h"
#include "VoidBridge/Globals.h"
#include "VoidColor/ColorEngine.h"

VOID_NAMESPACE_OPEN

ColorPreferences::ColorPreferences(QWidget* parent)
    : BasicPreference(parent)
{
    Build();
    Setup();
}

void ColorPreferences::Reset()
{
    /// We want that our config combo be always fetched from the current active config,
    /// this gives the users an accurate representation as to what's the current config
    m_FileEdit->setText(VoidPreferences::Instance().GetSetting(Settings::ColorConfigFile).toString());
}

void ColorPreferences::Save()
{
    VoidPreferences& pref = VoidPreferences::Instance();
    pref.Set(Settings::ColorConfigType, QVariant(m_ConfigCombo->currentIndex()));
    pref.Set(Settings::ColorConfigFile, QVariant(m_FileEdit->text()));
}

void ColorPreferences::Build()
{
    m_Layout = new QGridLayout(this);

    QLabel* description = new QLabel("This setting allows to configure the current OCIO config to be used within VOID.\n");

    m_ConfigCombo = new QComboBox(this);
    m_FileEdit = new QLineEdit(this);
    m_ChooseButton = new QPushButton("Choose...");

    m_Layout->addWidget(description, 0, 0, 1, 3);
    m_Layout->addWidget(new QLabel("Config"));
    m_Layout->addWidget(m_ConfigCombo, 1, 1);
    m_Layout->addWidget(m_FileEdit, 2, 1);
    m_Layout->addWidget(m_ChooseButton, 2, 3);

    m_Layout->setRowStretch(3, 1);
}

void ColorPreferences::Setup()
{
    const ColorEngine* e = EngineGlobals::ColorController();
    const ColorProcessor::Config& c = e->ActiveConfig();
    m_ConfigCombo->addItems({ "Built-in", "VOID-default", "Environment", "Custom", "Disabled" });
    m_ConfigCombo->setCurrentIndex(static_cast<int>(c));

    m_FileEdit->setEnabled(c == ColorProcessor::Config::File);
    m_FileEdit->setPlaceholderText("Custom OCIO Config");

    m_ChooseButton->setEnabled(c == ColorProcessor::Config::File);

    connect(m_ConfigCombo, static_cast<void (QComboBox::*)(int)>(&QComboBox::currentIndexChanged), this, [this](int index) -> void
    {
        const bool enabled = static_cast<ColorProcessor::Config>(index) == ColorProcessor::Config::File;
        m_FileEdit->setEnabled(enabled);
        m_ChooseButton->setEnabled(enabled);
    });

    connect(m_ChooseButton, &QPushButton::clicked, this, [this]() -> void
    {
        QString filename = QFileDialog::getOpenFileName(this, "Browse Color Config", "", "Color Config Files (*.ocio)");
        if (filename.isEmpty()) return;
        m_FileEdit->setText(filename);
    });
}

VOID_NAMESPACE_CLOSE
