// SPDX-License-Identifier: GPL-3.0-only
// Flawless Launcher: black and red space theme (fork of Prism Launcher, not affiliated with it)
#include "FlawlessTheme.h"

#include <QObject>

namespace {
// Palette
const QColor bg(10, 10, 13);       // window
const QColor surface(20, 20, 23);  // panels, inputs
const QColor raised(28, 28, 33);   // buttons, hover
const QColor border(43, 43, 49);
const QColor text(236, 236, 239);
const QColor muted(154, 154, 163);
const QColor accent(61, 61, 71);  // neutral selection
}  // namespace

QString FlawlessTheme::id()
{
    return "flawless";
}

QString FlawlessTheme::name()
{
    return QObject::tr("Flawless");
}

QString FlawlessTheme::tooltip()
{
    return QObject::tr("Clean monochrome space theme");
}

QPalette FlawlessTheme::colorScheme()
{
    QPalette p;
    p.setColor(QPalette::Window, bg);
    p.setColor(QPalette::WindowText, text);
    p.setColor(QPalette::Base, surface);
    p.setColor(QPalette::AlternateBase, QColor(24, 24, 28));
    p.setColor(QPalette::ToolTipBase, raised);
    p.setColor(QPalette::ToolTipText, text);
    p.setColor(QPalette::Text, text);
    p.setColor(QPalette::Button, raised);
    p.setColor(QPalette::ButtonText, text);
    p.setColor(QPalette::BrightText, QColor(255, 120, 120));
    p.setColor(QPalette::Link, accent);
    p.setColor(QPalette::Highlight, accent);
    p.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    p.setColor(QPalette::Link, QColor(220, 220, 228));
    p.setColor(QPalette::PlaceholderText, muted);
    p.setColor(QPalette::Mid, border);
    p.setColor(QPalette::Dark, QColor(5, 5, 7));
    return fadeInactive(p, fadeAmount(), fadeColor());
}

double FlawlessTheme::fadeAmount()
{
    return 0.5;
}

QColor FlawlessTheme::fadeColor()
{
    return bg;
}

bool FlawlessTheme::hasStyleSheet()
{
    return true;
}

QString FlawlessTheme::appStyleSheet()
{
    return QStringLiteral(R"(
QToolTip { color: #ececef; background-color: #1c1c21; border: 1px solid #2b2b31; border-radius: 6px; padding: 4px 8px; }

QToolBar { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #0a0a0d, stop:1 #0d0d10); border: none; border-bottom: 1px solid #2b2b31; padding: 4px; spacing: 4px; }
QToolBar::separator { background: #2b2b31; width: 1px; height: 1px; margin: 4px; }
QToolBar QToolButton { border: none; border-radius: 8px; padding: 6px 10px; }
QToolBar QToolButton:hover { background: #1c1c21; }
QToolBar QToolButton:pressed, QToolBar QToolButton:checked { background: #2b2b31; }

QToolButton#quickAccountButton { border: 2px solid transparent; border-radius: 16px; padding: 2px; }
QToolButton#quickAccountButton:hover { background: #1c1c21; }
QToolButton#quickAccountButton:checked { border-color: #ececef; background: transparent; }

QPushButton { background: #1c1c21; border: 1px solid #2b2b31; border-radius: 8px; padding: 6px 14px; }
QPushButton:hover { background: #24242a; }
QPushButton:pressed { background: #2b2b31; }
QPushButton:default { background: #ececef; color: #111114; border-color: #ececef; font-weight: bold; }
QPushButton:default:hover { background: #ffffff; }
QPushButton:disabled { color: #6a5d62; background: #141417; }

QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QPlainTextEdit, QTextEdit {
    background: #141417; border: 1px solid #2b2b31; border-radius: 8px; padding: 5px 8px;
    selection-background-color: #4a4a55; selection-color: #ffffff;
}
QLineEdit:focus, QSpinBox:focus, QComboBox:focus, QPlainTextEdit:focus, QTextEdit:focus { border-color: #4a4a54; }

QListView, QTreeView, QTableView { background: rgba(18, 17, 21, 220); border: 1px solid #222227; border-radius: 10px; outline: none; }
QListView::item, QTreeView::item { border-radius: 6px; padding: 3px; }
QListView::item:hover, QTreeView::item:hover { background: #1c1c21; }
QHeaderView::section { background: #141417; border: none; border-bottom: 1px solid #2b2b31; padding: 6px; color: #9a9aa3; }

QTabWidget::pane { border: 1px solid #222227; border-radius: 10px; top: -1px; }
QTabBar::tab { background: transparent; color: #9a9aa3; padding: 7px 14px; border: none; border-bottom: 2px solid transparent; }
QTabBar::tab:selected { color: #ffffff; border-bottom: 2px solid #ececef; }
QTabBar::tab:hover { color: #ececef; }

QMenu { background: #141417; border: 1px solid #2b2b31; border-radius: 10px; padding: 6px; }
QMenu::item { padding: 6px 24px 6px 12px; border-radius: 6px; }
QMenu::item:selected { background: #1c1c21; }
QMenu::separator { height: 1px; background: #2b2b31; margin: 5px 8px; }

QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar::handle:vertical { background: #2b2b31; border-radius: 4px; min-height: 30px; }
QScrollBar::handle:vertical:hover { background: #3c3c44; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle:horizontal { background: #2b2b31; border-radius: 4px; min-width: 30px; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: none; }

QProgressBar { background: #141417; border: none; border-radius: 6px; text-align: center; height: 12px; }
QProgressBar::chunk { background: #d8d8de; border-radius: 6px; }

QStatusBar { background: #0a0a0d; color: #9a9aa3; }
QStatusBar::item { border: none; }
QGroupBox { border: 1px solid #222227; border-radius: 10px; margin-top: 14px; padding-top: 6px; }
QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; color: #9a9aa3; }
QTreeView#accountList { border: none; border-radius: 12px; background: #141417; }
QTreeView#accountList::item { padding: 8px 4px; border-radius: 0; }
QTreeView#accountList::item:selected { background: #222227; color: #ffffff; }
QTreeView#accountList::item:hover:!selected { background: #1a1a1f; }
QToolBar[orientation="2"] QToolButton { text-align: left; padding: 7px 12px; }
QToolBar QToolButton:disabled { color: #55555e; }
QWidget#nameLabel QTextEdit { padding: 0px; border: none; background: transparent; }
QCheckBox, QRadioButton { spacing: 8px; }
QCheckBox::indicator, QRadioButton::indicator { width: 15px; height: 15px; border: 1px solid #3c3c44; background: #141417; }
QCheckBox::indicator { border-radius: 4px; }
QRadioButton::indicator { border-radius: 8px; }
QCheckBox::indicator:checked, QRadioButton::indicator:checked { background: #ececef; border-color: #ececef; }
QCheckBox::indicator:hover, QRadioButton::indicator:hover { border-color: #8a8a94; }
QFrame[frameShape="4"], QFrame[frameShape="5"] { color: #222227; }
)");
}
