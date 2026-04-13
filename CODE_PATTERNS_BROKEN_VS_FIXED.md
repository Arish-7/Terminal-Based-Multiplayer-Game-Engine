# CODE PATTERNS - BROKEN VS FIXED (Side-by-side comparison)

## PATTERN 1: FLICKERING OUTPUT

### ❌ BROKEN CODE (Flickers)
```cpp
void renderFrame() {
    cout << header << "\n";      // Output 1 - FLICKER 1
    cout << "==========\n";       // Output 2 - FLICKER 2
    cout << gameState << "\n";    // Output 3 - FLICKER 3
    cout << playerInfo << "\n";   // Output 4 - FLICKER 4
    cout << "==========\n";       // Output 5 - FLICKER 5
}

while(true) {
    renderFrame();  // Renders every iteration
    // 5 cout calls per iteration = flicker
}
```

### ✅ FIXED CODE (Smooth)
```cpp
class ScreenBuffer {
    stringstream buffer;
    
    void AddLine(const string& line) {
        buffer << line << "\n";
    }
    
    void Render() {
        cout << buffer.str();  // ONE output - NO FLICKER
        cout.flush();
    }
};

void renderFrame(const GameData& data) {
    ScreenBuffer sb;
    sb.AddLine(header);
    sb.AddLine("==========");
    sb.AddLine(data.state);
    sb.AddLine(playerInfo);
    sb.AddLine("==========");
    sb.Render();  // ONE cout call = ATOMIC
}

while(true) {
    if (stateChanged) {
        renderFrame();  // Only when state changes
    }
}
```

**Difference**: From 5 cout calls/frame to 1 cout call = NO FLICKER

---

## PATTERN 2: OVERLAPPING TEXT

### ❌ BROKEN CODE (Overlaps)
```cpp
void render() {
    // No clearing - previous frame still visible
    cout << "Frame 1";
    cout << "Frame 2 (overlaps Frame 1)";
}

while(true) {
    render();  // Each frame overlaps previous
    Sleep(1);
}
```

Output:
```
Frame 1Frame 2 (overwrites)
Frame 1Frame 2 (overlaps grow)
```

### ✅ FIXED CODE (Clean)
```cpp
void render(const GameData& data) {
    ClearScreen();  // CRITICAL: Clear first!
    
    cout << buildHeader();
    cout << buildContent(data);
    cout << buildFooter();
}

while(true) {
    if (stateChanged) {
        render(gameData);
        stateChanged = false;
    }
    Sleep(100);
}
```

Output:
```
[Clean frame 1]
[Fresh clean frame 2]
[Clean frame 3]
```

**Difference**: From overlapping text to clean frames

---

## PATTERN 3: UNCONTROLLED LOOPING

### ❌ BROKEN CODE (Chaotic)
```cpp
while(true) {  // No exit condition!
    ProcessInput();         // EVERY iteration
    UpdateLogic();          // EVERY iteration
    render();               // EVERY iteration (too fast!)
    // No control over timing
}
```

Issues:
- Infinite loop
- CPU at 100%
- Updates happen randomly
- Rendering uncontrolled

### ✅ FIXED CODE (Controlled)
```cpp
enum GameState { WAITING, PLAYER_TURN, UPDATE, GAME_OVER };

while(serverRunning) {  // Exit condition
    // Step 1: Input ONCE
    if (!inputQueue.empty()) {
        engine.ProcessPlayerAction(inputQueue.pop());  // ONCE
    }
    
    // Step 2: Update ONCE per state change
    if (engine.StateChanged()) {
        engine.UpdateGameLogic();  // ONCE
    }
    
    // Step 3: Render ONCE per state change
    engine.Render();  // ONCE
    
    // Step 4: Throttle
    Sleep(100);  // Controlled timing
    
    // Step 5: Check exit
    if (engine.GetState() == GAME_OVER) {
        serverRunning = false;
    }
}
```

Benefits:
- Defined exit condition
- Each operation ONCE per requirement
- CPU stays low
- Predictable behavior

---

## PATTERN 4: CLIENT RENDERING

### ❌ BROKEN CODE (Desynchronized)
```cpp
// Server
void ServerLoop() {
    while(true) {
        update();
        if (random() % 5 == 0) {  // Random sending!
            send_to_client(gameState);
        }
    }
}

// Client
void ClientLoop() {
    while(true) {
        render();              // Renders every time
        if (kbhit()) input();  // Input check
        // Not waiting for server!
    }
}
```

