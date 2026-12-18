#pragma once

// Solas Edition: the colours behind the "Claude Dark", "Claude Light", "MCP App Dark" and "MCP App Light" themes.
// ThemeManager::ApplyTheme() applies them like any other theme of the settings list (see ThemeManager.cpp);
// this header only supplies the palette, the style sheet and the tokens.
// Header-only and Q_OBJECT-free on purpose, so the fork needs no CMake/moc changes.
// Literals go through QString::fromUtf8 on plain narrow strings: that survives MSVC with or without /utf-8.

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QColor>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QList>
#include <QMenu>
#include <QPair>
#include <QPalette>
#include <QSettings>
#include <QStandardPaths>
#include <QStringList>
#include <QStyleFactory>
#include <QStyleHints>
#include <QTimer>
#include <QtGlobal>

#include <array>

#include "include/ui/setting/ThemeManager.hpp"

#ifndef SLS
#define SLS(x) QString::fromUtf8(x)
#endif

namespace Solas {

    // Theme names as stored in the settings and shown in the theme list. Never translated: the stored text is the key.
    inline QString claudeDarkTheme() { return SLS("Claude Dark"); }
    inline QString claudeLightTheme() { return SLS("Claude Light"); }
    inline QString mcpDarkTheme() { return SLS("MCP App Dark"); }
    inline QString mcpLightTheme() { return SLS("MCP App Light"); }

    inline QStringList themeNames() {
        return {claudeDarkTheme(), claudeLightTheme(), mcpDarkTheme(), mcpLightTheme()};
    }

    enum class ThemeKind { None, ClaudeDark, ClaudeLight, McpDark, McpLight };

    inline ThemeKind themeKind(const QString &theme) {
        const QString lower = theme.trimmed().toLower();
        if (lower == SLS("claude dark")) return ThemeKind::ClaudeDark;
        if (lower == SLS("claude light")) return ThemeKind::ClaudeLight;
        if (lower == SLS("mcp app dark")) return ThemeKind::McpDark;
        if (lower == SLS("mcp app light")) return ThemeKind::McpLight;
        return ThemeKind::None;
    }

    inline bool isClaudeTheme(const QString &theme) {
        const ThemeKind kind = themeKind(theme);
        return kind == ThemeKind::ClaudeDark || kind == ThemeKind::ClaudeLight;
    }

    inline bool isMcpTheme(const QString &theme) {
        const ThemeKind kind = themeKind(theme);
        return kind == ThemeKind::McpDark || kind == ThemeKind::McpLight;
    }

    inline bool isSolasTheme(const QString &theme) {
        return themeKind(theme) != ThemeKind::None;
    }

    inline bool themeIsDark(ThemeKind kind) {
        return kind == ThemeKind::ClaudeDark || kind == ThemeKind::McpDark;
    }

    inline bool themeIsDark(const QString &theme) {
        return themeIsDark(themeKind(theme));
    }

    inline bool claudeThemeIsDark(const QString &theme) {
        return themeKind(theme) == ThemeKind::ClaudeDark;
    }

    // config/solas.ini next to the executable (portable), else the per-user config dir.
    inline QSettings &settings() {
        static QSettings *s = [] {
            const QString appDir = QCoreApplication::applicationDirPath();
            QString path;
            if (QFileInfo(appDir).isWritable()) {
                QDir(appDir).mkpath(SLS("config"));
                path = QDir(appDir).filePath(SLS("config/solas.ini"));
            } else {
                const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
                QDir().mkpath(dir);
                path = QDir(dir).filePath(SLS("solas.ini"));
            }
            return new QSettings(path, QSettings::IniFormat);
        }();
        return *s;
    }

    struct Tokens {
        bool dark = true;
        bool mcp = false;
        QColor window, base, alt, raised, button, hover;
        QColor text, textStrong, muted, faint, disabled;
        QColor accent, accentHover, accentPress, onAccent;
        QColor border, borderSoft, accentSoft, accentStrong;
        QColor danger, warning, success, info;
        std::array<QColor, 5> series;

        // Island graphite & porcelain tokens (used by MCP App themes; mirrored from Claude tokens otherwise).
        QColor surface, panel, inset, elevated, controlPressed;
        QColor activeBg, selectionText;
        QColor hairline, panelBorder, borderStrong;
        QColor mcpAccent;
        QColor btnEmphasis, btnEmphasisHover, btnEmphasisPress, btnEmphasisBorder, btnEmphasisText;
        QColor focusRing;
        QColor scrollThumb, scrollThumbHover;
        QColor link;
        std::array<QColor, 3> workspaceStops;
        std::array<QColor, 3> islandEdge;
    };

    inline QColor mix(const QColor &a, const QColor &b, qreal f) {
        return QColor::fromRgbF(a.redF() + (b.redF() - a.redF()) * f,
                                a.greenF() + (b.greenF() - a.greenF()) * f,
                                a.blueF() + (b.blueF() - a.blueF()) * f);
    }

