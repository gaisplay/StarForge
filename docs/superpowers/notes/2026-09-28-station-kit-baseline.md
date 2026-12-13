# База станционного набора `kit-0-before` — до первой правки кода

Спека набора (§6.7) требует, чтобы четыре старых стенда и каждый headless-прогон улик вышли из
набора **строка в строку** такими же, как в проходе, снятом до первой правки кода, на этом дереве и
этой сборке. Здесь записан этот проход и сравнитель, которым с ним сверяется каждая следующая
регрессия плана (`plans/2026-09-28-station-kit-steps-1-2.md`, задача 1).

Сверяются не вердикты `regress_evidence.py`, а сами журналы двух проходов:
`python scripts/compare_regress.py Saved/Regress/kit-0-before Saved/Regress/<проход>`.

## 0. Действующая база — после слияния ревью 2026-10-01 (снята 2026-10-14)

Ревью всего проекта 2026-10-01 влито в `feat/station-kit` слиянием `2861140`, стык двух веток закрыт
`42c90a6`. База снята заново на `42c90a6`, до следующей правки кода, — по правилу §6.7 спеки и как после
слияния F4 (раздел 0а). Прежняя база перенесена в `Saved/Regress/kit-0-pre-review`; новая лежит в
`Saved/Regress/kit-0-before`, так что команды сравнения всех следующих задач не меняются.

| | |
|---|---|
| Вершина | `42c90a6` — `fix(place): a place refused by sf.PlaceAsset says so on the panel and when a size variable changes`, над слиянием `2861140` |
| Что влито | 59 коммитов ревью из `feat/place-as-data`, до `1a3412d` |
| Пересборка | `{'succeeded': True, 'exit': 0, 'warnings': 0, 'errors': 0, 'actions': 36}` |
| Головные тесты | **N₀ = 122**: `{'success': 122, 'fail': 0, 'failed': [], 'exit': '0'}` (ревью добавило десять) |
| Повторы | `Fixed step: 106 of 106 have a result. CHANGED 4, SAME 102`; `Variable step: 10 of 10 have a result. STEADY 10`; девять заявок `HOLDS`; `INVALID` нет. Отчёт сценария — в форме ревью (поправка П12 плана): строки `Replayed: N of M` больше нет |
| Группы | `groups: 19 of 19 present` |
| Время прохода | 98 мин (17:17:56–18:55:57 местного) |
| Контроль сравнителя | база против себя — `compare: 0 findings`, код 0. Подделанная копия: одна строка `LogStarForge: Display: Dock: [Ship] doctored.` дописана в `.now.log` повтора `2026-10-01-review-rebase-f3fix-dockcycle-60`, и повтору с переменным шагом `2026-09-27-f4fix-cycle-uncapped-5` выставлен вердикт `RED ROSE` — `compare: 2 findings` (`LINES …` и `VARIABLE …`), код 1. Копия удалена |

**Что показала база.** 102 повтора из 106 — `SAME` против опорных журналов ревью
`2026-10-01-review-rebase-*`: слияние с набором не сдвинуло ни одной строки старых стендов. Четыре `CHANGED` —
журналы набора `2026-09-28-latent-f1-{side,roof}-{60,400}`, снятые до ревью на коде задачи 4. У каждого
расходятся ровно два семейства, и оба — изменения ревью: `Physics:` (`async block mode (cvar absent)` →
`solver synchronous`, его Н23) и `Station at world` (`no physics body` → `12 of 12 panels are physics
colliders`, его 5.2-3). Красные счётчики у всех четырёх равны опорным (`Footing LOST 1` — удар о стену, класс
O2, раздел 7). Повторы с переменным шагом входят в базу набора впервые: прежний сценарий их не повторял (Н19
ревью), и сравнитель судит их по вердикту `STEADY` в обоих проходах.

Счёт тестов от новой базы: после шага 1 — **130**, после шага 2 — **138**.

