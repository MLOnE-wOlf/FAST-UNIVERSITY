# 🎵 Music Player Simulation (C CLI)

A lightweight, modular Command-Line Interface (CLI) **Music Player Simulation** written purely in **C**. It models core playback controls, playlist/queue management, playback modes, and simulated audio/timer state in the terminal with clean separation between data structures, playback logic, and CLI rendering.

---

## ✨ Features

- **CLI Playback Controls:** Interactive menu or command loop for **Play**, **Pause**, **Next**, **Previous**, and **Seek** with formatted time display (`MM:SS`).
- **Playlist & Queue Management:** Add, remove, list, and navigate tracks in the active queue.
- **Playback Modes:** Support for **Shuffle** and **Repeat** modes (`Off`, `Repeat All`, `Repeat One`).
- **Simulated Playback State:** Tracks active song index, playback status, elapsed/total duration, and volume/mute state cleanly in memory.
- **Modular C Architecture:** Separates track/playlist data structures, playback state transitions, and terminal UI display into focused source and header files.

---

## 🛠️ Tech Stack

- **Language:** C (C11 / C99 standard)
- **Compiler:** GCC / Clang
- **Build System:** Make (`Makefile`) or direct compiler commands
- **Interface:** Standard I/O (`stdio.h`) terminal UI

---

## 📂 Project Structure

```text
music-player-simulation-c/
├── include/
│   ├── song.h          # Song struct definition and track helpers
│   ├── playlist.h      # Playlist/queue management declarations
│   └── player.h        # Playback state machine and control declarations
├── src/
│   ├── main.c          # Entry point and CLI input loop
│   ├── song.c          # Track creation and time formatting helpers
│   ├── playlist.c      # Add, remove, reorder, and lookup operations
│   └── player.c        # Play, pause, next, prev, seek, shuffle, repeat logic
├── Makefile            # Build automation (optional)
└── README.md           # Project documentation