    inline Tokens makeTokens(bool dark) {
        Tokens t;
        t.dark = dark;
        if (dark) {
            t.window = QColor(0x21, 0x20, 0x1E);
            t.base = QColor(0x19, 0x18, 0x16);
            t.alt = QColor(0x1E, 0x1D, 0x1A);
            t.raised = QColor(0x2A, 0x29, 0x26);
            t.button = QColor(0x30, 0x2E, 0x2A);
            t.hover = QColor(0x39, 0x37, 0x32);
            t.text = QColor(0xEC, 0xE9, 0xE0);
            t.muted = QColor(0xB0, 0xAE, 0xA5);
            t.faint = QColor(0x87, 0x86, 0x7F);
            t.disabled = QColor(0x5E, 0x5D, 0x59);
            t.accent = QColor(0xD9, 0x77, 0x57);
            t.accentHover = QColor(0xE2, 0x88, 0x6B);
            t.accentPress = QColor(0xC9, 0x64, 0x42);
            t.border = QColor(236, 233, 224, 38);
            t.borderSoft = QColor(236, 233, 224, 22);
            t.accentSoft = QColor(217, 119, 87, 52);
            t.accentStrong = QColor(217, 119, 87, 110);
            t.danger = QColor(0xE5, 0x6B, 0x6B);
            t.warning = QColor(0xD9, 0xA4, 0x41);
            t.success = QColor(0x8F, 0xB3, 0x6B);
            t.info = QColor(0x6A, 0x9B, 0xCC);
            t.series = {QColor(0xD9, 0x77, 0x57), QColor(0x6A, 0x9B, 0xCC), QColor(0x8F, 0xB3, 0x6B),
                        QColor(0xD9, 0xA4, 0x41), QColor(0xB0, 0x8C, 0xD9)};
        } else {
            t.window = QColor(0xFA, 0xF9, 0xF5);
            t.base = QColor(0xFF, 0xFF, 0xFF);
            t.alt = QColor(0xF5, 0xF4, 0xEE);
            t.raised = QColor(0xFF, 0xFF, 0xFF);
            t.button = QColor(0xFF, 0xFF, 0xFF);
            t.hover = QColor(0xF0, 0xEE, 0xE6);
            t.text = QColor(0x14, 0x14, 0x13);
            t.muted = QColor(0x5E, 0x5D, 0x59);
            t.faint = QColor(0x87, 0x86, 0x7F);
            t.disabled = QColor(0xB0, 0xAE, 0xA5);
            t.accent = QColor(0xC9, 0x64, 0x42);
            t.accentHover = QColor(0xD9, 0x77, 0x57);
            t.accentPress = QColor(0xB0, 0x52, 0x33);
            t.border = QColor(20, 20, 19, 40);
            t.borderSoft = QColor(20, 20, 19, 20);
            t.accentSoft = QColor(201, 100, 66, 36);
            t.accentStrong = QColor(201, 100, 66, 90);
            t.danger = QColor(0xC2, 0x41, 0x41);
            t.warning = QColor(0xA8, 0x6E, 0x12);
            t.success = QColor(0x4F, 0x7A, 0x34);
            t.info = QColor(0x3B, 0x6E, 0xA5);
            t.series = {QColor(0xC9, 0x64, 0x42), QColor(0x3B, 0x6E, 0xA5), QColor(0x5E, 0x8A, 0x3E),
                        QColor(0xB8, 0x82, 0x1E), QColor(0x86, 0x5F, 0xB8)};
        }
        t.onAccent = QColor(Qt::white);
        t.mcp = false;
        t.textStrong = t.text;
        t.surface = t.window;
        t.panel = t.raised;
        t.inset = t.alt;
        t.elevated = t.raised;
        t.controlPressed = t.accentSoft;
        t.activeBg = t.accentSoft;
        t.selectionText = t.text;
        t.hairline = t.borderSoft;
        t.panelBorder = t.borderSoft;
        t.borderStrong = t.accentStrong;
        t.mcpAccent = t.dark ? t.accentHover : t.accent;
        t.btnEmphasis = t.accent;
        t.btnEmphasisHover = t.accentHover;
        t.btnEmphasisPress = t.accentPress;
        t.btnEmphasisBorder = t.accent;
        t.btnEmphasisText = t.onAccent;
        t.focusRing = t.accent;
        t.scrollThumb = t.border;
        t.scrollThumbHover = t.faint;
        t.link = t.dark ? t.accentHover : t.accent;
        t.workspaceStops = {t.window, t.window, t.window};
        t.islandEdge = {t.accent, t.accentHover, t.accentPress};
        return t;
    }