Issues:
- Server sends randomly
- Client renders independently
- Often out of sync
- Wasted CPU on redundant renders

### ✅ FIXED CODE (Synchronized)
```cpp
// Server - Always send on state change
void ServerGameLoop() {
    while(serverRunning) {
        ProcessInput();
        if (stateChanged) {
            UpdateLogic();
            send_to_all_clients(gameState);  // ALWAYS on update
            stateChanged = false;
        }
        Sleep(100);
    }
}

// Client - Render only on receive
void ClientGameLoop() {
    while(clientRunning) {
        // Only update on server data
        if (RecvFromServer(gameState)) {  // Blocking receive
            gameState.updated = true;
        }
        
        // Only render if updated
        if (gameState.updated) {
            Render(gameState);
            gameState.updated = false;
        }
        
        ProcessLocalInput();
        Sleep(100);
    }
}
```

Benefits:
- Server sends ALWAYS on update
- Client waits for updates
- Perfect synchronization
- No wasted renders

---

## PATTERN 5: STATE MACHINE VS NO STATE

### ❌ BROKEN CODE (No State)
```cpp
while(true) {
    // Everything mixed together, no clear flow
    if (someCondition) {
        UpdateTankPosition();
        Render();
    }
    if (otherCondition) {
        UpdateSnakeBoard();
        Render();
    }
    if (randomCondition) {
        UpdateMaze();
        Render();
    }
    // Hard to understand what state we're in
}
```

Issues:
- Unclear game flow
- Multiple renders per frame
- Hard to debug
- State is undefined

### ✅ FIXED CODE (State Machine)
```cpp
enum GameState {
    WAITING,       // No players yet
    PLAYER_TURN,   // Player input phase
    UPDATE,        // Logic update phase
    GAME_OVER      // Game finished
};

class GameEngine {
    GameState currentState;
    bool stateChanged;
    
    void HandleInput() {
        if (currentState == PLAYER_TURN) {
            ProcessAction();
            currentState = UPDATE;
            stateChanged = true;
        }
    }
    
    void UpdateLogic() {
        if (currentState == UPDATE) {
            SimulateGame();
            // Check win condition
            if (GameWon()) {
                currentState = GAME_OVER;
            } else {
                currentState = PLAYER_TURN;
            }
            stateChanged = true;
        }
    }
    
    void Render() {
        if (!stateChanged) return;  // Don't render if nothing changed
        
        DrawGameState();
        stateChanged = false;
    }
};

while(serverRunning) {
    engine.HandleInput();
    engine.UpdateLogic();
    engine.Render();
    Sleep(100);
}
```

Benefits:
- Clear game flow
- Single render per state change
- Easy to debug
- Predictable behavior

---

## PATTERN 6: DOUBLE BUFFERING (CRITICAL)

### ❌ BROKEN CODE (Direct output - flickers)
```cpp
void DrawGame() {
    // Each line is a separate output
    cout << "Line 1\n";        // Output buffer 1
    cout << "Line 2\n";        // Output buffer 2
    cout << "Line 3\n";        // Output buffer 3
    cout << "Line 4\n";        // Output buffer 4
    // 4 separate writes to console = FLICKER
}
```

### ✅ FIXED CODE (Buffered output - smooth)
```cpp
class ScreenBuffer {
    stringstream buffer;
    
public:
    void Clear() {
        buffer.str("");
        buffer.clear();
    }
    
    void AddLine(const string& line) {
        buffer << line << "\n";
    }
    
    void Render() {
        ClearScreen();  // Clear console first
        cout << buffer.str();  // Single atomic write
        cout.flush();  // Guarantee delivery
    }
};

// Usage
void DrawGame() {
    ScreenBuffer sb;
    sb.Clear();
    sb.AddLine("Line 1");
    sb.AddLine("Line 2");
    sb.AddLine("Line 3");
    sb.AddLine("Line 4");
    sb.Render();  // ONE console write = NO FLICKER
}
```