**Скрытый запуск сверен с базой.** С 2026-10-14 исполнители задач запускают движок через скрытый запускатель
сессии (`.superpowers/sdd/2026-09-28-station-kit-steps-1-2/run_hidden.py`, в git не входит). Команда
`latent-f1-side-60`, запущенная через него, дала ту же строку `LogInit: Command Line:`, что опорный журнал, и
69 строк проекта, буква в букву равных её повтору в базе.

## 0а. Прежняя база — после слияния F4 (вариант (а)); с 2026-10-14 — `kit-0-pre-review`

Каталог `Saved/Regress/kit-0-before`, о котором говорит этот раздел, с 2026-10-14 называется
`Saved/Regress/kit-0-pre-review`; с ним сравнивался проход `kit-1.5`.

Владелец выбрал вариант (а): F4 влита в `feat/station-kit` до задачи 5 (слияние `b576194`), и база снята
заново на слиянии, до следующей правки кода. Прежняя база перенесена в `Saved/Regress/kit-0-pre-f4`;
проходы `kit-1.2` и `kit-1.4` (раздел 5) сравнивались с ней. Новая лежит в `Saved/Regress/kit-0-before`,
так что команды сравнения всех следующих задач не меняются.

| | |
|---|---|
| Вершина | `b576194` — `merge: F4 into the station kit before task 5, by the owner's choice` |
| Что влито | пять коммитов F4 из `feat/place-as-data`: `e114e74`, `b3e43ca`, `b49119c`, `afb2656`, `9cf8d30` |
| Пересборка | `{'succeeded': True, 'warnings': 0, 'errors': 0, 'actions': 34}` |
| Головные тесты | **N₀ = 112**: `{'success': 112, 'fail': 0, 'failed': [], 'exit': '0'}` (F4 добавила семь) |
| Повторы | `Replayed: 117 of 117. CHANGED 82, SAME 35`; девять заявок `HOLDS`; `INVALID` и `VARIES` нет. Два повтора пересняты на коде базы (раздел 8); до пересъёмки было `CHANGED 81, SAME 35, VARIES 1` |
| Группы | `groups: 19 of 19 present` |
| Время прохода | 137 мин, и пересъёмка двух повторов — 2 мин 41 с (раздел 8.1) |

**`VARIES` в базе нет.** Здесь было записано, что у поединка на 400 fps
(`2026-09-16-checkpoint-7-combat-400.log`) `VARIES`, потому что исход столкновения двух корпусов не
повторяется. Это объяснение неверно. Первый запуск этого повтора умер на кадре 0, второй был живым, и
разошлись они потому, что первый пуст (раздел 8). Пересъёмка на коде базы дала `CHANGED`, и её 977 строк
равны живому второму запуску прежней базы. Поединок на 400 fps судится теперь, как остальные повторы,
равенством строк.

Счёт тестов от новой базы: после шага 1 — **120**, после шага 2 — **128**.

Разделы 1–4 ниже описывают прежнюю базу, `kit-0-pre-f4`, как она была снята.

## 1. Шапка

| | |
|---|---|
| Дата (местная, UTC+3) | 2026-09-28, проход с 04:10:20 по 06:40:39 |
| Дерево | `F:/UEProject/StarForge-station` |
| Ветка | `feat/station-kit` |
| Вершина | `9535ddcfe4ab0834183fc5e202a4b0245bbcb389` — `docs(plan): station-kit steps 1-2, twenty-one tasks from baseline to the checkpoint runbook` |
| Под `Source/`, `Config/`, `Content/` | ни одной правки: `git status --short` показывает только `scripts/__pycache__/`, `git diff --stat bcdb849 -- Source/ Config/ Content/` пуст |
| Над `bcdb849` | четыре коммита, все документы: `86a4e43`, `70800f4`, `737dfb4`, `9535ddc` |
| LFS | шесть файлов (`Content/Maps/*.umap`, `Content/Places/*.uasset`, `Content/Ships/*.uasset`) от 1846 до 8606 байт, ни одного указателя |
| Движок | UE 5.8, установка лаунчера `C:\Program Files\Epic Games\UE_5.8`, `++UE5+Release-5.8-CL-56702186` |
| Тулчейн | Visual Studio 14.44.35228, Windows SDK 10.0.22621.0, ISPC 1.24.0 |
| Пересборка (`summary.json` дословно) | `{'succeeded': True, 'warnings': 0, 'errors': 0, 'actions': 33}`; `Rebuild.bat`, `Total execution time: 42.48 seconds` |
| Головные тесты | **N₀ = 105**: `{'success': 105, 'fail': 0, 'failed': [], 'exit': '0'}`, `TEST COMPLETE. EXIT CODE: 0`; в исходниках `IMPLEMENT_SIMPLE_AUTOMATION_TEST` — 105 |
| Время прохода | **2 ч 30 мин 19 с** (пересборка, тесты, 112 повторов, из них 108 дважды, и 9 заявок) |
| Вариант слияния F4 | на момент снятия не решён; позже решён — вариант (а), раздел 0 |