    // Island graphite & porcelain palette from MCP App (app/ui/tokens.py: DARK_TOKENS / LIGHT_TOKENS).
    inline Tokens makeMcpTokens(bool dark) {
        Tokens t;
        t.dark = dark;
        t.mcp = true;
        if (dark) {
            t.window = QColor(0x15, 0x16, 0x17);
            t.surface = QColor(0x11, 0x14, 0x1A);
            t.base = QColor(0x10, 0x13, 0x19);
            t.alt = QColor(0x15, 0x19, 0x22);
            t.inset = QColor(0x15, 0x19, 0x22);
            t.raised = QColor(0x19, 0x1B, 0x21);
            t.panel = QColor(0x19, 0x1B, 0x21);
            t.elevated = QColor(0x22, 0x26, 0x2F);
            t.button = QColor(0x2B, 0x30, 0x3A);
            t.hover = QColor(0x34, 0x3D, 0x4C);
            t.controlPressed = QColor(0x20, 0x26, 0x33);
            t.activeBg = QColor(0x26, 0x36, 0x4F);
            t.selectionText = QColor(0xF6, 0xF8, 0xFF);
            t.textStrong = QColor(0xF7, 0xF9, 0xFE);
            t.text = QColor(0xE3, 0xE8, 0xF0);
            t.muted = QColor(0xB1, 0xBC, 0xCF);
            t.faint = QColor(0xA3, 0xAE, 0xC2);
            t.disabled = QColor(0x93, 0x9D, 0xAE);
            t.hairline = QColor(0x28, 0x2D, 0x37);
            t.panelBorder = QColor(0x30, 0x34, 0x3F);
            t.borderSoft = QColor(0x28, 0x2D, 0x37);
            t.border = QColor(0x3D, 0x45, 0x52);
            t.borderStrong = QColor(0x58, 0x65, 0x77);
            t.mcpAccent = QColor(0xA9, 0xCA, 0xFC);
            t.accent = QColor(0x50, 0x69, 0x97);
            t.accentHover = QColor(0x48, 0x5F, 0x8D);
            t.accentPress = QColor(0x38, 0x4C, 0x72);
            t.accentSoft = QColor(0x1F, 0x2A, 0x3D);
            t.accentStrong = QColor(0x34, 0x49, 0x67);
            t.btnEmphasis = QColor(0x36, 0x46, 0x65);
            t.btnEmphasisHover = QColor(0x42, 0x57, 0x7D);
            t.btnEmphasisPress = QColor(0x27, 0x36, 0x52);
            t.btnEmphasisBorder = QColor(0x52, 0x6A, 0x91);
            t.btnEmphasisText = QColor(0xF7, 0xF9, 0xFE);
            t.focusRing = QColor(0xAB, 0xC0, 0xE4);
            t.scrollThumb = QColor(0x85, 0x95, 0xAE);
            t.scrollThumbHover = QColor(0xAA, 0xBB, 0xD2);
            t.link = QColor(0xAA, 0xCD, 0xFF);
            t.danger = QColor(0xF7, 0x9C, 0xA5);
            t.warning = QColor(0xFF, 0xC4, 0x6B);
            t.success = QColor(0x8B, 0xC6, 0xA7);
            t.info = QColor(0xAA, 0xCD, 0xFF);
            t.workspaceStops = {QColor(0x10, 0x1C, 0x28), QColor(0x0C, 0x0E, 0x13), QColor(0x1C, 0x17, 0x27)};
            t.islandEdge = {QColor(0x68, 0xBA, 0xFF), QColor(0x80, 0x99, 0xFF), QColor(0xAC, 0x87, 0xFF)};
            t.series = {QColor(0x68, 0xBA, 0xFF), QColor(0xAC, 0x87, 0xFF), QColor(0x8B, 0xC6, 0xA7),
                        QColor(0xFF, 0xC4, 0x6B), QColor(0xF7, 0x9C, 0xA5)};
        } else {
            t.window = QColor(0xF7, 0xF8, 0xF9);
            t.surface = QColor(0xF0, 0xF3, 0xF9);
            t.base = QColor(0xFF, 0xFF, 0xFF);
            t.alt = QColor(0xEF, 0xF3, 0xF9);
            t.inset = QColor(0xEF, 0xF3, 0xF9);
            t.raised = QColor(0xFB, 0xFC, 0xFE);
            t.panel = QColor(0xFB, 0xFC, 0xFE);
            t.elevated = QColor(0xFF, 0xFF, 0xFF);
            t.button = QColor(0xED, 0xF1, 0xF7);
            t.hover = QColor(0xE2, 0xEA, 0xF5);
            t.controlPressed = QColor(0xD4, 0xDF, 0xEE);
            t.activeBg = QColor(0xD9, 0xE5, 0xF8);
            t.selectionText = QColor(0x15, 0x29, 0x43);
            t.textStrong = QColor(0x14, 0x16, 0x1A);
            t.text = QColor(0x23, 0x2B, 0x38);
            t.muted = QColor(0x4C, 0x58, 0x6B);
            t.faint = QColor(0x51, 0x5F, 0x73);
            t.disabled = QColor(0x60, 0x6B, 0x7D);
            t.hairline = QColor(0xD8, 0xDF, 0xEA);
            t.panelBorder = QColor(0xD3, 0xDA, 0xE6);
            t.borderSoft = QColor(0xD8, 0xDF, 0xEA);
            t.border = QColor(0xCE, 0xD6, 0xE4);
            t.borderStrong = QColor(0x9E, 0xAF, 0xC4);
            t.mcpAccent = QColor(0x27, 0x58, 0x8D);
            t.accent = QColor(0x41, 0x5E, 0x89);
            t.accentHover = QColor(0x35, 0x57, 0x81);
            t.accentPress = QColor(0x2F, 0x46, 0x6A);
            t.accentSoft = QColor(0xE7, 0xEF, 0xFC);
            t.accentStrong = QColor(0xC5, 0xD6, 0xEE);
            t.btnEmphasis = QColor(0x26, 0x3A, 0x59);
            t.btnEmphasisHover = QColor(0x35, 0x4F, 0x77);
            t.btnEmphasisPress = QColor(0x19, 0x2A, 0x47);
            t.btnEmphasisBorder = QColor(0x26, 0x3A, 0x59);
            t.btnEmphasisText = QColor(0xFF, 0xFF, 0xFF);
            t.focusRing = QColor(0x58, 0x69, 0x83);
            t.scrollThumb = QColor(0x65, 0x73, 0x89);
            t.scrollThumbHover = QColor(0x48, 0x5A, 0x75);
            t.link = QColor(0x24, 0x55, 0x8C);
            t.danger = QColor(0xA5, 0x2B, 0x34);
            t.warning = QColor(0x82, 0x4D, 0x00);
            t.success = QColor(0x10, 0x63, 0x41);
            t.info = QColor(0x24, 0x55, 0x8C);
            t.workspaceStops = {QColor(0xD8, 0xED, 0xF9), QColor(0xF2, 0xF4, 0xF9), QColor(0xF7, 0xEB, 0xF6)};
            t.islandEdge = {QColor(0x14, 0x5B, 0x96), QColor(0x39, 0x4D, 0xA0), QColor(0x6B, 0x41, 0x9E)};
            t.series = {QColor(0x14, 0x5B, 0x96), QColor(0x6B, 0x41, 0x9E), QColor(0x10, 0x63, 0x41),
                        QColor(0x82, 0x4D, 0x00), QColor(0xA5, 0x2B, 0x34)};
        }
        t.onAccent = QColor(Qt::white);
        return t;
    }

