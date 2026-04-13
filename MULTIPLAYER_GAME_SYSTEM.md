# MULTIPLAYER GAME SYSTEM - DOCUMENTATION

## Overview
A professional C++ terminal-based multiplayer game dashboard with three simultaneous games running side-by-side in a unified dashboard interface.

---

## System Architecture

### Three Concurrent Games

#### 1. **TANK SHOOTING GAME (LEFT PANEL)**
A competitive 2-player turn-based tank battle game.

**Features:**
- 10x10 battlefield grid with coordinates (1-10)
- Two tanks with 5 HP each
- Dynamic bullet system
- Turn-based gameplay
- Real-time collision detection
- Win condition: Destroy opponent's tank (reduce HP to 0)

**Game Objects:**
- `Tank` structs: Position (x,y), HP, playerID
- `Bullet` structs: Position, direction, owner, active flag
- `TankGame` class: Complete game state management

**Controls:**
```
MOVEMENT:  W/A/S/D (up/left/down/right)
SHOOTING:  I/J/K/L (fire up/left/down/right)
NEXT TURN: SPACE
QUIT GAME: Q
```

**Player Colors:**
- Player 1 (Cyan): Plays first
- Player 2 (Red): Plays second

---

#### 2. **SNAKE & LADDER GAME (CENTER PANEL)**
A classic board game simulation with random dice rolls.

**Features:**
- Simplified 3x8 board view (64-25 range)
- Dice roll system (1-6)
- Ladder positions (^ symbol)
- Snake positions (v symbol)
- Player tracking with real-time position updates
- Two independent players

**Game Flow:**
1. Players take turns
2. Press SPACE to roll dice
3. Player advances by rolled amount
4. Turn passes to other player

**Colors:**
- Green: Player 1
- Yellow: Player 2
- Cyan: Board cells
- Red: Snake positions
- Yellow: Ladder positions

---

#### 3. **MAZE GAME (RIGHT PANEL)**
A single-player maze navigation game with AI opponent.