От N₀ = 105 считают задачи 7, 14, 20 и 21: после шага 1 тестов 113, после шага 2 — 121.

## 2. Группы §6.7

```
groups: 19 of 19 present
```

## 3. Вердикты базы

Из `Saved/Regress/kit-0-before/report.md`:

| SAME | CHANGED | VARIES | CHANGED? | INVALID |
|---|---|---|---|---|
| 4 | 108 | 0 | 0 | 0 |

`Replayed: 112 of 112.` Не повторено 16 журналов (`summary.json`, поле `skipped`). Все девять заявок
`CLAIMS` — `HOLDS`.

**`VARIES` — ни одного.** Протокол, с которым сравнивается следующая регрессия, пуст: каждая команда
базы судится равенством строк `project_lines` двух `.now.log`. В том числе поединок и все прогоны
контакта корпусов — у каждого два повтора на этой сборке совпали.

`SAME` — четыре журнала от 2026-09-26, единственные в уликах, которые уже несут строку
`World bounds:`: `worldbounds-control-minusZ-400`, `worldbounds-control-minusZ-60`,
`worldbounds-fly-minusZ-400`, `worldbounds-fly-minusZ-60`. Из 108 `CHANGED` у 58 расходится с опорным
журналом только семейство `World bounds:`; у остальных 50 — ещё и семейства, которые сдвинули более
поздние исправления (F1–F3), поверх той же строки.

## 4. Контроль сравнителя

База против себя:

```
compare: 0 findings
```

код выхода 0.

Подделанная копия (`Saved/Regress/kit-0-doctored`, одна строка
`LogStarForge: Display: Dock: [Ship] doctored.` дописана в конец `.now.log` первого повтора с вердиктом
`SAME` или `CHANGED`). Подделанный журнал — `2026-09-14-controller-task6-spool-kill3-400.log`:

```
- FINDING: LINES 2026-09-14-controller-task6-spool-kill3-400.log: 1 families differ; first Dock:: was None now 'LogStarForge: Display: Dock: [Ship] doctored.'
compare: 1 findings
```

код выхода 1. Копия удалена.

Самосравнение записало `compare.md` в сам каталог базы (`Saved/Regress/kit-0-before/compare.md`) —
это отчёт сравнения с собой, а не часть прохода.

## 5. Таблица регрессий