    inline Tokens makeTokens(ThemeKind kind) {
        switch (kind) {
            case ThemeKind::McpDark: return makeMcpTokens(true);
            case ThemeKind::McpLight: return makeMcpTokens(false);
            case ThemeKind::ClaudeLight: return makeTokens(false);
            case ThemeKind::ClaudeDark:
            case ThemeKind::None:
                return makeTokens(true);
        }
        return makeTokens(true);
    }

    inline Tokens makeTokens(const QString &theme) {
        return makeTokens(themeKind(theme));
    }

    // Whether a Solas theme (Claude or MCP App) is the one on screen right now.
    inline bool active() {
        return isSolasTheme(themeManager()->current_theme);
    }

    inline Tokens current() {
        return makeTokens(themeManager()->current_theme);
    }

    inline QString css(const QColor &c) {
        if (c.alpha() == 255) return c.name(QColor::HexRgb);
        return SLS("rgba(%1, %2, %3, %4)").arg(c.red()).arg(c.green()).arg(c.blue()).arg(c.alpha());
    }

    inline QPalette makePalette(const Tokens &t) {
        if (t.mcp) {
            QPalette p;
            p.setColor(QPalette::Window, t.window);
            p.setColor(QPalette::WindowText, t.text);
            p.setColor(QPalette::Base, t.base);
            p.setColor(QPalette::AlternateBase, t.inset);
            p.setColor(QPalette::ToolTipBase, t.elevated);
            p.setColor(QPalette::ToolTipText, t.textStrong);
            p.setColor(QPalette::PlaceholderText, t.faint);
            p.setColor(QPalette::Text, t.text);
            p.setColor(QPalette::Button, t.button);
            p.setColor(QPalette::ButtonText, t.textStrong);
            p.setColor(QPalette::BrightText, QColor(Qt::white));
            p.setColor(QPalette::Link, t.link);
            p.setColor(QPalette::LinkVisited, t.accentPress);
            p.setColor(QPalette::Highlight, t.accent);
            p.setColor(QPalette::HighlightedText, t.onAccent);
#if QT_VERSION >= QT_VERSION_CHECK(6, 6, 0)
            p.setColor(QPalette::Accent, t.mcpAccent);
#endif
            p.setColor(QPalette::Light, t.borderStrong);
            p.setColor(QPalette::Midlight, t.hover);
            p.setColor(QPalette::Mid, t.border);
            p.setColor(QPalette::Dark, t.dark ? QColor(0x0C, 0x0E, 0x13) : t.borderStrong);
            p.setColor(QPalette::Shadow, QColor(0, 0, 0, t.dark ? 160 : 50));
            p.setColor(QPalette::Disabled, QPalette::WindowText, t.disabled);
            p.setColor(QPalette::Disabled, QPalette::Text, t.disabled);
            p.setColor(QPalette::Disabled, QPalette::ButtonText, t.disabled);
            p.setColor(QPalette::Disabled, QPalette::Highlight, t.hover);
            return p;
        }
        QPalette p;
        p.setColor(QPalette::Window, t.window);
        p.setColor(QPalette::WindowText, t.text);
        p.setColor(QPalette::Base, t.base);
        p.setColor(QPalette::AlternateBase, t.alt);
        p.setColor(QPalette::ToolTipBase, t.raised);
        p.setColor(QPalette::ToolTipText, t.text);
        p.setColor(QPalette::PlaceholderText, t.faint);
        p.setColor(QPalette::Text, t.text);
        p.setColor(QPalette::Button, t.button);
        p.setColor(QPalette::ButtonText, t.text);
        p.setColor(QPalette::BrightText, QColor(Qt::white));
        p.setColor(QPalette::Link, t.dark ? t.accentHover : t.accent);
        p.setColor(QPalette::LinkVisited, t.accentPress);
        p.setColor(QPalette::Highlight, t.accent);
        p.setColor(QPalette::HighlightedText, t.onAccent);
        p.setColor(QPalette::Light, t.hover);
        p.setColor(QPalette::Midlight, t.hover);
        p.setColor(QPalette::Mid, t.faint);
        p.setColor(QPalette::Dark, t.dark ? QColor(0x14, 0x13, 0x11) : t.faint);
        p.setColor(QPalette::Shadow, QColor(0, 0, 0, t.dark ? 160 : 60));
        p.setColor(QPalette::Disabled, QPalette::WindowText, t.disabled);
        p.setColor(QPalette::Disabled, QPalette::Text, t.disabled);
        p.setColor(QPalette::Disabled, QPalette::ButtonText, t.disabled);
        p.setColor(QPalette::Disabled, QPalette::Highlight, t.hover);
        return p;
    }

