# VibeCode v14.88

Geode-мод для Geometry Dash 2.2091 (Geode 6.2.0) с анимированным неоновым меню.

## Что внутри

**Вкладка CHEATS**
- Speedhack (0.10x–5.00x, кнопки `-`/`+` и пресеты 0.5x / 1x / 2x / 3x / 5x)
- Noclip
- Auto Coins
- Verify Hack

**Вкладка SETTINGS**
- Auto Retry
- Freeze Attempts
- Hide Player
- RGB Player
- Hitboxes
- Show FPS
- GUI Animations
- Instant Win (`GO`)

Внизу вкладки SETTINGS карточка автора: `AUTHOR: aapm4n - vibecode` и `VERSION: 14.88`.
Все переключатели сохраняются между запусками.

## Как открыть меню

- В главном меню — кнопка `VC` в нижнем ряду.
- В уровне — кнопка `VC` в правом нижнем углу.
- На клавиатуре — `F1`.

## Сборка

Локально скомпилировать `.geode` на телефоне нельзя. Два способа:

### 1. GitHub Actions (без ПК)

1. Файлы уже лежат в корне репозитория GitHub.
2. Откройте вкладку **Actions** → **Build Geode Mod** → **Run workflow** (или сборка стартует сама после push).
3. После сборки скачайте артефакт `aapm4n.vibecode.geode` и установите его через Geode.

### 2. На ПК

Нужны Geode SDK и CMake:

```sh
set GEODE_SDK=C:\path\to\geode-sdk   # Windows
export GEODE_SDK=~/geode-sdk          # Linux / macOS
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

Готовый файл: `build/aapm4n.vibecode.geode`.
