// SPDX-License-Identifier: GPL-3.0-only
// Flawless Launcher: black and red space theme (fork of Prism Launcher, not affiliated with it)
#include "FlawlessTheme.h"

#include <QObject>

namespace {
// Palette
const QColor bg(10, 10, 13);       // window
const QColor surface(18, 17, 21);  // panels, inputs
const QColor raised(30, 26, 31);   // buttons, hover
const QColor border(58, 30, 36);
const QColor text(238, 232, 233);
const QColor muted(160, 145, 150);
const QColor accent(229, 32, 54);  // red
}  // namespace

QString FlawlessTheme::id()
{
    return "flawless";
}

QString FlawlessTheme::name()
{
    return QObject::tr("Flawless (red & black)");
}

QString FlawlessTheme::tooltip()
{
    return QObject::tr("Black and red space theme");
}

QPalette FlawlessTheme::colorScheme()
{
    QPalette p;
    p.setColor(QPalette::Window, bg);
    p.setColor(QPalette::WindowText, text);
    p.setColor(QPalette::Base, surface);
    p.setColor(QPalette::AlternateBase, QColor(22, 20, 25));
    p.setColor(QPalette::ToolTipBase, raised);
    p.setColor(QPalette::ToolTipText, text);
    p.setColor(QPalette::Text, text);
    p.setColor(QPalette::Button, raised);
    p.setColor(QPalette::ButtonText, text);
    p.setColor(QPalette::BrightText, QColor(255, 99, 99));
    p.setColor(QPalette::Link, accent);
    p.setColor(QPalette::Highlight, accent);
    p.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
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
QToolTip { color: #eee8e9; background-color: #1e1a1f; border: 1px solid #3a1e24; border-radius: 6px; padding: 4px 8px; }

QToolBar { background: qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0 #0a0a0d, stop:1 #120a0d); border: none; border-bottom: 1px solid #3a1e24; padding: 4px; spacing: 4px; }
QToolBar::separator { background: #3a1e24; width: 1px; height: 1px; margin: 4px; }
QToolBar QToolButton { border: none; border-radius: 8px; padding: 6px 10px; }
QToolBar QToolButton:hover { background: #1e1a1f; }
QToolBar QToolButton:pressed, QToolBar QToolButton:checked { background: #3a1e24; }

QToolButton#quickAccountButton { border: 2px solid transparent; border-radius: 16px; padding: 2px; }
QToolButton#quickAccountButton:hover { background: #1e1a1f; }
QToolButton#quickAccountButton:checked { border-color: #e52036; background: transparent; }

QPushButton { background: #1e1a1f; border: 1px solid #3a1e24; border-radius: 8px; padding: 6px 14px; }
QPushButton:hover { background: #2a1d23; }
QPushButton:pressed { background: #3a1e24; }
QPushButton:default { background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #ff3b4f, stop:1 #b0101f); color: #ffffff; border-color: #e52036; font-weight: bold; }
QPushButton:default:hover { background: #ff3b4f; }
QPushButton:disabled { color: #6a5d62; background: #121115; }

QLineEdit, QSpinBox, QDoubleSpinBox, QComboBox, QPlainTextEdit, QTextEdit {
    background: #121115; border: 1px solid #3a1e24; border-radius: 8px; padding: 5px 8px;
    selection-background-color: #e52036; selection-color: #ffffff;
}
QLineEdit:focus, QSpinBox:focus, QComboBox:focus, QPlainTextEdit:focus, QTextEdit:focus { border-color: #e52036; }

QListView, QTreeView, QTableView { background: rgba(18, 17, 21, 220); border: 1px solid #2a1a1f; border-radius: 10px; outline: none; }
QListView::item, QTreeView::item { border-radius: 6px; padding: 3px; }
QListView::item:hover, QTreeView::item:hover { background: #1e1a1f; }
QHeaderView::section { background: #121115; border: none; border-bottom: 1px solid #3a1e24; padding: 6px; color: #a0919a; }

QTabWidget::pane { border: 1px solid #2a1a1f; border-radius: 10px; top: -1px; }
QTabBar::tab { background: transparent; color: #a0919a; padding: 7px 14px; border: none; border-bottom: 2px solid transparent; }
QTabBar::tab:selected { color: #eee8e9; border-bottom: 2px solid #e52036; }
QTabBar::tab:hover { color: #eee8e9; }

QMenu { background: #121115; border: 1px solid #3a1e24; border-radius: 10px; padding: 6px; }
QMenu::item { padding: 6px 24px 6px 12px; border-radius: 6px; }
QMenu::item:selected { background: #1e1a1f; }
QMenu::separator { height: 1px; background: #3a1e24; margin: 5px 8px; }

QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar::handle:vertical { background: #3a1e24; border-radius: 4px; min-height: 30px; }
QScrollBar::handle:vertical:hover { background: #5a2a33; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle:horizontal { background: #3a1e24; border-radius: 4px; min-width: 30px; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: none; }

QProgressBar { background: #121115; border: none; border-radius: 6px; text-align: center; height: 12px; }
QProgressBar::chunk { background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 #8a0f1c, stop:1 #ff3b4f); border-radius: 6px; }

QStatusBar { background: #0a0a0d; color: #a0919a; }
QStatusBar::item { border: none; }
QGroupBox { border: 1px solid #2a1a1f; border-radius: 10px; margin-top: 14px; padding-top: 6px; }
QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; color: #a0919a; }
QTreeView#accountList { border: none; border-radius: 12px; background: #121115; }
QTreeView#accountList::item { padding: 8px 4px; border-radius: 0; }
QTreeView#accountList::item:selected { background: #2a1a1f; color: #ffffff; }
QTreeView#accountList::item:hover:!selected { background: #1a1619; }
QToolBar[orientation="2"] QToolButton { text-align: left; padding: 7px 12px; }
QToolBar QToolButton:disabled { color: #4a3f44; }
QWidget#nameLabel QTextEdit { padding: 0px; border: none; background: transparent; }
)");
}
