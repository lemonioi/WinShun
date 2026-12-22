// SettingsEditor's 壁纸: the picture behind the launcher and how strongly it
// shows (Settings::wallpaperPath, Main.qml), applied live while it is chosen.
#include "SettingsEditor.h"

#include "SystemTheme.h"
#include "platform/Shell.h"

#include <QDir>

#include <algorithm>

using namespace Qt::StringLiterals;

namespace ws {

void SettingsEditor::setWallpaperPath(const QString& path)
{
    const QString trimmed = path.trimmed();
    if (m_settings.wallpaperPath == trimmed)
        return;
    m_settings.wallpaperPath = trimmed;
    // Live at once, not on the next start: the launcher follows SystemTheme,
    // and App's applyAppearance diff may see nothing to change (the opacity
    // preview already moved SystemTheme), so apply here as the preview does.
    SystemTheme::setWallpaper(m_settings.wallpaperPath, m_settings.wallpaperOpacity);
    commit();
}

void SettingsEditor::setWallpaperOpacity(int value)
{
    value = std::clamp(value, 0, 100);
    if (m_settings.wallpaperOpacity == value)
        return;
    m_settings.wallpaperOpacity = value;
    SystemTheme::setWallpaper(m_settings.wallpaperPath, m_settings.wallpaperOpacity); // live, as above
    commit();
}

bool SettingsEditor::pickWallpaper()
{
    const HWND owner = m_window ? reinterpret_cast<HWND>(m_window->winId()) : nullptr;
    const QString path = shell::pickFile(owner, tr("选择壁纸图片"),
        {{tr("图片"), u"*.png;*.jpg;*.jpeg;*.bmp;*.gif"_s}, {tr("所有文件"), u"*.*"_s}});
    if (path.isEmpty())
        return false;
    setWallpaperPath(QDir::toNativeSeparators(path));
    return true;
}

void SettingsEditor::previewWallpaperOpacity(int value)
{
    SystemTheme::setWallpaper(m_settings.wallpaperPath, value);
}

} // namespace ws