| Проход | Задача | Дата | Время прохода | Вывод сравнителя | Находки |
|---|---|---|---|---|---|
| `kit-1.2` | 2 — `sf.PlaceAsset`, строки отказа, `ShipStart` | 2026-09-28 | 2 ч 30 мин 11 с (06:55:18–09:25:29) | `compare: 0 findings`, код выхода 0. Пересборка `{'succeeded': True, 'warnings': 0, 'errors': 0, 'actions': 35}`, тесты 105 / 0; `Replayed: 112 of 112. CHANGED 108, SAME 4`, девять заявок `HOLDS`; `groups: 19 of 19 present` | нет |
| `kit-1.4` | 4 — объём `ASFTestStation` двумя коробками, эпизод отказа на носитель | 2026-09-28 | 2 ч 33 мин 23 с (09:59:19–12:32:42) | `compare: 0 findings`, код выхода 0. Пересборка `{'succeeded': True, 'warnings': 0, 'errors': 0, 'actions': 35}`, тесты 105 / 0; `Replayed: 116 of 116. CHANGED 108, SAME 8`, девять заявок `HOLDS`; `groups: 19 of 19 present`. Четыре новых повтора — журналы N9 и N9b после исправления (раздел 7) — `new in run, SAME` все четыре | нет |
| `kit-0-before` (с 2026-10-14 — `kit-0-pre-review`) | новая база после слияния F4 (вариант (а)), прежняя — `kit-0-pre-f4` | 2026-09-28 | 137 мин; пересъёмка двух мёртвых повторов — 19:15:23–19:18:04 (раздел 8.1) | база, не сравнивается. Пересборка `{'succeeded': True, 'warnings': 0, 'errors': 0, 'actions': 34}`, тесты 112 / 0; `Replayed: 117 of 117. CHANGED 82, SAME 35`, девять заявок `HOLDS`; `groups: 19 of 19 present`. До пересъёмки — `CHANGED 81, SAME 35, VARIES 1` | нет |
| `kit-1.5` | 5 — интерфейс `ISFDockingStation`, строка о порте-сироте, три поиска | 2026-09-28 | 2 ч 18 мин 37 с (16:36:25–18:55:02) | против исправленной базы — `compare: 0 findings`, код выхода 0. Против базы до пересъёмки было `compare: 1 findings`, код выхода 1. Пересборка `{'succeeded': True, 'warnings': 0, 'errors': 0, 'actions': 40}`, тесты 112 / 0; `Replayed: 117 of 117. CHANGED 82, SAME 35`, девять заявок `HOLDS`; `groups: 19 of 19 present` | против исправленной базы — нет. До пересъёмки была одна, и задача остановилась: `LINES 2026-09-14-task7-r4-diag-wall-floor-60.log: 26 families differ; first Combat rig:: was None now …`. Источник — мёртвый повтор этой команды **в базе** (раздел 8) |
| `kit-0-before` | новая база после слияния ревью 2026-10-01 (`2861140`, стык `42c90a6`); прежняя — `kit-0-pre-review` | 2026-10-14 | 98 мин (17:17:56–18:55:57) | база, не сравнивается. Пересборка `{'succeeded': True, 'exit': 0, 'warnings': 0, 'errors': 0, 'actions': 36}`, тесты 122 / 0; `Fixed step: 106 of 106 have a result. CHANGED 4, SAME 102`; `Variable step: 10 of 10 have a result. STEADY 10`; девять заявок `HOLDS`; `groups: 19 of 19 present`. Контроль сравнителя — раздел 0 | нет |
| `kit-1.6` | 6 — держатель порта, уведомление на четырёх переходах, `MeasureRelease` | 2026-10-14 | 1 ч 37 мин 6 с (19:06:31–20:43:37) | `compare: 0 findings`, код выхода 0. Пересборка `{'succeeded': True, 'exit': 0, 'warnings': 0, 'errors': 0, 'actions': 38}`, тесты 122 / 0; `Fixed step: 106 of 106 have a result. CHANGED 4, SAME 102` (четыре `CHANGED` — те же журналы `latent-f1`, что в базе); `Variable step: 10 of 10 have a result. STEADY 10`; девять заявок `HOLDS`; `groups: 19 of 19 present`. Строка `Dock: [Ship] releasing, 2.93 m along the port axis over 1.0 s, peak 17.6 m/s2.` стоит в 45 журналах повторов из 135 и в каждом буква в букву равна строке того же повтора в базе; `Warning` об отходе нет ни в одном. Проход собран и прогнан по рабочему дереву, где правки задачи 6 лежали поверх `f6bc555` и ещё не были закоммичены (в индекс их поставили после прохода), поэтому строка `Commit: f6bc555…` в `Saved/Regress/kit-1.6/report.md` называет базу, а не измеренный код | нет |
| `kit-1.10` | 12 — прогоны шага 1 на 60 и 400 fps, журналы в уликах | 2026-11-16 | 1 ч 55 мин 21 с (04:34:08–06:29:29) | `compare: 0 findings`, код выхода 0. Пересборка `{'succeeded': True, 'exit': 0, 'warnings': 0, 'errors': 0, 'actions': 37}`, тесты 130 / 0; `Fixed step: 136 of 136 have a result. CHANGED 4, SAME 132` (четыре `CHANGED` — те же журналы `latent-f1`, что в базе); `Variable step: 11 of 11 have a result. STEADY 11`; девять заявок `HOLDS`; `groups: 19 of 19 present`. Первый проход, который повторяет журналы станции набора (шаг 1, `DA_Place_Berth`): тридцать журналов задачи 12 с ровным шагом (`2026-11-16-kit-*-{60,400}`) — `new in run, SAME` все тридцать, команда H1.2 с переменным шагом (два опорных, `kit-h1-2-var-a` и `-b`) — `new in run, STEADY at a variable step`. Код прохода — `f2a99dd` (`Commit:` в `report.md`); тридцать два журнала лежали в уликах неотслеженными и поставлены в индекс после прохода | нет |
| `kit-2.2` | 15 — выбор узла каждый кадр, «ещё не выбирал», строки выбора и `DA_Place_PierCoreTie` | 2026-12-08 | 2 ч 5 мин 19 с (01:01:26–03:06:45) | `compare: 0 findings`, код выхода 0. Пересборка `{'succeeded': True, 'exit': 0, 'warnings': 0, 'errors': 0, 'actions': 39}`, тесты 138 / 0; `Fixed step: 136 of 136 have a result. CHANGED 4, SAME 132` (четыре `CHANGED` — те же журналы `latent-f1`, что в базе); `Variable step: 11 of 11 have a result. STEADY 11`; девять заявок `HOLDS`; `groups: 19 of 19 present`. Журналы задачи 12, как в `kit-1.10`: тридцать с ровным шагом — `new in run, SAME`, `kit-h1-2-var-b` — `new in run, STEADY at a variable step`. Пересборка скрипта адаптивная, `[Adaptive Build] Excluded from StarForge unity file: SFDockingComponent.cpp`; в блобе модуля файл собрала сборка задачи с `-DisableAdaptiveUnity`, без предупреждений. Проход собран и прогнан по рабочему дереву, где правки задачи 15 лежали поверх `74342f4` и ещё не были закоммичены, поэтому строка `Commit: 74342f4…` в `Saved/Regress/kit-2.2/report.md` называет базу, а не измеренный код. Сверх базы сценарий вывел один красный счётчик без суда: у отрицательного контроля `2026-09-27-f4fix-control-feltbase0-cycle-uncapped-5` с переменным шагом — `Footing LOST 1..3→4/4 (the good logs disagree on it: not judged)` (`Saved/Regress/kit-2.2/report.md`, строка 192). Его повторы дали 1 и 2 в `kit-0-before`, 2 и 3 в `kit-1.6`, 1 и 1 в `kit-1.10`, 4 и 4 здесь — по падению на каждом конце отхода и доводки (в первом повторе t = 0.14 и 0.92 с, 2.00 и 2.89 с); прежние повторы падали на части тех же концов. Ронять человека этот контроль и должен (`sf.FeltTimeBase 0`), но следующий проход встретит 4 как новый верх | нет |
| `kit-2.4` | 16 — значение экипажа `Parked`: кто может сесть, замок припаркованного в `LetGo`, `StateName` | 2026-12-12 | 1 ч 59 мин 19 с (2026-12-12 22:26:41 – 2026-12-13 00:26:00) | `compare: 0 findings`, код выхода 0. Пересборка `{'succeeded': True, 'exit': 0, 'warnings': 0, 'errors': 0, 'actions': 47}`, тесты 138 / 0; `Fixed step: 136 of 136 have a result. CHANGED 4, SAME 132` (четыре `CHANGED` — те же журналы `latent-f1`, что в базе); `Variable step: 11 of 11 have a result. STEADY 11`; девять заявок `HOLDS`; `groups: 19 of 19 present`. Журналы задачи 12, как в `kit-1.10` и `kit-2.2`: тридцать с ровным шагом — `new in run, SAME`, `kit-h1-2-var-b` — `new in run, STEADY at a variable step`. Ни один повтор не напечатал строк припаркованного: все 68 строк `undocked` в журналах повторов — прежняя форма `Dock: [X] undocked.`, слов `it is parked` и `UNLOCKED` нет ни в одном. Пересборка скрипта адаптивная, `[Adaptive Build] Excluded from StarForge unity file: SFAutomationOperatorComponent.cpp, SFConsoleOperatorComponent.cpp, SFDamageableComponent.cpp, SFDockingComponent.cpp, SFPilotStationComponent.cpp, SFPursuitOperatorComponent.cpp, SFTestShip.cpp, SFThrusterArrayComponent.cpp, SFWeaponComponent.cpp`; имён в пространстве имён задача не добавляет, а в блобе модуля тот же код собрала проба П37 с `-DisableAdaptiveUnity`, без предупреждений (тринадцать файлов, которые мерил проход, байт в байт равны её `trial37s`). После прохода, по итогам ревью задачи, в четырёх из них поменялись одни комментарии — `SFTestShip.cpp`, `SFAutomationOperatorComponent.cpp`, `SFDockingComponent.h` и `SFDockingComponent.cpp`: без комментариев код тот же, что мерил проход (`nocomment15.py`), и с `-DisableAdaptiveUnity` он собран без предупреждений. Проход собран и прогнан по рабочему дереву, где правки задачи 16 лежали поверх `d3464a8` и ещё не были закоммичены, поэтому строка `Commit: d3464a8…` в `Saved/Regress/kit-2.4/report.md` называет базу, а не измеренный код. Сверх базы сценарий снова вывел красный счётчик без суда у отрицательного контроля `2026-09-27-f4fix-control-feltbase0-cycle-uncapped-5` с переменным шагом — `Footing LOST 1..3→4/2 (the good logs disagree on it: not judged)` (`Saved/Regress/kit-2.4/report.md`, строка 192): повторы дали 4 (t = 0.10, 0.98, 2.01 и 2.93 с) и 2 (t = 0.10 и 2.98 с), с одним `Warning` в каждом — о `sf.FeltTimeBase 0`; верх 4 тот же, что в `kit-2.2` | нет |

