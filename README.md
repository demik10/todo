# todo

![C++](https://img.shields.io/badge/C++-17-blue.svg)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20Linux-lightgrey)
![License](https://img.shields.io/badge/license-MIT-green)

A terminal TODO list written in C++ with priorities, categories, deadlines, filters and JSON storage.  
Colorful ANSI output, cross-platform.

---

## Features

- Add, list, complete and delete tasks
- Priorities: `!high`, `!low`, or default
- Categories: `#home`, `#work`, `#study`, ...
- Deadlines: `@YYYY-MM-DD`
- Filters: `#category`, `!high`, `!low`, `done`, `todo`, `today`, `overdue`
- Progress bar showing completion percentage
- Saves tasks to `todo.json` next to the executable
- Cross-platform: works on Windows and Linux

---

## Commands

| Command | Description |
|---------|-------------|
| `add <text> [!high\|!low] [#category] [@YYYY-MM-DD]` | Add a task |
| `list [filter]` | Show tasks (optionally filtered) |
| `done <n>` | Mark task n as done |
| `del <n>` | Delete task n |
| `clear` | Clear all tasks |
| `help` | Show commands |
| `exit` | Exit |

### Filters for `list`

- `#category` — filter by category
- `!high` / `!low` — filter by priority
- `done` / `todo` — completed / not completed
- `today` — tasks due today
- `overdue` — overdue tasks (shown in red)

---

## Build (Windows)

Requires MinGW-w64 (or MSYS2):

```bash
g++ todo.cpp -o todo.exe -std=c++17 -pthread
./todo.exe
```

## Build (Linux)

```bash
g++ todo.cpp - todo -std=c++17 -pthread
./todo
```