**Features:**
- ASCII maze with walls (#) and paths (space)
- Single controllable player (P)
- AI opponent (Q)
- Exit point marker (X)
- Move counter
- Alive player counter

**Controls:**
```
MOVEMENT: W/A/S/D (up/left/down/right)
```

**Game Status:**
- Walls: # (impassable)
- Exit: X (destination)
- Player positions tracked in real-time

---

## Technical Implementation

### Core Components

#### 1. **Color Management**
```cpp
enum ConsoleColor { BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, YELLOW, WHITE, ... }
```
- Windows Console API for color rendering
- 16 distinct colors available
- Foreground + Background support
- `SetColor()` and `ResetColor()` functions

#### 2. **Input System**
**Non-Blocking Keyboard Input:**
```cpp
bool kbhit_custom()    // Check if key pressed (non-blocking)
char getch_custom()    // Get pressed key (ASCII)
```
- Uses Windows `INPUT_RECORD` API
- No console mode modification required
- Instant response without blocking main loop

#### 3. **Game Loop Architecture**
```
Main Loop (while systemRunning):
  1. Check for input (non-blocking)
  2. Route input to active games
  3. Update game logic (50ms interval)
  4. Render all 3 panels simultaneously
  5. Sleep to avoid CPU overload
```

#### 4. **Collision Detection**
- **Tank Movement**: Checks bounds and tank-to-tank collision
- **Bullet-Tank Collision**: Real-time hit detection
- **Maze Navigation**: Wall presence check

---

## Display Layout

```
┌──────────────────────────────────────────────────────────────────────────────┐
│        ========== MULTIPLAYER GAME DASHBOARD [TANK|SNAKE|MAZE] ==========   │
├──────────────────┬──────────────────┬──────────────────────────────────────┤
│                  │                  │                                      │
│  [TANK SHOOTING] │ [SNAKES&LADDERS] │  [MAZE ESCAPE]                     │
│                  │                  │                                      │
│  +--------+      │  +----------+    │  +-----+                            │
│  |10x10   |      │  |Board     |    │  |Maze |                            │
│  |Grid    |      │  |View      |    │  |Layout                            │
│  +--------+      │  +----------+    │  +-----+                            │
│                  │                  │                                      │
│  HP Bars         │  Dice Info       │  Player Position                    │
│  Turn Info       │  Player Pos      │  Moves Counter                      │
│  Commands        │  Commands        │  Alive Counter                      │
│                  │                  │                                      │
├──────────────────┴──────────────────┴──────────────────────────────────────┤
│   ================== PRESS Q TO QUIT ANYTIME ==================            │
│   Each game runs independently. Control one, others continue playing.     │
│   Game Status: ACTIVE - Input accepted from any game panel               │
└──────────────────────────────────────────────────────────────────────────────┘
```

---

## Usage Instructions

### Compilation
```bash
cd C:\Users\DELL\OneDrive\Desktop\c++
g++ -o TerminalGameDashboard.exe TerminalGameDashboard_v2.cpp -std=c++17
```

### Execution
```bash
TerminalGameDashboard.exe
```

### Gameplay
1. **Start Game**: Exe launches automatically with all 3 games ready
2. **Input**: Press any control key - it routes to the appropriate game
3. **Switch Focus**: Each input is broadcast to relevant games:
   - W/A/S/D/I/J/K/L → Tank game
   - SPACE → Snake & Tank games
   - U/D/L/R → Maze game
4. **Exit**: Press Q to quit (closes entire system)

---

## Class Definitions

### Tank Game
```cpp
class TankGame {
public:
    Tank player1, player2;           // Both players
    vector<Bullet> bullets;          // Active bullets
    int currentTurn;                 // 1 or 2
    int gameWinner;                  // 0=none, 1 or 2=winner
    bool gameActive;                 // Game state
    
    void HandleInput(char input);    // Process input
    void MoveTank(Tank& tank, int dx, int dy);
    void Fire(Tank& tank, char direction);
    void Update();                   // Update game state
    int GetBulletCount();
};
```

### Tank Structure
```cpp
struct Tank {
    int x, y;                        // Position
    int hp;                          // Hit points (0-5)
    int playerId;                    // 1 or 2
    char lastDirection;              // Last shot direction
    
    bool CanMove(int newX, int newY, Tank& otherTank);
};
```

### Bullet Structure
```cpp
struct Bullet {
    int x, y;                        // Position
    char direction;                  // U/D/L/R
    int owner;                       // Which player fired
    bool active;                     // Still in play
    
    bool Move();                     // Move to next position
};
```

---

## Game Rules

### Tank Shooting
- **Turn System**: Players alternate turns
- **Movement**: 1 cell per command (limited by 10x10 grid)
- **Shooting**: Any direction, bullet travels until edge or collision
- **HP**: Starts at 5, decreases by 1 per hit
- **Win Condition**: Opponent HP ≤ 0
- **Max Bullets**: Multiple bullets can exist simultaneously

### Snake & Ladder
- **Turn System**: Roll dice on your turn
- **Movement**: Auto-advance by dice value
- **Snakes**: One player-specific snake interaction (simplified)
- **Ladders**: One player-specific ladder interaction (simplified)
- **Maximum**: Position capped at 100

### Maze
- **Movement**: W/A/S/D to move player
- **Walls**: Cannot pass through walls (#)
- **Goal**: Navigate to exit (X)
- **Scoring**: Move counter increments

---

## Performance & Optimization

### Render Rate
- **Fixed Update Interval**: 50ms (20 FPS)
- **Input Check**: Every loop iteration (non-blocking)
- **CPU Usage**: Minimal with sleep periods

### Memory Management
- **Dynamic Vectors**: Bullets auto-cleaned when inactive
- **Stack Allocation**: Game objects allocated once
- **No Memory Leaks**: Proper cleanup on exit

---

## Customization Guide

### Change Tank Grid Size
```cpp
// In TankGame class:
// Change loop limits in DrawTankGame()
for (int row = 0; row < 15; row++)  // 15x15 instead of 10x10
```

### Add More Games
```cpp
// 1. Create new game class
class MyGame { /* ... */ };

// 2. Create instance in main()
MyGame myGame;

// 3. Add draw function
void DrawMyGame(MyGame& game) { /* ... */ }

// 4. Add to RenderDashboard()
RenderDashboard(tankGame, snakeGame, mazeGame, myGame);
```

### Change Colors
```cpp
// Modify DrawTankGame() SetColor() calls
SetColor(LIGHT_GREEN);  // Change any color
```

### Modify Tank HP
```cpp
Tank(int px, int py, int player) : x(px), y(py), hp(10), ...  // Set to 10
```

---

## Keyboard Layout Summary

```
Current Input Map:

TANK GAME:
  W=↑  A=←  S=↓  D=→   (Movement)
  I=↑  J=←  K=↓  L=→   (Shoot)
  SPACE = Next Turn
  
SNAKE GAME:
  SPACE = Roll Dice
  
MAZE GAME:
  W=↑  A=←  S=↓  D=→   (Movement)

SYSTEM:
  Q = Quit All
```

---

## Troubleshooting

### Terminal appears empty
- Ensure terminal window is at least 100x35 characters
- Run in fullscreen for best experience

### Input not responding
- Check console focus (click on terminal)
- Verify game is not paused

### Colors look wrong
- Ensure using Windows Terminal or CMD (not WSL)
- Check console color scheme settings

### Game crashes
- Ensure sufficient RAM (minimal requirements)
- Run as Administrator if permission issues

---

## File Structure

```
C:\Users\DELL\OneDrive\Desktop\c++\
├── TerminalGameDashboard_v2.cpp     (Source code)
├── TerminalGameDashboard.exe        (Compiled executable)
└── MULTIPLAYER_GAME_SYSTEM.md       (This documentation)
```

---

## Future Enhancements

1. **Networking**: Multiplayer over TCP/IP
2. **Save/Load**: Game state persistence
3. **Leaderboards**: Score tracking
4. **More Games**: Chess, Checkers, Card games
5. **Sound**: Console beep effects
6. **Animation**: Transition effects
7. **Difficulty Levels**: AI opponents
8. **Statistics**: Game history tracking

---

## License & Credits

Educational project demonstrating:
- Windows Console API
- C++ object-oriented design
- Game loop architecture
- Real-time input handling
- Collision detection systems

---

**Version**: 2.0 (Enhanced with full game logic)  
**Last Updated**: April 11, 2026  
**Status**: Ready for Production