## 6. Что считается расхождением

Любая находка сравнителя. План не имеет права её объяснить — только записать в таблицу выше и
остановиться.

## 7. N9 и N9b после исправления объёма `ASFTestStation` (задача 4)

Те же команды, что до исправления (задача 3), на сборке с двумя коробками и эпизодом отказа на
носитель. Журналы — `notes/evidence/2026-09-28-latent-f1-{side,roof}-{60,400}.log`, без метки
`BEFORE-FIX`, так что дальше `regress_evidence.py` повторяет их как опорные.

Стоп-ворота N9 после (§6.9), на каждом из четырёх журналов:

| Журнал | `Ship -> Station` | `while bound to` | `skipped carries [1-9]` | `Carry NOT RUNNING` | `Error` | `Warning` | `World bounds:` |
|---|---|---|---|---|---|---|---|
| `latent-f1-side-60` | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| `latent-f1-side-400` | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| `latent-f1-roof-60` | 0 | 0 | 0 | 0 | 0 | 0 | 1 |
| `latent-f1-roof-400` | 0 | 0 | 0 | 0 | 0 | 0 | 1 |

До исправления в тех же журналах было по одной `Frame handover: Ship -> Station` (кадр 147 на 60,
980 на 400) и по десять `Warning` `while bound to`.

