# Переход на Nemi

Начиная с 6.0 движок называется **Nemi**. Прежние имена: AIVERSE (до 6.0) и RTSEngine (до AIVERSE,
см. [aiverse-migration.md](aiverse-migration.md)).

## Что изменилось

| Раньше | Теперь |
|---|---|
| C++ `aiverse::` | `nemi::` |
| CMake `AIVERSE::`, `aiverse_*`, `project(AIVERSE)` | `NEMI::`, `nemi_*`, `project(NEMI)` (на Mac `NEMI.xcodeproj`) |
| макросы, опции CMake и переменные окружения `AIVERSE_*` | `NEMI_*` |
| includes `aiverselib/` | `nemilib/` |
| `aiversebuild`, `aiversemcp`, `aiverseunpack` | `nemibuild`, `nemimcp`, `nemiunpack` |
| `AiverseGame`, `AiverseEditor`, `AiverseStudio` | `NemiGame`, `NemiEditor`, `NemiStudio` |
| Java и Objective-C `AiversePlugin`, `AiverseActivity` | `NemiPlugin`, `NemiActivity` |
| `com.aiverse.platform`, `com.aiverse.plugins`, `com.aiverse.editor`, `com.aiverse.studio` | `software.nemi.*` |
| глобальный объект JavaScript `AIVERSE` | `NEMI` |
| навыки `aiverse-*` | `nemi-*` |
| файл проекта `<Название>.aiverse` | `<Название>.nemi` |
| данные пользователя `~/.aiverse`, `%LOCALAPPDATA%\AIVERSE` | `~/.nemi`, `%LOCALAPPDATA%\Nemi` |
| архивы `AIVERSE-<версия>-…`, корень `AIVERSE/` | `Nemi-<версия>-…`, корень `Nemi/` |

## Что нужно сделать

- Собирайте в новом дереве CMake: старые значения cache называются `AIVERSE_*` и больше не читаются.
- Переменные окружения `AIVERSE_*` не читаются. Переименуйте их в своих скриптах и настройках CI.
- В настройках MCP-клиентов замените путь на `nemimcp`.
- Код игр (C++, CMake, Java) переводит миграция проекта: шаг `engine-name` в `tools/migrate`.
  Он меняет имена движка и не трогает сохранённые идентификаторы.
- Пакеты каталога с нативным кодом или плагинами нужно выпустить заново для 6.0.
- Раскладка окон Studio и список последних настроек начинаются заново: у приложения новый идентификатор.

## Что продолжает работать

- Файлы проектов `.aiverse` и `.rtsproj` открываются, перезаписываются на месте и не переименовываются.
- Подпапка `~/.aiverse` (шаблоны, инструменты, пакеты) используется, пока такой же нет в `~/.nemi`.
- Публикатор читает архивы с именами `AIVERSE-…` и `RTS-…`. Поле `rtsmcp` в `index.json` сохранено.

## Что осталось со старым именем намеренно

Эти строки записаны в чужих данных или опубликованы, поэтому их замена сломала бы игры и ссылки:

- идентификаторы существующих игр (`com.aiverse.<игра>`): по ним устройство хранит сохранения;
- компоненты сохранений и ресурсов `aiverse.<имя>`, ключи JSON `aiverseMacro`, `aiverseLods`, `aiverseSubsurface`,
  `aiverseSurfaceProxy`, `aiverseRelay`, `aiverseGrant`;
- метки форматов, протоколов и хешей вида `aiverse-…-v1`;
- `aiverse.package.json`, `aiverse.lock`, `.aiverse-package`, `.aiverse-cache`;
- точки входа установленных плагинов Studio (`aiverseStudioV1` и другие) и `aiverse_native_module_abi_v1`;
- адреса репозиториев, каталог AIVERSE-PACKAGES, пакет npm `aiverse-play`, метка сборочной машины и переменные
  репозитория `vars.AIVERSE_*`;
- шрифты «AIVERSE Display» и «AIVERSE Mono», логотип и брендбук: их нужно нарисовать заново;
- история: devlog, отчёты и записи о выпусках до 6.0.

## Переезд на Fledge

В 6.0 войдёт и полный переезд на язык Fledge. Он ещё в тестах, и в этой ветке его нет. Порядок такой:

1. Переезд вливается в основу 6.0 со старыми именами или с новыми: скрипт не трогает то, что уже переименовано.
2. Скрипт переименования запускается на этой основе заново. Файлы `.fdg` он обрабатывает как остальной текст.
3. Затем переносятся ручные правки. Имена, которые Fledge записывает в сохранения, пакеты или контрольные суммы,
   нужно до запуска добавить в список исключений `KEEP`.

Если в репозиторий попадут исходники самого Fledge, их папку нужно исключить: язык живёт отдельным проектом,
и его тесты ссылаются на AIVERSE по путям.

## Повторное применение

`tools/rename/nemi_rename.py` переименовывает дерево целиком, порядок повтора на новой основе описан в начале файла.
Делать это лучше одним последним шагом, когда 5.2.0 и остальные изменения 6.0 уже в общей ветке.
`python3 tools/rename/nemi_rename.py --check` показывает старые имена, которых нет в списке исключений.
