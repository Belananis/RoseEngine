# Rose Engine — Игровой движок
[![C++17](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://isocpp.org/)
[![OpenGL](https://img.shields.io/badge/OpenGL-3.3-orange.svg)](https://www.opengl.org/)

## Описание

**Rose Engine** — кроссплатформенный 2D/3D игровой движок на C++17 с OpenGL 3.3.
Модульная архитектура, система компонентов (ECS), поддержка Lua-скриптов,
физический движок, аудиосистема и редактор сцен.

## Возможности

- **Рендеринг**: OpenGL 3.3 Core, 2D/3D, шейдеры GLSL, текстуры, спрайты
- **Математика**: Vec2/3/4, Mat4, Quaternion, Color
- **Сцены и сущности**: ECS-подобная система компонентов
- **Ввод**: Клавиатура, мышь, геймпад
- **Физика**: AABB коллизии, Rigidbody, коллайдеры
- **Аудио**: miniaudio, звуки и фоновая музыка
- **Скриптинг**: Lua через LuaBridge
- **Ассеты**: Загрузка текстур (STB), моделей, скриптов
- **Анимация**: Timeline, blending, states
- **UI**: ImGui-based редактор, UI-компоненты
- **Сеть**: TCP/UDP, клиент/сервер
- **Отладка**: Profiler, DebugDraw, Gizmos

## Требования

- **Компилятор**: MSVC 2019+ / GCC 9+ / Clang 10+
- **CMake**: 3.16+
- **OpenGL**: 3.3+
- **OS**: Windows 10+, Linux

## Сборка

```bash
# Клонирование
git clone <repository-url>
cd Rose

# Создание директории сборки
mkdir build
cd build

# Конфигурация
cmake .. -DCMAKE_BUILD_TYPE=Release

# Сборка
cmake --build . --config Release

# Результат в bin/
```

## Запуск

```bash
# Движок (DLL)
bin\RoseEngine.dll

# Редактор
bin\RoseEditor.exe

# Тесты
bin\Tests.exe
```

## Структура проекта

```
Rose/
├── engine/           # Ядро движка
│   ├── core/         # Базовые утилиты, логирование
│   ├── math/         # Математика (Vec3, Mat4, Quaternion)
│   ├── renderer/     # OpenGL рендерер, шейдеры, текстуры
│   ├── scene/        # Сцены, сущности, компоненты
│   ├── event/        # Система событий
│   ├── input/        # Клавиатура, мышь
│   ├── physics/      # Физический движок
│   ├── audio/        # Аудиосистема
│   ├── animation/    # Анимации
│   ├── ui/           # Пользовательский интерфейс
│   ├── scripting/    # Lua интеграция
│   ├── networking/   # Сетевые возможности
│   └── window/       # Управление окном (GLFW)
├── editor/           # Редактор сцен
├── plugins/          # Плагины
├── tests/            # Юнит-тесты
├── third_party/      # Внешние зависимости
└── assets/           # Ресурсы проекта
```

## Пример использования

```cpp
#include "engine/Application.h"

class MyGame : public Engine::Application
{
protected:
    bool OnInit() override
    {
        Entity player = CreateEntity("Player");
        return true;
    }

    void OnUpdate(float dt) override
    {
        if (GetInput().IsKeyPressed(KeyCode::Escape))
            Close();
    }

    void OnRender() override
    {
        // Отрисовка объектов
    }
};

CREATE_APPLICATION(MyGame)
```

## Лицензия

MIT License — см. файл [LICENSE](LICENSE)

## Автор

Rose Engine Team, 2026
