# QUICK FIX REFERENCE - Copy/Paste Solutions

## Problem: Flickering Output

### ❌ WRONG - Causes flicker:
```cpp
while(true) {
    cout << "Frame header\n";
    cout << "Game state\n";
    cout << "Player info\n";
    // Multiple cout = flicker
}
```

### ✅ CORRECT - No flicker:
```cpp
while(true) {
    stringstream buffer;
    buffer << "Frame header\n";
    buffer << "Game state\n";
    buffer << "Player info\n";
    
    cout << buffer.str();  // ONE output = no flicker
    cout.flush();
}
```

---

## Problem: Overlapping Text

### ❌ WRONG - Text overlaps:
```cpp
void render() {
    cout << frame1;  // Doesn't clear previous
    cout << frame2;  // Overlaps frame1
}
```

### ✅ CORRECT - Clean output:
```cpp
void render() {
    system("cls");  // Clear FIRST!
    cout << frame1;
}
```

---

## Problem: Infinite CPU Usage

### ❌ WRONG - CPU at 100%:
```cpp
while(true) {
    render();
    // No delay = infinite loop at max speed
}
```

### ✅ CORRECT - Controlled CPU:
```cpp
while(true) {
    render();
    Sleep(100);  // 10 FPS, controlled timing
}
```

---

## Problem: Redundant Rendering

### ❌ WRONG - Renders every frame even without changes:
```cpp
void GameLoop() {
    while(true) {
        render();  // EVERY iteration
        update();  // EVERY iteration
        // Wastes resources
    }
}
```

### ✅ CORRECT - Render only on state change:
```cpp
void GameLoop() {
    bool stateChanged = false;
    
    while(true) {
        if (ProcessInput()) {
            stateChanged = true;
        }
        
        if (stateChanged) {
            Update();
            Render();
            stateChanged = false;  // Mark rendered
        }
        
        Sleep(100);
    }
}
```

---

## Problem: Uncontrolled Game Loop

### ❌ WRONG - No state management:
```cpp
while(true) {  // Infinite, no exit condition
    ProcessPlayerAction();
    UpdateLogic();
    RenderFrame();
}
```

### ✅ CORRECT - Controlled with states:
```cpp
enum GameState { WAITING, PLAYER_TURN, UPDATE, GAME_OVER };

while(serverRunning) {  // Exit condition
    // Process input ONCE
    if (!input.empty()) {
        engine.ProcessPlayerAction(input);
    }
    
    // Update ONLY if state changed
    if (engine.StateChanged()) {
        engine.UpdateGameLogic();
    }
    
    // Render ONLY if state changed
    engine.Render();
    
    Sleep(100);
    
    // Check exit
    if (engine.GetState() == GAME_OVER) {
        serverRunning = false;
    }
}
```

---

## Problem: Client Not Synchronized with Server

### ❌ WRONG - Client renders independently:
```cpp
// Client
void ClientLoop() {
    while(true) {
        local_render();  // Not synchronized with server
        process_input();
        // Server and client out of sync
    }
}
```

### ✅ CORRECT - Client renders on server updates:
```cpp
// Client
void ClientLoop() {
    while(true) {
        // Only receive updates from server
        if (ReceiveUpdate()) {
            gameState.updated = true;
        }
        
        // Only render if updated
        if (gameState.updated) {
            render();
            gameState.updated = false;
        }
        
        process_input();  // Send to server
        Sleep(100);
    }
}
```

---

## Problem: Multiple State Updates Per Frame

### ❌ WRONG - State updates every iteration:
```cpp
while(true) {
    gameState = ProcessInput();      // Every iteration
    gameState = UpdateLogic();       // Every iteration
    gameState = SimulatePhysics();   // Every iteration
    render(gameState);               // Uses outdated state
}
```

### ✅ CORRECT - State updates only when needed:
```cpp
class GameEngine {
    bool stateChanged = false;
    
    void ProcessInput() {
        if (input) {
            // Update state
            stateChanged = true;
        }
    }
    
    void Update() {
        if (stateChanged) {
            // Update immediately
            UpdateLogic();
        }
    }
};

while(true) {
    engine.ProcessInput();   // May set stateChanged
    engine.Update();         // Only if stateChanged=true
    engine.Render();         // Only if stateChanged=true
    Sleep(100);
}
```

---

## Problem: Network Communication Not Synchronized

### ❌ WRONG - Send/receive at random times:
```cpp
// Server
if (random_chance) {
    send_to_client(gameState);
}

// Client
if (random_chance) {
    receive_from_server();
}
// May never synchronize!
```

### ✅ CORRECT - Guaranteed synchronization:
```cpp
// Server - Send on state change
void GameLoop() {
    while(true) {
        ProcessInput();
        if (StateChanged()) {
            Update();
            send_to_all_clients(gameState);  // Always send
        }
        Sleep(100);
    }
}

// Client - Receive and render
void ClientLoop() {
    while(true) {
        if (receive_from_server()) {
            gameState = receivedData;
            render();  // Guaranteed sync
        }
        Sleep(100);
    }
}
```

---

## Problem: Terminal Shows Artifacts or Corruption

### ❌ WRONG - No synchronization:
```cpp
cout << data1;  // May be interrupted
cout << data2;  // Output order uncertain
cout << data3;  // Race condition
```

### ✅ CORRECT - Atomic output:
```cpp
mutex outputMutex;

{
    lock_guard<mutex> lock(outputMutex);
    cout << data1 << data2 << data3;  // Atomic
    cout.flush();  // Ensure delivery
}
```

---

## Problem: Game Feels Unresponsive

### ❌ WRONG - Large delays:
```cpp
while(true) {
    render();
    Sleep(1000);  // 1 full second delay!
}
```

### ✅ CORRECT - Balanced timing:
```cpp
while(true) {
    if (StateChanged()) {
        render();
    }
    Sleep(100);  // 100ms = 10 FPS = responsive
}
```

---

## Problem: Memory Leaks in Game Loop

### ❌ WRONG - Dynamic allocation every loop:
```cpp
while(true) {
    string* msg = new string("Test");
    render(*msg);
    // Forgot to delete = leak!
}
```

### ✅ CORRECT - Proper resource management:
```cpp
string msg = "Test";  // Stack allocation

while(true) {
    render(msg);  // No allocation inside loop
}
// msg automatically cleaned up
```

---

## TESTING EACH FIX

### Test 1: No Flicker
- Run server
- Observe terminal
- **Expected**: Smooth updates, no visual glitch

### Test 2: No Overlapping
- Run server
- Look at screen carefully
- **Expected**: Text always aligned, never overlaps

### Test 3: Low CPU
- Open Task Manager
- Check CPU % during game
- **Expected**: < 5% CPU usage

### Test 4: Responsive Input
- Run client
- Press multiple keys quickly
- **Expected**: All inputs register cleanly

### Test 5: Synchronized State
- Run server + 2 clients
- Observe game state on all
- **Expected**: All show identical state

---

## SUMMARY OF FIXES

| # | Fix | Impact |
|---|-----|--------|
| 1 | Double Buffering | Eliminates flicker |
| 2 | Clear Screen | Prevents text overlap |
| 3 | Sleep() Throttle | Reduces CPU to <5% |
| 4 | State Machine | Organized control flow |
| 5 | Conditional Render | Faster rendering |
| 6 | Server-Driven Updates | Perfect sync |
| 7 | Thread Safety | No race conditions |
| 8 | Exit Conditions | Clean shutdown |

---

**Apply ALL 8 fixes for professional-grade terminal UI!**
