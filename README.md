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

**What the mod runs (by design):**

- once every ~80 ms: one `batch` with 5 `get`s — `menu_show`, `search_bar_open`, `search_bar_str`, `search_bar_array` (1 level), `mba` (2 levels: the list of clickable UI entries). In the Expeditions window that is ~21 `mba` entries and ~71 array items; reading them is linear and only runs while the launcher menu is open;
- every frame: two built-in key reads (`keyboard_check(17)` and `keyboard_check_pressed(70)`), *only* while the Expeditions window is open and the hotkey setting is on. That is the cost per frame, on the game thread;
- only when the search text or the matched nodes change: the `overlay` program is re-sent. It draws two sprites per matched node, so with N matches the game draws 2N extra `draw_sprite_ext` calls each frame; there are at most a few dozen expedition nodes on the map, so this is tens of draw calls;
- no per-frame math beyond the key check: the match list is recomputed at the 80 ms tick (a linear scan of ≤71 items + the `mba` list), not per frame;
- the game's own map/UI rendering is not replaced or patched, and no other mod is hook-blocked.

So the worst case is the Expeditions window open with a search that matches nodes: ~12 extra key inputs/second and 2N extra sprite draws per frame. Away from that window the mod only does the 80 ms tick and clears the overlay.

**Measured on the author's machine** (The Slormancer 1.0.2c, hub, the game's own `fps_real` sampled every 0.5 s for 30 s, 3 alternating on/off rounds, hidden game instance): main menu 477 vs 466 FPS, Expeditions window open with the mod's search restored and markers drawn 444 vs 507 FPS — i.e. the difference is within the run-to-run drift (40–60 FPS spread between identical runs), no measurable FPS impact.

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

**Что мод делает (по дизайну):**

- раз в ~80 мс: один `batch` из 5 `get` — `menu_show`, `search_bar_open`, `search_bar_str`, `search_bar_array` (глубина 1), `mba` (глубина 2: список кликабельных элементов UI). В окне «Экспедиций» это ~21 запись `mba` и ~71 элемент массива; чтение линейное и только пока открыто окно «Экспедиций»;
- каждый кадр: два встроенных чтения клавиш (`keyboard_check(17)` и `keyboard_check_pressed(70)`), **только** пока открыто окно «Экспедиций» и включён хоткей. Это и есть цена за кадр, в потоке игры;
- только когда меняется текст поиска или найденные узлы: программа `overlay` переотправляется. Она рисует по два спрайта на найденный узел — при N совпадениях игра рисует 2N лишних `draw_sprite_ext` за кадр; узлов экспедиций на карте максимум несколько десятков, то есть десятки вызовов отрисовки;
- никаких покадровых расчётов, кроме проверки клавиш: список совпадений пересчитывается на тике 80 мс (линейный проход по ≤71 элементу + `mba`), а не каждый кадр;
- рендер карты и UI игры не подменяется и не патчится, хуки других модов не перекрываются.

То есть худший случай — открытое окно «Экспедиций» с поиском, у которого есть совпадения: ~12 лишних чтений клавиш в секунду и 2N лишних вызовов отрисовки спрайтов за кадр. Вне этого окна мод только делает тик 80 мс и убирает оверлей.

**Замер на машине автора** (The Slormancer 1.0.2c, хаб, собственная `fps_real` игры опрашивается каждые 0.5 с по 30 с, 3 раунда «вкл/выкл» вперемешку, скрытый экземпляр игры): главное меню 477 против 466 FPS, окно «Экспедиций» с восстановленным поиском и отрисованными метками 444 против 507 FPS — разница в пределах разброса между прогонами (40–60 FPS между одинаковыми прогонами), влияния на FPS не обнаружено.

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