**Протокол, класс O2, не ворота.** Без передачи человек остаётся на корабле, и удар корпуса о стену
станции на 0.8 м/с сбивает его во всех четырёх прогонах — строкой `Display`, перенос не прерывается.
До исправления сбития не было ни разу: привязанный к неподвижной станции, он удара не чувствовал.

| Журнал | `Footing LOST` | Лежал | `Shipboard drift` на 10 с |
|---|---|---|---|
| `latent-f1-side-60` | `t=4.28 s, ship-local (-100 320 -300) cm: felt 63.29 m/s2 over the 19.62 limit, ship turning 1.9 deg/s` | 0.5 с | `drift now 15.019 cm, … skipped carries 0, knocked down 0.5 s -- KNOCKED DOWN: the drift is his slide, not the carry` |
| `latent-f1-side-400` | `t=4.25 s, ship-local (-100 320 -300) cm: felt 421.88 m/s2 over the 19.62 limit, ship turning 1.9 deg/s` | 0.9 с | `drift now 26.114 cm, … skipped carries 0, knocked down 0.9 s -- KNOCKED DOWN: …` |
| `latent-f1-roof-60` | `t=4.28 s, ship-local (-100 320 -300) cm: felt 62.48 m/s2 over the 19.62 limit, ship turning 0.4 deg/s` | 0.5 с | `drift now 14.808 cm, … skipped carries 0, knocked down 0.5 s -- KNOCKED DOWN: …` |
| `latent-f1-roof-400` | `t=4.25 s, ship-local (-100 320 -300) cm: felt 416.52 m/s2 over the 19.62 limit, ship turning 0.4 deg/s` | 0.9 с | `drift now 27.268 cm, … skipped carries 0, knocked down 0.9 s -- KNOCKED DOWN: …` |