    inline QString mcpStyleSheet(const Tokens &t) {
        QString qss = SLS(R"QSS(
QMainWindow {
  background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 {ws0}, stop:0.55 {ws1}, stop:1 {ws2});
  color: {text}; }
QDialog, QMessageBox { background: {surface}; color: {text}; }
QWidget#centralwidget, QWidget#down_tab, QWidget#aaaaaaaaaaaaaaaaaa, QSplitter, QTabWidget { background: transparent; }
QWidget { color: {text}; selection-background-color: {accent}; selection-color: {onAccent}; }
QWidget:disabled { color: {disabled}; }
QToolTip { background: {elevated}; color: {textStrong}; border: 1px solid {borderStrong}; border-radius: 8px; padding: 4px 8px; }

QMenuBar { background: transparent; border-bottom: 1px solid {hairline}; }
QMenuBar::item { background: transparent; padding: 5px 10px; border-radius: 8px; color: {muted}; }
QMenuBar::item:selected { background: {activeBg}; color: {selectionText}; }
QMenu { background: {panel}; color: {textStrong}; border: 1px solid {panelBorder}; border-radius: 12px; padding: 5px; }
QMenu::item { padding: 6px 26px 6px 26px; border-radius: 8px; }
QMenu::item:selected { background: {activeBg}; color: {selectionText}; }
QMenu::item:disabled { color: {disabled}; }
QMenu::separator { height: 1px; background: {panelBorder}; margin: 5px 8px; }

QTabWidget::pane { background: {panel}; border: 1px solid {panelBorder}; border-radius: 12px; top: -1px; }
QTabBar { background: transparent; qproperty-drawBase: 0; }
QTabBar::tab {
  background: transparent; color: {muted}; border: none; border-bottom: 2px solid transparent;
  border-top-left-radius: 8px; border-top-right-radius: 8px;
  padding: 6px 14px; margin: 2px 4px 0px 0px; font-weight: 500; }
QTabBar::tab:hover { background: {button}; color: {textStrong}; }
QTabBar::tab:selected {
  color: {textStrong}; font-weight: 600;
  border-bottom: 2px solid qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 {edge0}, stop:0.52 {edge1}, stop:1 {edge2}); }
QTabBar::tab:selected:focus { color: {textStrong}; border-bottom: 2px solid {focusRing}; }

QTextBrowser#data_view { background: transparent; border: none; padding: 0px; }
QTextBrowser#masterLogBrowser { background: {base}; color: {text}; border: none; border-radius: 10px; padding: 6px; }
#profilesTableView, #connections { border: none; }

QTableView, QTreeView, QListView, QTableWidget, QTreeWidget, QListWidget {
  background: {panel}; alternate-background-color: {inset}; border: 1px solid {panelBorder}; border-radius: 12px;
  gridline-color: {hairline}; outline: none; }
QTableView::item:hover, QTreeView::item:hover, QListView::item:hover { background: {button}; }
QTableView::item:selected, QTreeView::item:selected, QListView::item:selected { background: {activeBg}; color: {selectionText}; }
QHeaderView { background: transparent; border: none; }
QHeaderView::section {
  background: {inset}; color: {muted}; font-weight: 600; padding: 6px 10px;
  border: none; border-bottom: 1px solid {border}; }
QHeaderView::section:hover { color: {textStrong}; }
QTableCornerButton::section { background: {inset}; border: none; }

QPushButton {
  background: {button}; color: {textStrong}; border: 1px solid {border}; border-radius: 10px;
  padding: 5px 14px; min-height: 18px; font-weight: 500; }
QPushButton:hover { background: {hover}; border-color: {borderStrong}; }
QPushButton:pressed { background: {controlPressed}; border-color: {borderStrong}; }
QPushButton:checked { background: {activeBg}; border-color: {borderStrong}; color: {selectionText}; }
QPushButton:focus { border: 2px solid {focusRing}; padding: 4px 13px; }
QPushButton:default {
  background: {btnEmphasis}; border-color: {btnEmphasisBorder}; color: {btnEmphasisText}; font-weight: 600; }
QPushButton:default:hover { background: {btnEmphasisHover}; border-color: {borderStrong}; }
QPushButton:default:pressed { background: {btnEmphasisPress}; border-color: {btnEmphasisBorder}; }
QPushButton:disabled { background: {surface}; color: {disabled}; border-color: {hairline}; }
QToolButton { background: transparent; border: 1px solid transparent; border-radius: 10px; padding: 4px 6px; color: {textStrong}; }
QToolButton:hover { background: {hover}; border-color: {border}; }
QToolButton:pressed, QToolButton:checked { background: {activeBg}; border-color: {borderStrong}; color: {selectionText}; }
QToolButton:focus { border: 2px solid {focusRing}; padding: 3px 5px; }

QLineEdit, QPlainTextEdit, QTextEdit, QSpinBox, QDoubleSpinBox, QComboBox {
  background: {base}; color: {textStrong}; border: 1px solid {border}; border-radius: 10px; padding: 4px 9px;
  selection-background-color: {accent}; selection-color: {onAccent}; }
QLineEdit:hover, QPlainTextEdit:hover, QTextEdit:hover, QSpinBox:hover, QDoubleSpinBox:hover, QComboBox:hover { border-color: {borderStrong}; }
QLineEdit:focus, QPlainTextEdit:focus, QTextEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus, QComboBox:on {
  border: 2px solid {focusRing}; padding: 3px 8px; }
QLineEdit:read-only, QPlainTextEdit[readOnly="true"], QTextEdit[readOnly="true"] { color: {muted}; }
QLineEdit:disabled, QPlainTextEdit:disabled, QTextEdit:disabled, QSpinBox:disabled, QDoubleSpinBox:disabled, QComboBox:disabled {
  background: {surface}; color: {disabled}; border-color: {hairline}; }
QComboBox::drop-down { border: none; width: 22px; }
QComboBox QAbstractItemView {
  background: {elevated}; color: {textStrong}; border: 1px solid {borderStrong}; border-radius: 10px; padding: 4px;
  selection-background-color: {activeBg}; selection-color: {selectionText}; outline: none; }

QCheckBox, QRadioButton { spacing: 7px; color: {text}; }

QScrollBar:vertical { background: transparent; width: 14px; margin: 2px 0px; }
QScrollBar::handle:vertical { background: {scrollThumb}; border: none; margin: 3px; border-radius: 4px; min-height: 30px; }
QScrollBar::handle:vertical:hover, QScrollBar::handle:vertical:pressed { background: {scrollThumbHover}; }
QScrollBar:horizontal { background: transparent; height: 14px; margin: 0px 2px; }
QScrollBar::handle:horizontal { background: {scrollThumb}; border: none; margin: 3px; border-radius: 4px; min-width: 30px; }
QScrollBar::handle:horizontal:hover, QScrollBar::handle:horizontal:pressed { background: {scrollThumbHover}; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }

QSplitter::handle { background: transparent; }
QSplitter::handle:hover { background: {borderStrong}; }
QGroupBox { background: {panel}; border: 1px solid {panelBorder}; border-radius: 12px; margin-top: 14px; padding: 10px; }
QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 5px; color: {muted}; font-weight: 600; }
QProgressBar { background: {base}; border: 1px solid {border}; border-radius: 5px; text-align: center; }
QProgressBar::chunk {
  background: qlineargradient(x1:0, y1:0, x2:1, y2:0, stop:0 {edge0}, stop:0.52 {edge1}, stop:1 {edge2});
  border-radius: 4px; }
