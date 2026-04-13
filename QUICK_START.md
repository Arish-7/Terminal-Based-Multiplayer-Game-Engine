# QUICK START GUIDE - Multiplayer Game System

## Compile & Run

```bash
g++ -o TerminalGameDashboard.exe TerminalGameDashboard_v2.cpp -std=c++17
TerminalGameDashboard.exe
```

---

## Game Controls Cheat Sheet

### TANK SHOOTING GAME (LEFT)
```
┌─────────────────────────────────────┐
│  MOVE TANK        FIRE BULLET       │
│  W = UP           I = UP            │
│  A = LEFT         J = LEFT          │
│  S = DOWN         K = DOWN          │
│  D = RIGHT        L = RIGHT         │
│                                     │
│  SPACE = End Turn / Next Turn       │
│  Q = Quit Game                      │
└─────────────────────────────────────┘
```

**Objective**: Destroy opponent's tank (5 HP)
- Movement: 1 cell per command
- Bullets: Travel until hit wall or tank
- Win: Reduce opponent HP to 0

---

### SNAKE & LADDER GAME (CENTER)
```
┌─────────────────────────────────────┐
│                                     │
│  SPACE = ROLL DICE (1-6)            │
│                                     │
│  Advance by rolled amount           │
│  Avoid snakes, climb ladders        │
│  First to position 100 wins         │
│                                     │
│  Q = Quit Game                      │
└─────────────────────────────────────┘
```

**Objective**: Reach position 100 first
- Fully automatic movement
- Turn-based
- Position tracked in real-time

---

### MAZE GAME (RIGHT)
```
┌─────────────────────────────────────┐
│  NAVIGATE MAZE                      │
│  W = UP                             │
│  A = LEFT                           │
│  S = DOWN                           │
│  D = RIGHT                          │
│                                     │
│  Reach 'X' (exit)                   │
│  Avoid walls '#'                    │
│  Move counter tracks progress       │
│                                     │
│  Q = Quit Game                      │
└─────────────────────────────────────┘
```

**Objective**: Navigate from P to X
- Real-time maze exploration
- Wall collision detection
- Move counter

---

## Game Status Display

Each panel shows:

### TANK GAME
```
┌─────────────────┐
│ [TANK SHOOTING] │
├─────────────────┤
│  10x10 Grid     │
│  +Coordinates   │
│  +Player Tanks  │
│  +Bullets       │
│  +HP Bars       │
│  +Turn Info     │
│  +Command Help  │
└─────────────────┘
```

### SNAKE GAME
```
┌─────────────────┐
│ [SNAKES&LADDER] │
├─────────────────┤
│  Simplified     │
│  Board View     │
│  +Player Pos    │
│  +Dice Roll     │
│  +Turn Tracker  │
│  +Command Help  │
└─────────────────┘
```

### MAZE GAME
```
┌─────────────────┐
│  [MAZE ESCAPE]  │
├─────────────────┤
│  ASCII Maze     │
│  +Walls         │
│  +Paths         │
│  +Players       │
│  +Exit (X)      │
│  +Stats (moves) │
│  +Command Help  │
└─────────────────┘
```

---

## Multi-Game Input System

**Smart Input Routing:**
- `W/A/S/D` → Tank movement + Maze movement
- `I/J/K/L` → Tank shooting only
- `SPACE` → Tank turn + Snake dice roll
- `U/D/L/R` → Maze directional backup
- `Q` → Emergency quit (all games)

**All Three Games Run Simultaneously:**
- Independent game states
- Real-time display updates
- Non-blocking input processing
- Each game updates at 20 FPS

---

## Winning Conditions

### TANK
```
✓ Reduce opponent HP to 0
✗ Get hit 5 times
Display: "P1 WON!" or "P2 WON!"
```

### SNAKE
```
✓ Reach position 100 first
✗ Opponent reaches first
Display: "P1 WON!" or "P2 WON!"
```

### MAZE
```
✓ Navigate to exit 'X'
✓ Track your moves
✗ Get stuck in maze
Display: Real-time position & move count
```

---

## Tips & Tricks

### TANK GAME
- Tank movement is 1 cell per command (can't waste turns)
- Plan your shots - bullets can be blocked by wall edges
- Use terrain to your advantage
- Mix movement and shooting strategically

### SNAKE GAME
- Purely luck-based (RNG dice rolls)
- Can have multiple snakes/ladders on board
- Turn ends automatically after roll
- Watch opponent's position

### MAZE GAME
- Explore carefully - walls form maze pattern
- Track moves to beat your score
- Use WASD for most responsive movement
- Exit at bottom-right corner

---

## Common Issues & Solutions

| Issue | Solution |
|-------|----------|
| Input not working | Ensure focus on terminal window |
| Display scrambled | Make window larger (100x35+) |
| Game too fast | Normal - all 3 run simultaneously |
| Can't see panel | Scroll or maximize terminal |
| Colors wrong | Use Windows Terminal or CMD, not WSL |
| Lag/stutter | Close other applications |

---

## System Requirements

- **OS**: Windows 7 or later
- **Compiler**: GCC/MinGW with C++17 support
- **Terminal**: Windows Command Prompt or PowerShell
- **RAM**: 10 MB (minimal)
- **Display**: 100x35 minimum terminal size

---

## File Reference

| File | Purpose |
|------|---------|
| `TerminalGameDashboard_v2.cpp` | Complete source code |
| `TerminalGameDashboard.exe` | Compiled executable |
| `MULTIPLAYER_GAME_SYSTEM.md` | Full documentation |
| `QUICK_START.md` | This file |

---

## Code Structure Summary

```
TerminalGameDashboard_v2.cpp
├── Game Classes
│   ├── TankGame (with Tank, Bullet structs)
│   ├── SnakeLadderGame
│   └── MazeGame
├── Color Management
│   ├── enum ConsoleColor
│   ├── SetColor()
│   └── ResetColor()
├── Rendering Functions
│   ├── DrawTankGame()
│   ├── DrawSnakeLadderGame()
│   ├── DrawMazeGame()
│   ├── DrawFrame()
│   ├── DrawHeader()
│   ├── DrawFooter()
│   └── RenderDashboard()
├── Input Handling
│   ├── kbhit_custom()
│   └── getch_custom()
└── Main Game Loop
    ├── Input routing
    ├── Game updates (50ms)
    └── Display rendering
```

---

**Version**: 2.0 - Interactive with Full Game Logic  
**Status**: Ready to Play  
**Last Updated**: April 11, 2026

Enjoy the multiplayer terminal gaming experience!