Сбитие приходит на 4.25–4.28 с — это удар о стену (3.75 с по геометрии плюс раскрутка), а не вход
в прежний объём (2.45 с до исправления). Снос — его скольжение лёжа, не перенос: `skipped carries 0`
во всех четырёх.

## 8. Находка прохода `kit-1.5`: два повтора базы `kit-0-before` умерли на старте

Записано по факту журналов проходов. Ворота `compare: 0 findings` не выполнились, и задача 5
остановилась до решения, как быть с базой. Решение и пересъёмка — в 8.1, после них ворота выполнены.

| Повтор базы | Вердикт в базе | `seconds` | Строк `LogStarForge` в `.now.log` | Последняя строка `.now.log` |
|---|---|---|---|---|
| `2026-09-14-task7-r4-diag-wall-floor-60` | `CHANGED` (оба запуска пусты: `lines 0`) | 4.0 | 0 | `[2026.09.28-11.45.51:733][  0]LogCore: Engine exit requested (reason: ConsoleCtrl RequestExit)` |
| `2026-09-16-checkpoint-7-combat-400` | `VARIES` (первый запуск пуст, второй — 977 строк) | 5.8 | 0 | `[2026.09.28-11.45.59:928][  0]LogCore: Engine exit requested (reason: ConsoleCtrl RequestExit)` |

Подпись та же, что у выхода на старте в `CLAUDE.md` (запуски из Git Bash без `< /dev/null`), хотя
`regress_evidence.py` пускает движок с `stdin=DEVNULL`; причина здесь не установлена. Сценарий признавал
повтор `INVALID`, только когда журнала с его командной строкой нет вовсе, а журнал, оборванный на кадре 0,
считал годным. Это исправлено (раздел 8.2).

Следствия для базы до пересъёмки:

- `VARIES` у поединка на 400 fps (раздел 0) — **не** невоспроизводимость столкновения, а пустой первый
  запуск. Сравнитель судит такой повтор по красным счётчикам журнала `.now.log` базы, то есть по
  пустому журналу, где все счётчики нули.
- `diag-wall-floor-60` в базе не несёт ни одной строки, и любой живой проход даёт на нём находку `LINES`.

Строки `kit-1.5` на этих двух командах сверены с живыми запусками других проходов (`project_lines`
из `regress_evidence.py`):

| Команда | `kit-1.5` | равно ли |
|---|---|---|
| `diag-wall-floor-60` | 506 строк | `kit-1.4.now`, `kit-1.2.now`, `kit-0-pre-f4.now` — все равны |
| `checkpoint-7-combat-400` | 977 строк | `kit-0-before.again` (живой запуск самой базы), `kit-1.4.now`, `kit-1.2.now`, `kit-0-pre-f4.now` — все равны |