QStatusBar { background: transparent; color: {muted}; }
QFrame#solasCard { background: {panel}; border: 1px solid {panelBorder}; border-radius: 14px; }
)QSS");
        const QList<QPair<QString, QColor>> vars = {
            {SLS("ws0"), t.workspaceStops[0]}, {SLS("ws1"), t.workspaceStops[1]}, {SLS("ws2"), t.workspaceStops[2]},
            {SLS("edge0"), t.islandEdge[0]}, {SLS("edge1"), t.islandEdge[1]}, {SLS("edge2"), t.islandEdge[2]},
            {SLS("surface"), t.surface}, {SLS("base"), t.base}, {SLS("inset"), t.inset}, {SLS("panel"), t.panel},
            {SLS("elevated"), t.elevated}, {SLS("button"), t.button}, {SLS("hover"), t.hover},
            {SLS("controlPressed"), t.controlPressed}, {SLS("activeBg"), t.activeBg}, {SLS("selectionText"), t.selectionText},
            {SLS("textStrong"), t.textStrong}, {SLS("text"), t.text}, {SLS("muted"), t.muted}, {SLS("disabled"), t.disabled},
            {SLS("hairline"), t.hairline}, {SLS("panelBorder"), t.panelBorder}, {SLS("border"), t.border},
            {SLS("borderStrong"), t.borderStrong}, {SLS("accent"), t.accent}, {SLS("onAccent"), t.onAccent},
            {SLS("btnEmphasisHover"), t.btnEmphasisHover}, {SLS("btnEmphasisPress"), t.btnEmphasisPress},
            {SLS("btnEmphasisBorder"), t.btnEmphasisBorder}, {SLS("btnEmphasisText"), t.btnEmphasisText},
            {SLS("btnEmphasis"), t.btnEmphasis}, {SLS("focusRing"), t.focusRing},
            {SLS("scrollThumbHover"), t.scrollThumbHover}, {SLS("scrollThumb"), t.scrollThumb},
        };
        for (const auto &v : vars) qss.replace(SLS("{") + v.first + SLS("}"), css(v.second));
        return qss;
    }

    inline QString styleSheet(const Tokens &t) {
        if (t.mcp) return mcpStyleSheet(t);
        QString qss = SLS(R"QSS(
QMainWindow, QDialog { background: {window}; color: {text}; }
QWidget { color: {text}; selection-background-color: {accent}; selection-color: {onAccent}; }
QWidget:disabled { color: {disabled}; }
QToolTip { background: {raised}; color: {text}; border: 1px solid {accentStrong}; border-radius: 8px; padding: 5px 9px; }

QMenuBar { background: {window}; border-bottom: 1px solid {borderSoft}; }
QMenuBar::item { background: transparent; padding: 5px 10px; border-radius: 6px; }
QMenuBar::item:selected { background: {accentSoft}; }
QMenu { background: {raised}; border: 1px solid {border}; border-radius: 10px; padding: 6px; }
QMenu::item { padding: 6px 26px 6px 26px; border-radius: 6px; }
QMenu::item:selected { background: {accentSoft}; color: {text}; }
QMenu::item:disabled { color: {disabled}; }
QMenu::separator { height: 1px; background: {borderSoft}; margin: 5px 8px; }

QTabWidget::pane { background: {raised}; border: 1px solid {borderSoft}; border-radius: 10px; top: -1px; }
QTabBar { background: transparent; }
QTabBar::tab { background: transparent; color: {muted}; border: 1px solid transparent; border-radius: 8px; padding: 5px 14px; margin: 2px 3px 4px 0px; }
QTabBar::tab:hover { background: {hover}; color: {text}; }
QTabBar::tab:selected { background: {accentSoft}; color: {text}; border-color: {accentStrong}; }

QTableView, QTreeView, QListView, QTableWidget, QTreeWidget, QListWidget {
  background: {base}; alternate-background-color: {alt}; border: 1px solid {borderSoft}; border-radius: 10px;
  gridline-color: {borderSoft}; outline: none; }
QTableView::item:hover, QTreeView::item:hover, QListView::item:hover { background: {hover}; }
QTableView::item:selected, QTreeView::item:selected, QListView::item:selected { background: {accentSoft}; color: {text}; }
QHeaderView { background: transparent; border: none; }
QHeaderView::section { background: {window}; color: {muted}; font-weight: 600; padding: 6px 10px; border: none; border-bottom: 1px solid {borderSoft}; }
QHeaderView::section:hover { color: {text}; }
QTableCornerButton::section { background: {window}; border: none; }

QPushButton { background: {button}; color: {text}; border: 1px solid {border}; border-radius: 8px; padding: 5px 14px; min-height: 18px; }
QPushButton:hover { background: {hover}; border-color: {accentStrong}; }
QPushButton:pressed { background: {accentSoft}; border-color: {accent}; }
QPushButton:checked { background: {accentSoft}; border-color: {accent}; }
QPushButton:default { background: {accent}; border-color: {accent}; color: {onAccent}; font-weight: 600; }
QPushButton:default:hover { background: {accentHover}; border-color: {accentHover}; }
QPushButton:default:pressed { background: {accentPress}; }
QPushButton:disabled { background: {alt}; color: {disabled}; border-color: {borderSoft}; }
QToolButton { background: transparent; border: 1px solid transparent; border-radius: 8px; padding: 4px 6px; }
QToolButton:hover { background: {hover}; border-color: {border}; }
QToolButton:pressed, QToolButton:checked { background: {accentSoft}; border-color: {accentStrong}; }

QLineEdit, QPlainTextEdit, QTextEdit, QSpinBox, QDoubleSpinBox, QComboBox {
  background: {base}; color: {text}; border: 1px solid {border}; border-radius: 8px; padding: 4px 8px;
  selection-background-color: {accent}; selection-color: {onAccent}; }
QLineEdit:hover, QPlainTextEdit:hover, QTextEdit:hover, QSpinBox:hover, QDoubleSpinBox:hover, QComboBox:hover { border-color: {accentStrong}; }
QLineEdit:focus, QPlainTextEdit:focus, QTextEdit:focus, QSpinBox:focus, QDoubleSpinBox:focus, QComboBox:focus { border-color: {accent}; }
QComboBox::drop-down { border: none; width: 22px; }
QComboBox QAbstractItemView { background: {raised}; border: 1px solid {border}; border-radius: 8px; padding: 4px;
  selection-background-color: {accentSoft}; selection-color: {text}; outline: none; }

QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar::handle:vertical { background: {border}; border-radius: 3px; min-height: 28px; }
QScrollBar::handle:vertical:hover { background: {faint}; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle:horizontal { background: {border}; border-radius: 3px; min-width: 28px; }
QScrollBar::handle:horizontal:hover { background: {faint}; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0px; height: 0px; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }

QSplitter::handle { background: transparent; }
QSplitter::handle:hover { background: {accentSoft}; }
QGroupBox { border: 1px solid {borderSoft}; border-radius: 10px; margin-top: 14px; padding: 8px; }
QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; color: {muted}; }
QProgressBar { background: {alt}; border: none; border-radius: 4px; text-align: center; }
QProgressBar::chunk { background: {accent}; border-radius: 4px; }
QStatusBar { background: {window}; color: {muted}; }
QFrame#solasCard { background: {raised}; border: 1px solid {borderSoft}; border-radius: 12px; }
)QSS");
        const QList<QPair<QString, QColor>> vars = {
            {SLS("window"), t.window}, {SLS("base"), t.base}, {SLS("alt"), t.alt}, {SLS("raised"), t.raised},
            {SLS("button"), t.button}, {SLS("hover"), t.hover}, {SLS("text"), t.text}, {SLS("muted"), t.muted},
            {SLS("faint"), t.faint}, {SLS("disabled"), t.disabled}, {SLS("accentHover"), t.accentHover},
            {SLS("accentPress"), t.accentPress}, {SLS("accentSoft"), t.accentSoft}, {SLS("accentStrong"), t.accentStrong},
            {SLS("accent"), t.accent}, {SLS("onAccent"), t.onAccent}, {SLS("borderSoft"), t.borderSoft}, {SLS("border"), t.border},
        };
        for (const auto &v : vars) qss.replace(SLS("{") + v.first + SLS("}"), css(v.second));
        return qss;
    }

    inline QColor dangerColor() {
        if (active()) return current().danger;
        const QColor c = themeManager()->tokens.danger;
        return c.isValid() ? c : QColor(0xD0, 0x45, 0x45);
    }

    inline QColor warningColor() {
        if (active()) return current().warning;
        const QColor c = themeManager()->tokens.warning;
        return c.isValid() ? c : QColor(0xC0, 0x80, 0x20);
    }

    inline QColor successColor() {
        if (active()) return current().success;
        const QColor c = themeManager()->tokens.success;
        return c.isValid() ? c : QColor(0x4F, 0x8A, 0x3E);
    }

    inline QColor seriesColor(int i) {
        if (active()) return current().series[size_t(i) % 5];
        const QColor c = themeManager()->tokens.chartSeries[size_t(i) % 5];
        if (c.isValid()) return c;
        static const QColor fallback[5] = {QColor(0xD9, 0x77, 0x57), QColor(0x6A, 0x9B, 0xCC), QColor(0x8F, 0xB3, 0x6B),
                                           QColor(0xD9, 0xA4, 0x41), QColor(0xB0, 0x8C, 0xD9)};
        return fallback[i % 5];
    }

    // Throne's own widgets (proxy list, charts, log) read these instead of the palette.
    // Called by ThemeManager::ApplyTheme() after resolveTokens(), so a Solas theme keeps its own colours.
    inline void fillThemeTokens(ThemeTokens &tk, const Tokens &t) {
        if (t.mcp) {
            tk.surface = t.base;
            tk.onSurface = t.text;
            tk.accent = t.mcpAccent;
            tk.muted = t.muted;
            tk.tag = t.islandEdge[2];
            tk.danger = t.danger;
            tk.warning = t.warning;
            tk.success = t.success;
            tk.info = t.info;
            tk.chartSeries = t.series;
            tk.chartContext = t.faint;
            tk.runningRow = t.accentSoft;
            tk.onRunningRow = t.textStrong;
            tk.runningMark = t.accent;
            tk.onRunningMark = t.onAccent;
            tk.pinnedRow = t.success;
            tk.pinnedRow.setAlphaF(0.14f);
            return;
        }
        tk.surface = t.base;
        tk.onSurface = t.text;
        tk.accent = t.accent;
        tk.muted = t.faint;
        tk.tag = t.info;
        tk.danger = t.danger;
        tk.warning = t.warning;
        tk.success = t.success;
        tk.info = t.info;
        tk.chartSeries = t.series;
        tk.chartContext = t.faint;
        tk.runningRow = mix(t.base, t.accent, t.dark ? 0.22 : 0.14);
        tk.onRunningRow = t.text;
        tk.runningMark = t.accent;
        tk.onRunningMark = t.onAccent;
        tk.pinnedRow = t.success;
        tk.pinnedRow.setAlphaF(0.14f);
    }

} // namespace Solas