**Visualization:**
```
BEFORE (4 flicker points):
│ Line 1 │─┐
│        │ ├─→ Output 1 (flicker visible)
│ Line 1  │─┐
│Line 2   │ ├─→ Output 2 (flicker visible)
│ Line 1   │─┐
│Line 2    │ ├─→ Output 3 (flicker visible)
│Line 3    │
│ Line 1    │─┐
│Line 2     │ ├─→ Output 4 (flicker visible)
│Line 3     │
│Line 4     │

AFTER (1 atomic output):
Buffer built in memory
└─→ cout << entire buffer (ONE operation)
    No flicker - instant display
```

---

## PATTERN 7: CPU THROTTLING

### ❌ BROKEN CODE (CPU hogged)
```cpp
while(true) {
    ProcessFrame();
    // No delay - loop runs 1000+ times/second
    // CPU = 100%
}
```

### ✅ FIXED CODE (CPU managed)
```cpp
while(true) {
    if (stateChanged) {
        ProcessFrame();
        stateChanged = false;
    }
    Sleep(100);  // 10 FPS maximum, controlled
    // CPU < 5%
}
```

CPU Usage Comparison:
```
BEFORE:
 CPU(%)
 100    ▓▓▓▓▓▓▓▓▓▓ Wasted cycles
 50     ▓▓▓▓
  0     |────────────────
        Time →

AFTER:
 CPU(%)
 100    
 50     ▓  ▓  ▓  ▓  ▓  Only when needed
  0     |────────────────
        Time →
```

---

## PATTERN 8: MEMORY EFFICIENCY

### ❌ BROKEN CODE (Allocates in loop)
```cpp
while(true) {
    vector<string> tempLines;  // Allocate EVERY iteration
    tempLines.push_back("Data");
    cout << tempLines[0];
    // Deallocate EVERY iteration = overhead
}
```

### ✅ FIXED CODE (Allocate once)
```cpp
vector<string> gameLines;  // ONCE outside loop

while(true) {
    gameLines.clear();  // Reuse same memory
    gameLines.push_back("Data");
    cout << gameLines[0];
    Sleep(100);
}
// gameLines deallocated at end
```

---

## PATTERN 9: ERROR RECOVERY

### ❌ BROKEN CODE (No recovery)
```cpp
while(true) {
    if (recv(socket, data, size, 0) == SOCKET_ERROR) {
        // Crash or infinite loop
    }
}
```

### ✅ FIXED CODE (Handled gracefully)
```cpp
while(serverRunning) {
    int result = recv(socket, data, size, 0);
    
    if (result == SOCKET_ERROR) {
        int error = WSAGetLastError();
        if (error == WSAECONNRESET) {
            client.Disconnect();
            // Handle gracefully
        }
    } else if (result > 0) {
        ProcessData(data);
    }
    Sleep(100);
}
```

---

## PATTERN 10: CONDITIONAL EXECUTION

### ❌ BROKEN CODE (Always executes)
```cpp
while(true) {
    UpdatePlayerPosition();  // Every iteration (wasteful)
    UpdateEnemies();         // Every iteration (wasteful)
    UpdateProjectiles();     // Every iteration (wasteful)
    Render();               // Every iteration (flickers)
    Sleep(1);               // Tiny delay doesn't help
}
```

### ✅ FIXED CODE (Only when needed)
```cpp
bool stateChanged = false;

while(true) {
    if (ProcessInput()) {
        stateChanged = true;  // Input detected
    }
    
    if (stateChanged) {
        UpdatePlayerPosition();  // ONCE per input
        UpdateEnemies();         // ONCE per state
        UpdateProjectiles();     // ONCE per state
        Render();               // ONCE per change
        stateChanged = false;    // Mark rendered
    }
    
    Sleep(100);  // Controlled timing
}
```

---

## SUMMARY TABLE

| Issue | Broken Pattern | Fixed Pattern | Result |
|-------|---|---|---|
| **Flicker** | Multiple cout | Single stringstream | ✅ Smooth |
| **Overlap** | No ClearScreen | ClearScreen first | ✅ Clean |
| **CPU** | No Sleep | Sleep(100) | ✅ ~2% usage |
| **Loop** | while(true) | while(running) | ✅ Controlled |
| **Render** | Every iteration | On state change | ✅ Efficient |
| **Memory** | Allocate loop | Allocate once | ✅ No waste |
| **Sync** | Independent | Server-driven | ✅ Perfect |
| **Error** | No handling | Try-catch + check | ✅ Robust |

---

**Apply ALL 10 patterns for production-ready terminal UI!**
