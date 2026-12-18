# Throne — Solas Edition

Ветка `dev` поверх тега `1.4.7` из [throneproj/Throne](https://github.com/throneproj/Throne) (`upstream`). Каждое изменение — отдельный коммит поверх настоящей истории upstream.

Посмотреть отличия от оригинала:

```powershell
git diff 1.4.7...HEAD --stat
git log --oneline 1.4.7..HEAD
```

## Что добавлено

| Что | Где в интерфейсе | Файл |
|---|---|---|
| Темы **Claude Dark / Claude Light** и **MCP App Dark / MCP App Light** (Island graphite & porcelain из [SolasFor/MCP-app](https://github.com/SolasFor/MCP-app)) | Настройки → Основные настройки → Внешний вид → **Тема** | `include/ui/solas/SolasTheme.hpp` |
| **Быстрые правила** (`domain:`, `suffix:`, `processName:`), списки правил с правкой, импорт и экспорт профиля маршрутизации | `Ctrl+R` или меню маршрутизации → **Быстрые правила…** | `include/ui/solas/QuickRules.hpp` |
| Вкладка **Правила** в нижней панели: списки «Процессы» и «Домены», выбор из запущенных программ, поиск, массовое направление, кнопка **Сохранить** (`Ctrl+S`) с перезагрузкой прокси | Нижняя панель → **Правила** | `include/ui/solas/RuleEditor.hpp` |
| Скрипт сборки Windows x64 и CI workflow (Qt `6.12.1`, Go `1.27.5`, `windows-2022`, встроенные `rule-sets`) | GitHub Actions → **Windows build** / локальный запуск | `packaging/build.ps1`, `.github/workflows/build.yml` |

Весь новый C++-код — header-only файлы без `Q_OBJECT`. `CMakeLists.txt`, `.ui` и `.qrc` не изменены. В оригинальных файлах всего два небольших хука:

- `src/ui/mainWindow/mainwindow_icons.cpp` — подключение `SolasThemeListFiller`, `Ctrl+R` и вкладки «Правила».
- `src/ui/setting/ThemeManager.cpp` — вызов `Solas::*` для тем `Claude Dark`, `Claude Light`, `MCP App Dark`, `MCP App Light` (с сохранением `resolveRowText(...)` и `m_paneCornerRadius` из `1.4.7`).

## Сборка Windows portable и установщика

- **GitHub Actions:** Actions → **Windows build** → Run workflow → ветка `dev`, `version` — например `1.4.7-solas.1`. Если отметить `publish`, создастся релиз `v<version>`, иначе файлы попадут в артефакты запуска.
- **Локально на Windows:** `powershell -ExecutionPolicy Bypass -File packaging\build.ps1` (с `-SkipInstaller` соберёт только portable zip).

## Обновление с upstream

Старая ветка до переноса на историю `throneproj/Throne` сохранена в `archive/pre-upstream-rebase`.

```powershell
git fetch upstream --tags
git rebase <новый-тег>   # например, 1.4.8 (или upstream/dev)
git push --force-with-lease origin dev
```

При конфликте в `src/ui/setting/ThemeManager.cpp` сохраните вызов `Solas::*` и строку `resolveRowText(...)` из upstream. Файлы в `include/ui/solas/` и `packaging/build.ps1` конфликтов с upstream не дают.
