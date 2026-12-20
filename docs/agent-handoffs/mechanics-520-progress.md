# Игровые механики 5.2.0 · 20 декабря 2026

В работе 9 из 11 механик. Для семи опубликованы проверенные этапы в отдельных ветках. RESONANCE и PARALLAX перешли к первому этапу. UMBRA и FOLD остаются в очереди. [TRANSMUTE](../gameplay/transmute.md) относится к 5.1.0.

Ветка `feature/aiv520_progress` основана на `origin/5.2.0` [eef0da6d26](https://github.com/chromealex/AIVERSE/commit/eef0da6d26a079655aa55a40acb3ca79723c0ee7). В коммите [977e9fdfb3](https://github.com/chromealex/AIVERSE/commit/977e9fdfb360faf0468c99154b9cf492c9b6728f) обновлены только статусы в `docs/devlog/systems.json` и `docs/devlog/live/site.json`. Код механик остаётся в рабочих ветках. [План реализации и приёмки](../gameplay/mechanics-5.2.md).

## Проверенные этапы

Ссылки на код и отчёты закреплены за конкретными коммитами. В столбце проверок приведены результаты из отчётов исполнителей на Mac. Общая сборка этих веток ещё не проверена.

| Ветка | Код | Отчёт | Что проверили | Следующий шаг |
|---|---|---|---|---|
| `feature/aiv520_chronos` | [079bbbb293](https://github.com/chromealex/AIVERSE/commit/079bbbb2933eea50ca5bee20b825fc7f1d03ee73) | [9e8e8f28d1](https://github.com/chromealex/AIVERSE/blob/9e8e8f28d117931b7841bd163467548bb7798a36/docs/agent-handoffs/chronos-doubles-initial.md) | CTest 2/2. Двойники повторяют разрешённые действия, отпускают рычаги и проходят повтор после отката и загрузки. | Добавить непрерывное движение, второй хост, переподключение и сейф с двумя рычагами. |
| `feature/aiv520_nexus` | [309a166179](https://github.com/chromealex/AIVERSE/commit/309a166179a969ebef68191f08feef435e4f9bfd) | [6b387b7f77](https://github.com/chromealex/AIVERSE/blob/6b387b7f77deee83bb67aaaf0214d5e0008b9617/docs/agent-handoffs/nexus-initial.md) | CTest 2/2 и ASan/UBSan. Перераспределение урона сохраняет сумму. Движение проверено на двух тестовых хостах с сохранением и откатом. | Подключить импульс и тепло через владельцев состояния. Проверить совместную работу с CHRONOS. |
| `feature/aiv520_polaris` | [0894fd6b7c](https://github.com/chromealex/AIVERSE/commit/0894fd6b7cbeb3053625a0698dd3ff813e59352a) | [d0dd111103](https://github.com/chromealex/AIVERSE/blob/d0dd111103e4580d5e2dd5231e1e3d5a3d418935/docs/agent-handoffs/polaris.md) | CTest 2/2, ASan/UBSan. CPU и Metal на 4099 парах в каждом режиме. Fixed совпал побитно, нормированная ошибка Float до 2,754 × 10⁻⁷. | Связать с Box3D, исключить повторные импульсы, проверить Vulkan и GLES. |
| `feature/aiv520_palimpsest` | [66c0e9f488](https://github.com/chromealex/AIVERSE/commit/66c0e9f488c8e24b28cbffbd6b7e6c133734d7ae) | [671a2c9921](https://github.com/chromealex/AIVERSE/blob/671a2c9921c7db40d4f5ec18f932d3d1ec9137ad/docs/agent-handoffs/palimpsest-initial.md) | CTest 1/1 и Float с ASan/UBSan. История элемента моста, поколения сущностей, сохранение и откат. | Проверять занятость, опоры и владельца обломков перед восстановлением. Изменение мира ещё не подключено. |
| `feature/aiv520_oath` | [2123fe098e](https://github.com/chromealex/AIVERSE/commit/2123fe098e1800f935266be8e01bf5f38e147c24) | [fd84cf20c8](https://github.com/chromealex/AIVERSE/blob/fd84cf20c891e5749660732596a9d4697c3517c5/docs/agent-handoffs/oath-initial.md) | CTest 1/1 и ASan/UBSan. Принятие клятвы, подтверждённое нарушение, истечение срока и отзыв только её эффекта. | Подключить реальные события инвентаря, эффекты и сохранения в двух хостах. |
| `feature/aiv520_forensics` | [25439a599d](https://github.com/chromealex/AIVERSE/commit/25439a599d07cd1138e6a5f47b1cbaccdec4d533) | [31f05c9c4b](https://github.com/chromealex/AIVERSE/blob/31f05c9c4b6966770966e5d38422013e1c5d0578/docs/agent-handoffs/forensics-initial.md) | CTest 1/1 и ASan/UBSan. Закрытая история предмета, следы IMPRINT, пересказы SOCIETY, подброс и алиби. | Связать с передачей предметов и перемещением. Проверить видимость данных после переподключения. |
| `feature/aiv520_glyph` | [bd0375a8e4](https://github.com/chromealex/AIVERSE/commit/bd0375a8e40dd196689ba854dfbaf2004a7ffba4) | [cc6872db06](https://github.com/chromealex/AIVERSE/blob/cc6872db06d1a9edee31251d2903615e2cf3c263/docs/agent-handoffs/glyph-initial.md) | CTest 1/1 и ASan/UBSan. Два словаря, опровержение гипотез, обмен словом, смена языка и построение команды ворот. | Подключить действия жителей и исполнение команды. Проверить права и изоляцию словарей в сети. |

## Начало работ

Исполнители открыли `feature/aiv520_resonance` и `feature/aiv520_parallax` от той же базы. На дату сводки проверенного опубликованного этапа в этих ветках ещё нет. Результаты тестов для них здесь не заявлены.

## Проверки сводки и передача

- `python3.12 -B tools/site/build.py feed` обновил 24 файла. `python3.12 -B tools/site/build.py check` проверил 320 записей без ошибок. `python3.12 -B tests/site_web_demos.py` завершился с 11 успешными проверками и одним пропуском.
- Сравнение JSON с исходной веткой подтвердило совпадение всех 11 уникальных идентификаторов и статусов в обеих версиях карты. Изменены семь статусов. Остальные данные сохранены. CHRONOS и NEXUS уже имели статус `in-progress`.
- Все семь проверенных веток восходят к указанному коммиту 5.2.0. Перед объединением сверить общие файлы CMake, каталогов и правил, после согласования исходной карты повторить генерацию ленты. Проверить каждую функцию по её манифесту.
- В этой ветке не запускались объединённый Mac quick, межплатформенные тесты, интеграция со Studio и MCP. Статус CI не проверялся. Релиз, публикация сайта и интеграция в общие ветки не выполнялись.
