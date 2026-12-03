// Copyright (c) 2025 waaake
// Licensed under the MIT License

/* Qt */
#include <QListWidgetItem>

/* Internal */
#include "CachePreferences.h"
#include "ColorPreferences.h"
#include "GeneralPreferences.h"
#include "MediaViewPreferences.h"
#include "PreferencesUI.h"
#include "PlayerPreferences.h"
#include "VoidQExtensions/Delegates.h"

VOID_NAMESPACE_OPEN

VoidPreferencesWidget::VoidPreferencesWidget(QWidget* parent)
    : QDialog(parent)
{
    Build();
    AddSettings();
    Connect();
    m_SettingsList->setCurrentRow(0);

    setWindowTitle("VOID Preferences");
}

VoidPreferencesWidget::~VoidPreferencesWidget()
{
    m_layout->deleteLater();
    delete m_layout;
    m_layout = nullptr;
}

void VoidPreferencesWidget::Build()
{
    m_layout = new QVBoxLayout(this);

    m_PreferencesLayout = new QHBoxLayout;

    m_SettingsList = new QListWidget;
    m_SettingsList->setMinimumWidth(180);
    m_SettingsList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_SettingsList->setSizeAdjustPolicy(QListView::AdjustToContents);
    m_SettingsList->setResizeMode(QListView::Adjust);
    m_SettingsList->setItemDelegate(new HCustomItemDelegate(30, m_SettingsList));
    m_SettingsStacked = new QStackedWidget;

    m_PreferencesLayout->addWidget(m_SettingsList);
    m_PreferencesLayout->addWidget(m_SettingsStacked);

    m_OkButton = new QPushButton("&Ok");
    m_ApplyButton = new QPushButton("&Apply");
    m_CancelButton = new QPushButton("&Cancel");

    m_ButtonsLayout = new QHBoxLayout;

    m_ButtonsLayout->addStretch(1);
    m_ButtonsLayout->addWidget(m_OkButton);
    m_ButtonsLayout->addWidget(m_CancelButton);
    m_ButtonsLayout->addWidget(m_ApplyButton);

    m_layout->addLayout(m_PreferencesLayout);
    m_layout->addLayout(m_ButtonsLayout);
}

void VoidPreferencesWidget::AddSettings()
{
    /// General
    GeneralPreferences* generalPrefs = new GeneralPreferences(this);
    generalPrefs->Reset();
    m_SettingsList->addItem(ListViewItem("General", ":resources/icons/icon_settings_2.svg"));
    m_SettingsStacked->addWidget(generalPrefs);

    /// Player
    PlayerPreferences* playerPrefs = new PlayerPreferences(this);
    playerPrefs->Reset();
    m_SettingsList->addItem(ListViewItem("Player", ":resources/icons/icon_play_2.svg"));
    m_SettingsStacked->addWidget(playerPrefs);

    /// Cache
    CachePreferences* cachePrefs = new CachePreferences(this);
    cachePrefs->Reset();
    m_SettingsList->addItem(ListViewItem("Caching", ":resources/icons/icon_disks.svg"));
    m_SettingsStacked->addWidget(cachePrefs);

    /// Color Management
    ColorPreferences* colorPrefs = new ColorPreferences(this);
    colorPrefs->Reset();
    m_SettingsList->addItem(ListViewItem("Color Management", ":resources/icons/icon_grid.svg"));
    m_SettingsStacked->addWidget(colorPrefs);

    /// MediaView
    MediaViewPreferences* mediaViewPrefs = new MediaViewPreferences(this);
    mediaViewPrefs->Reset();
    m_SettingsList->addItem(ListViewItem("Media View", ":resources/icons/icon_views.svg"));
    m_SettingsStacked->addWidget(mediaViewPrefs);
}

QListWidgetItem* VoidPreferencesWidget::ListViewItem(const std::string& title, const std::string& icon) const
{
    QListWidgetItem* item = new QListWidgetItem(title.c_str(), m_SettingsList);
    item->setIcon(QIcon(icon.c_str()));

    return item;
}

void VoidPreferencesWidget::SaveCurrentSettings()
{
    BasicPreference* w = static_cast<BasicPreference*>(m_SettingsStacked->currentWidget());
    w->Save();
}

void VoidPreferencesWidget::SaveAndExit()
{
    SaveCurrentSettings();
    close();
}

void VoidPreferencesWidget::Connect()
{
    connect(m_SettingsList, &QListWidget::currentRowChanged, m_SettingsStacked, &QStackedWidget::setCurrentIndex);

    connect(m_CancelButton, &QPushButton::clicked, this, &QWidget::close);
    connect(m_OkButton, &QPushButton::clicked, this, &VoidPreferencesWidget::SaveAndExit);
    connect(m_ApplyButton, &QPushButton::clicked, this, &VoidPreferencesWidget::SaveCurrentSettings);
}

VOID_NAMESPACE_CLOSE
