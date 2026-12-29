# Nether Search+

A quality-of-life mod for **[The Slormancer](https://store.steampowered.com/app/1104280/The_Slormancer/)**: it makes the Netherworld / Expeditions search bar remember what you typed, marks the matching map nodes and opens the search with **Ctrl + F**.

[Русская версия ниже](#русский)

## What it does

- **Remember the search.** Whatever you type into the search bar of the Expeditions window is saved; the next time you open the window the search is restored (with the caret at the end, ready to append or backspace).
- **Mark the matches.** Map nodes whose names match the search get a bright marker — the game's own teal glow plus a gold ring — so you can see on the map which expedition you are looking for.
- **Ctrl + F.** In the Expeditions window it opens the search bar (with the remembered text), or, if the bar is already open, focuses it with the caret at the end.

Everything is switched in **Options → Mods → Nether Search+**:

| Setting | Default | What it does |
|---|---|---|
| Remember the search text | on | restores the search when the window is opened again |
| Bright marker on search matches | on | glow + ring on the matching map nodes |
| Ctrl+F opens the search | on | the hotkey in the Expeditions window |

The saved search lives in `mods\aurie\SlormAPI\data\Nether_Search_.json` and survives restarts.

## Requirements

- **The Slormancer** (Windows, Steam; made and tested on game version **1.0.2c**)
- The **Aurie** mod loader with **YYToolkit 5** — the [SlormAPI](https://github.com/tsotsas/SlormAPI) installer sets both up in one go
- **[SlormAPI](https://github.com/tsotsas/SlormAPI) 2.0.0 or newer**

## Install

1. Install the Aurie loader + SlormAPI with the installer from [SlormAPI Releases](https://github.com/tsotsas/SlormAPI/releases) (or use a game that already loads Aurie mods).
2. Download **`NetherSearch-1.0.0.zip`** from [Releases](../../releases/latest) and extract it into the game folder (Steam → *The Slormancer* → *Manage* → *Browse local files*), so that `NetherSearch.dll` lands in `mods\aurie\`.
3. Start the game. The mod shows up on the **MODS** page (main menu / pause menu) and has its settings in **Options → Mods**.

Uninstall: delete `mods\aurie\NetherSearch.dll` (or switch it off on the MODS page — it is renamed to `NetherSearch.dll.disabled`). The mod never touches game files or saves.

## Performance

Measured on the author's machine (in the hub: main menu and the open Expeditions window, with and without the mod, runs alternating): **no noticeable FPS impact** — the difference between on and off is the same size as the normal run-to-run drift. The mod wakes up once every 80 ms and reads two key states per frame — negligible next to the game's per-frame work; it does not re-implement or patch the game's map/UI rendering.

## Build from source

The DLL is a single C++ file built with MinGW-w64 `g++` (no Visual Studio needed):

```powershell
powershell -ExecutionPolicy Bypass -File build.ps1   # -> NetherSearch.dll (set CXX to point at another g++)
```

`include/` holds unmodified copies of the headers it builds against; see [THIRD-PARTY.md](THIRD-PARTY.md) for sources and versions.

## License

[AGPL-3.0](LICENSE). The mod builds against [Aurie](https://github.com/AurieFramework/Aurie), [YYToolkit](https://github.com/AurieFramework/YYToolkit) and [SlormAPI](https://github.com/tsotsas/SlormAPI), all AGPL-3.0.

---

## Русский

Мод для **[The Slormancer](https://store.steampowered.com/app/1104280/The_Slormancer/)**: в окне «Экспедиций» (Netherworld) поиск запоминает введённый текст, подсвечивает найденные узлы на карте, а по **Ctrl + F** открывает строку поиска.

### Что делает

- **Запоминает поиск.** Текст из строки поиска окна «Экспедиций» сохраняется и восстанавливается при следующем открытии окна (курсор в конце — можно сразу дописывать или стирать).
- **Подсвечивает совпадения.** Узлы карты, найденные поиском, получают яркую метку — родное бирюзовое свечение игры и золотое кольцо, — так что сразу видно, какая экспедиция вам нужна.
- **Ctrl + F.** В окне «Экспедиций» открывает строку поиска (с восстановленным текстом), а если она уже открыта — ставит в неё фокус и курсор в конец.

Всё переключается в **Options → Mods → Nether Search+**:

| Настройка | По умолчанию | Что делает |
|---|---|---|
| Remember the search text | вкл | восстанавливает поиск при повторном открытии окна |
| Bright marker on search matches | вкл | свечение и кольцо на найденных узлах карты |
| Ctrl+F opens the search | вкл | хоткей в окне «Экспедиций» |

Сохранённый поиск лежит в `mods\aurie\SlormAPI\data\Nether_Search_.json` и переживает перезапуск игры.

### Требования

- **The Slormancer** (Windows, Steam; сделано и проверено на версии игры **1.0.2c**)
- Загрузчик **Aurie** с **YYToolkit 5** — установщик [SlormAPI](https://github.com/tsotsas/SlormAPI) ставит их вместе
- **[SlormAPI](https://github.com/tsotsas/SlormAPI) 2.0.0 или новее**

### Установка

1. Поставьте загрузчик Aurie и SlormAPI установщиком из [SlormAPI Releases](https://github.com/tsotsas/SlormAPI/releases) (или используйте игру, которая уже грузит Aurie-моды).
2. Скачайте **`NetherSearch-1.0.0.zip`** из [Releases](../../releases/latest) и распакуйте в папку игры (Steam → *The Slormancer* → *Управление* → *Просмотреть локальные файлы*), чтобы `NetherSearch.dll` оказался в `mods\aurie\`.
3. Запустите игру. Мод появится на странице **MODS** (главное меню / пауза), настройки — в **Options → Mods**.

Удаление: удалить `mods\aurie\NetherSearch.dll` (или выключить на странице MODS — файл переименуется в `NetherSearch.dll.disabled`). Файлы игры и сохранения мод не трогает.

### Производительность

Замер на машине автора (хаб: главное меню и открытое окно «Экспедиций», с модом и без, прогоны вперемешку): **заметного влияния на FPS нет** — разница «вкл/выкл» того же размера, что и обычный разброс между прогонами. Мод просыпается раз в 80 мс и читает два состояния клавиш за кадр — это ничтожно на фоне работы игры за кадр; отрисовку карты и UI игры он не переопределяет и не патчит.

### Сборка из исходников

DLL собирается из одного C++-файла компилятором MinGW-w64 `g++` (Visual Studio не нужна):

```powershell
powershell -ExecutionPolicy Bypass -File build.ps1   # -> NetherSearch.dll (путь к g++ задаётся переменной CXX)
```

В `include/` — неизменённые копии заголовков, с которыми ведётся сборка; источники и версии — в [THIRD-PARTY.md](THIRD-PARTY.md).

### Лицензия

[AGPL-3.0](LICENSE). Мод собирается против [Aurie](https://github.com/AurieFramework/Aurie), [YYToolkit](https://github.com/AurieFramework/YYToolkit) и [SlormAPI](https://github.com/tsotsas/SlormAPI) — все под AGPL-3.0.

---

<!-- AI-NOTE:BEGIN -->
**Made with AI.** This repository (the mod, its documentation and the build tooling) was written by an AI coding agent, with a human directing the work and testing the result in the game.
<!-- AI-NOTE:END -->

**Сделано с помощью ИИ.** Этот репозиторий (мод, документация и сборка) написан ИИ-агентом; человек руководил работой и проверял результат в игре.
