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
| логотип, заставка, брендбук `AIVERSE-EN.pdf`, `AIVERSE-RU.pdf`, `AIVERSE.zip` | `NEMI-EN.pdf`, `NEMI-RU.pdf`, `NEMI.zip`; знак прежний |
| шрифты AIVERSE Display и AIVERSE Mono, файлы `aiverse_*` | Nemi Display и Nemi Mono, файлы `nemi_*`; рисунок букв прежний |

## Что нужно сделать

- Собирайте в новом дереве CMake: старые значения cache называются `AIVERSE_*` и больше не читаются.
- Переменные окружения `AIVERSE_*` не читаются. Переименуйте их в своих скриптах и настройках CI.
- В настройках MCP-клиентов замените путь на `nemimcp`.
- Код игр (C++, CMake, Java) переводит миграция проекта: шаг `engine-name` в `tools/migrate`.
  Он меняет имена движка и не трогает сохранённые идентификаторы.
- Пакеты каталога с нативным кодом или плагинами нужно выпустить заново для 6.0.
- Облачная сборка: запустите `cloud_build_setup` (Studio → Cloud build) и удалите старый `.github/workflows/aiverse-build.yml`.
- Если игра использует фирменный шрифт, замените файлы `aiverse_*` на `nemi_*` и имя семейства в стилях.
- Раскладка окон Studio и список последних настроек начинаются заново: у приложения новый идентификатор.

## Что продолжает работать

- Файлы проектов `.aiverse` и `.rtsproj` открываются, перезаписываются на месте и не переименовываются.
- Подпапка `~/.aiverse` (шаблоны, инструменты, пакеты) используется, пока такой же нет в `~/.nemi`.
- Прежние адреса брендбука, архива и шрифтов на сайте отдают новые файлы.
- Публикатор читает архивы с именами `AIVERSE-…` и `RTS-…`. Поле `rtsmcp` в `index.json` сохранено.

## Что осталось со старым именем намеренно

Эти строки записаны в чужих данных или опубликованы, поэтому их замена сломала бы игры и ссылки:

- идентификаторы существующих игр (`com.aiverse.<игра>`): по ним устройство хранит сохранения;
- компоненты сохранений и ресурсов `aiverse.<имя>`, ключи JSON `aiverseMacro`, `aiverseLods`, `aiverseSubsurface`,
  `aiverseSurfaceProxy`, `aiverseRelay`, `aiverseGrant`;
- свойства материалов glTF в `extras` (`aiverseMacroParticleMix`, `aiverseShadowDiffusion`, `aiverseThinTransmission`,
  `aiverseBlend`, `aiverseEye`), заголовок `X-Aiverse-Telemetry-Key` и прогресс игр-страниц в браузере;
- метки форматов, протоколов и хешей вида `aiverse-…-v1`;
- `aiverse.package.json`, `aiverse.lock`, `.aiverse-package`, `.aiverse-cache`;
- точки входа установленных плагинов Studio (`aiverseStudioV1` и другие) и `aiverse_native_module_abi_v1`;
- адрес репозитория до выхода 6.0 (ниже), каталог AIVERSE-PACKAGES, пакет npm `aiverse-play`, метка сборочной машины и переменные
  репозитория `vars.AIVERSE_*`;
- история: devlog, отчёты и записи о выпусках до 6.0.

## Как перевести ветку со старыми именами

Так переводится любая ветка, начатая до 6.0. Перед этим влейте в неё 5.2.0 (тег `v5.2.0`) и разрешите конфликты
со старыми именами. Дальше, в чистой рабочей копии ветки:

```sh
git fetch origin
mkdir -p tools/rename
git show origin/6.0.0:tools/rename/nemi_rename.py > tools/rename/nemi_rename.py
git add -A && python3 tools/rename/nemi_rename.py
git add -A && git commit -m "Rename to Nemi"
git merge -s ours --no-edit 0801febc7   # переименованная 5.2.0: становится общей основой
git merge origin/6.0.0                  # остаются только настоящие пересечения правок
python3 tools/rename/nemi_rename.py --check
```

Без шага `-s ours` Git сравнивает обе стороны со старыми именами и показывает десятки ложных конфликтов.
Поэтому коммит `0801febc7` должен остаться в истории 6.0.0: её нельзя переписывать или сжимать в один коммит.
Выпущенная 5.2.0 уже в 6.0.0. Более поздние правки main переводятся этим же способом.

## Переезд на Fledge

Переезд на язык Fledge идёт в самой ветке 6.0.0, где имена уже новые, и повторять переименование для него не нужно.
Наработки, начатые на старых именах, переводятся способом выше: файлы `.fdg` скрипт обрабатывает как остальной текст.
Имена, которые Fledge записывает в сохранения, пакеты или контрольные суммы, нужно до запуска добавить в список
исключений `KEEP`. Исходники самого Fledge, если они появятся в репозитории, переименовывать не нужно.

## Новый адрес репозитория

Репозиторий на GitHub переименовывает владелец в день выхода 6.0. До этого адрес в файлах не меняется.
Порядок:

1. Дождаться конца всех сборок и публикаций: задание, начатое до переименования, может не найти репозиторий.
2. Переименовать репозиторий в настройках GitHub. Новый репозиторий с прежним именем не создавать: он отключит переадресацию.
3. В ветке 6.0.0 выполнить `python3 tools/rename/repo_address.py <владелец>/<новое имя>`, затем
   `python3 tools/skills/catalog.py generate`, закоммитить и отправить.
4. Прогнать полный CI. Собственный Mac один раз соберёт всё заново: его рабочая папка названа по репозиторию.
5. Выпустить 6.0.0 и сразу опубликовать сайт: его страницы читают ленту по адресу репозитория.
6. У себя: `git remote set-url origin https://github.com/<владелец>/<новое имя>.git`.

[GitHub переадресует](https://docs.github.com/en/repositories/creating-and-managing-repositories/renaming-a-repository)
страницы, релизы, `git clone`, `fetch` и `push`. Не переадресуются:

- вызов `uses: chromealex/AIVERSE/…`: облачная сборка игр на 5.x остановится, пока в их файле
  `.github/workflows/aiverse-build.yml` не заменят адрес;
- `chromealex.github.io/AIVERSE/…`: сайт работает на nemi.software, но старые ссылки на github.io перестанут открываться.

## Проверка имён

`python3 tools/rename/nemi_rename.py --check` показывает старые имена, которых нет в списке исключений.
