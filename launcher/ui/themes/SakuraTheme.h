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
        p.setColor(QPalette::Window, QColor("#101014"));
        p.setColor(QPalette::Base, QColor("#0b0b0e"));
        p.setColor(QPalette::AlternateBase, QColor("#19191f"));
        p.setColor(QPalette::Button, QColor("#1e161e"));
        p.setColor(QPalette::Text, QColor("#f4edf2"));
        p.setColor(QPalette::WindowText, QColor("#f4edf2"));
        p.setColor(QPalette::ButtonText, QColor("#f4edf2"));
        p.setColor(QPalette::Highlight, QColor("#563044"));
        p.setColor(QPalette::HighlightedText, QColor("#fff5fa"));
        p.setColor(QPalette::Link, QColor("#f7abc9"));
        p.setColor(QPalette::ToolTipBase, QColor("#232329"));
        p.setColor(QPalette::ToolTipText, QColor("#fff5fa"));
        p.setColor(QPalette::PlaceholderText, QColor("#a69ba4"));
        return fadeInactive(p, .45, QColor("#101014"));
    }
    QString appStyleSheet() override {
        return QStringLiteral(R"QSS(
QMainWindow, QDialog { background: #101014; }
QMenuBar { background: #101014; padding: 4px; }
QMenuBar::item { padding: 6px 10px; border-radius: 6px; }
QMenuBar::item:selected, QMenu::item:selected { background: #3c2634; }
QMenu { background: #19191f; border: 1px solid #353039; padding: 6px; }
QMenu::item { padding: 8px 24px; border-radius: 5px; }
QToolBar { background: #141419; border: none; spacing: 5px; padding: 9px; }
QToolBar#mainToolBar { border-bottom: 1px solid #26252c; }
QToolBar#instanceToolBar { background: #141419; border-left: 1px solid #26252c; padding: 12px; spacing: 5px; }
QToolBar::separator { background: #2b2830; width: 1px; height: 1px; margin: 6px; }
QToolButton, QPushButton { border: 1px solid #3b2b36; border-radius: 8px; background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #211a22,stop:1 #151217); color: #f4e9ef; padding: 8px 12px; }
QToolBar#mainToolBar QToolButton { border: 1px solid transparent; background: transparent; padding: 8px; }
QToolBar#instanceToolBar QToolButton { border: 1px solid transparent; background: transparent; padding: 9px; text-align: left; }
QToolButton:hover, QPushButton:hover { background: #30212b; border-color: #775064; }
QToolBar#mainToolBar QToolButton:hover, QToolBar#instanceToolBar QToolButton:hover { background: #251b24; border-color: #503344; }
QToolButton:pressed, QPushButton:pressed, QToolButton:checked { background: #412937; }
QToolButton:disabled, QPushButton:disabled { color: #77737c; border-color: transparent; background: transparent; }
QPushButton:default, QPushButton#flowerPrimary, QToolBar QToolButton#flowerPrimary, QToolBar QToolButton#flowerLaunch {
    background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #462734,stop:0.45 #2d1b26,stop:1 #1b141d);
    color: #fbe5ef; border: 1px solid #805267; border-top-color: #ab7088;
    font-weight: 600; padding: 10px 14px;
}
QPushButton:default:hover, QPushButton#flowerPrimary:hover, QToolBar QToolButton#flowerPrimary:hover, QToolBar QToolButton#flowerLaunch:hover {
    background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #5b3544,stop:1 #2b1925);
    border-color: #d29bb0; color: #fff5f9;
}
QPushButton:default:pressed, QPushButton#flowerPrimary:pressed, QToolBar QToolButton#flowerPrimary:pressed, QToolBar QToolButton#flowerLaunch:pressed { background: #35212c; border-color: #c48da6; }
QPushButton:focus, QToolButton:focus { border-color: #bb849d; }
QPushButton:default:disabled, QPushButton#flowerPrimary:disabled, QToolBar QToolButton#flowerPrimary:disabled, QToolBar QToolButton#flowerLaunch:disabled { background: #211b22; color: #85727f; border-color: #38303a; }
QWidget#flowerHome { background: transparent; }
QLabel#flowerHomeTitle { background: transparent; color: #fff2f7; }
QLabel#flowerHomeDescription { background: transparent; color: #b7aab5; font-size: 14px; }
QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox { background: #0f0f13; border: 1px solid #34323b; border-radius: 7px; padding: 7px; }
QLineEdit:focus, QComboBox:focus { border-color: #ed9bc7; }
QTabWidget::pane { border: 1px solid #2d2c34; border-radius: 8px; }
QTabBar::tab { padding: 9px 13px; background: #18181e; border-radius: 6px; }
QTabBar::tab:selected { background: #4a2c3e; }
QGroupBox { border: 1px solid #302c34; border-radius: 9px; margin-top: 13px; padding-top: 8px; }
QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 5px; color: #f2b5ce; }
QScrollBar:vertical { background: #101014; width: 9px; margin: 0; }
QScrollBar::handle:vertical { background: #54434f; border-radius: 4px; min-height: 24px; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QStatusBar { background: #101014; color: #a69ba4; border-top: 1px solid #26252c; }
)QSS");
    }
};