Остальные 115 повторов базы живые. **Решение: оба мёртвых повтора пересняты на коде базы**, в этом
дереве и на этой сборке. Это правило плана для несостоявшегося повтора (план, «Как проверяется»; §6.7).

### 8.1 Пересъёмка

| | |
|---|---|
| Когда (местное, UTC+3) | 2026-09-28, 19:15:23–19:18:04 |
| Код | `Source/` вершины `2ee34ff`. Он равен `b576194`: `git diff --stat b576194 HEAD -- Source/ Config/ Content/` пуст. Восемь файлов задачи 5 отложены копиями в `Saved/Task5Aside/`. Шесть правленых возвращены в версии `HEAD` (`git cat-file --filters HEAD:<путь>`), два новых убраны. `git status --short -- Source/ Config/ Content/` после этого пуст |
| Сборка | `Build.bat`, `Result: Succeeded`, 0 предупреждений, 4 действия: `Invalidating makefile for StarForgeEditor (source file removed)`, блоб `Module.StarForge.cpp` пересобран |
| Команда | `python scripts/regress_evidence.py --out Saved/Regress/kit-0-before --resume --skip-build --only <тег>`, по разу на каждый тег, после удаления двух `.json`. Сценарий уже с проверкой мёртвого журнала (8.2). Строки `dead run:` не было ни в одном запуске |
| Сбережено | в `Saved/Regress/kit-0-before-dead-replays/`: прежние `.json`, `.now.log` и `.again.log` обоих повторов, а также `summary.json` и `report.md` базы. `--skip-build` переписывает `summary.json`, оставляя одно поле `skipped`. Файл возвращён копией, `cmp` равен. `report.md` пересобран функцией `write_report` по полному плану |
| После | восемь файлов задачи 5 возвращены копиями, `cmp` равен у 8 из 8. `Build.bat`: `Result: Succeeded`, 0 предупреждений, 10 действий |

| Повтор | Вердикт | `seconds` | Строк | Красные счётчики `.now` | С чем совпал строка в строку |
|---|---|---|---|---|---|
| `2026-09-14-task7-r4-diag-wall-floor-60` | `CHANGED` | 36.6 | 506 | `Footing LOST 1`, остальные 0 | `kit-1.5`, `kit-1.4`, `kit-1.2`, `kit-0-pre-f4` — со всеми |
| `2026-09-16-checkpoint-7-combat-400` | `CHANGED` | 43.0 | 977 | все 0 | `kit-1.5`, `kit-1.4`, `kit-1.2`, `kit-0-pre-f4` и живой `.again` прежней базы — со всеми |

База после пересъёмки: `Replayed: 117 of 117. CHANGED 82, SAME 35`, девять заявок `HOLDS`,
`groups: 19 of 19 present`. Сравнение с ней прохода `kit-1.5`:

```
compare: 0 findings
```

код выхода 0.

### 8.2 Мёртвый журнал теперь `INVALID`

В `scripts/regress_evidence.py` функция `run_engine` отдаёт журнал через `live_log`. Та признаёт запуск
мёртвым, если выполнено хотя бы одно из трёх условий:

- в журнале нет ни одной строки `LogStarForge`;
- нет строки `Bringing World`;
- есть `Engine exit requested (reason: ConsoleCtrl`, на любом кадре.

Если мёртв первый запуск, вердикт — `INVALID`. Если второй — `CHANGED?`: у сценария это вердикт для
второго повтора, который не прочитан. Сравнитель судит `CHANGED?` строками `.now`, как `CHANGED`. На
каждый мёртвый запуск сценарий печатает `dead run:` с причинами. Номера строк сценария, на которые
ссылаются спека и план, не сдвинулись: функция дописана в конец файла, а шапка переписана без
изменения числа строк.

Проверка на всех журналах, что есть. Из 620 `.now.log` и `.again.log` пяти проходов мёртвыми признаны
ровно два — оба повтора этого раздела. Из 117 опорных журналов улик — ни один.
