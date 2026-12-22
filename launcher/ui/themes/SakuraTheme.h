// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include "DarkTheme.h"

class SakuraTheme final : public DarkTheme {
public:
    QString id() override { return "sakura"; }
    QString name() override { return "Sakura • Flower"; }
    QString tooltip() override { return "Midnight black with cherry blossom accents"; }
    bool hasStyleSheet() override { return true; }
    QPalette colorScheme() override {
        QPalette p = DarkTheme::colorScheme();
        p.setColor(QPalette::Window, QColor("#151018"));
        p.setColor(QPalette::Base, QColor("#0c090f"));
        p.setColor(QPalette::AlternateBase, QColor("#1b131e"));
        p.setColor(QPalette::Button, QColor("#241925"));
        p.setColor(QPalette::Text, QColor("#f5e8f1"));
        p.setColor(QPalette::WindowText, QColor("#f5e8f1"));
        p.setColor(QPalette::ButtonText, QColor("#f5e8f1"));
        p.setColor(QPalette::Highlight, QColor("#713958"));
        p.setColor(QPalette::HighlightedText, QColor("#fff4fa"));
        p.setColor(QPalette::Link, QColor("#f6a8ce"));
        p.setColor(QPalette::ToolTipBase, QColor("#2d2030"));
        p.setColor(QPalette::ToolTipText, QColor("#fff4fa"));
        p.setColor(QPalette::PlaceholderText, QColor("#a88da4"));
        return fadeInactive(p, .45, QColor("#151018"));
    }
    QString appStyleSheet() override {
        return QStringLiteral(R"QSS(
QMainWindow, QDialog { background: #151018; }
QMenuBar { background: #100c13; padding: 4px; }
QMenuBar::item { padding: 5px 9px; border-radius: 5px; }
QMenuBar::item:selected, QMenu::item:selected { background: #61334f; }
QMenu { background: #211724; border: 1px solid #53334a; padding: 5px; }
QMenu::item { padding: 6px 24px; border-radius: 5px; }
QToolBar { background: #1e1520; border: 1px solid #39263b; spacing: 6px; padding: 6px; }
QToolBar#instanceToolBar { background: #201623; border-radius: 10px; }
QToolButton, QPushButton { border: 1px solid #483047; border-radius: 7px; background: #2a1d2e; padding: 6px; }
QToolButton:hover, QPushButton:hover { background: #553149; border-color: #e7a6cb; }
QToolButton:pressed, QPushButton:pressed, QToolButton:checked { background: #7c4264; }
QPushButton:disabled, QToolButton:disabled { background: #211922; color: #806e7c; border-color: #332631; }
QPushButton:default, QToolButton#flowerLaunch { background: #f0a6cc; color: #231022; border-color: #ffd0e6; font-weight: 600; }
QToolButton#flowerLaunch:hover { background: #ffc6e2; }
QToolButton#flowerLaunch:disabled { background: #423141; color: #9d899b; border-color: #533c50; }
QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox { background: #100c14; border: 1px solid #4b344b; border-radius: 6px; padding: 5px; }
QLineEdit:focus, QComboBox:focus { border-color: #ed9bc7; }
QTabWidget::pane { border: 1px solid #51364d; border-radius: 6px; }
QTabBar::tab { padding: 8px 12px; background: #201623; border-radius: 5px; }
QTabBar::tab:selected { background: #633650; }
QGroupBox { border: 1px solid #473045; border-radius: 8px; margin-top: 12px; padding-top: 8px; }
QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; color: #efb6d7; }
QScrollBar:vertical { background: #151018; width: 10px; margin: 0; }
QScrollBar::handle:vertical { background: #76516c; border-radius: 5px; min-height: 24px; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QStatusBar { background: #100c13; color: #d7a8c4; }
)QSS");
    }
};
