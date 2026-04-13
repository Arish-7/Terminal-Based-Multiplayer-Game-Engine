#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <thread>
#include <conio.h>
#include <algorithm>

using namespace std;

// Color constants
#define COLOR_BLACK         0
#define COLOR_BLUE          1
#define COLOR_GREEN         2
#define COLOR_CYAN          3
#define COLOR_RED           4
#define COLOR_MAGENTA       5
#define COLOR_YELLOW        6
#define COLOR_WHITE         7
#define COLOR_GRAY          8
#define COLOR_LIGHT_BLUE    9
#define COLOR_LIGHT_GREEN   10
#define COLOR_LIGHT_CYAN    11
#define COLOR_LIGHT_RED     12
#define COLOR_LIGHT_MAGENTA 13
#define COLOR_LIGHT_YELLOW  14
#define COLOR_BRIGHT_WHITE  15

// Game States
enum GameState {
    STATE_WAITING,
    STATE_PLAYER_TURN,
    STATE_UPDATE,
    STATE_GAME_OVER
};

// Player structure
struct Player {
    string name;
    int posX, posY;
    int hp, maxHp;
    int score;
    char symbol;
    bool alive;
};

// Screen buffer for double buffering
class ScreenBuffer {
private:
    stringstream buffer;
    
public:
    void Clear() {
        buffer.str("");
        buffer.clear();
    }
    
    void AddLine(const string& line) {
        buffer << line << "\n";
    }
    
    void AddLines(const vector<string>& lines) {
        for (const auto& line : lines) {
            buffer << line << "\n";
        }
    }
    
    string GetBuffer() const {
        return buffer.str();
    }
};

// Render system
class RenderSystem {
public:
    static void SetColor(int foreground, int background = 0) {
        SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 
                               (background * 16) + foreground);
    }
    
    static void ResetColor() {
        SetColor(COLOR_WHITE, COLOR_BLACK);
    }
    
    static void ClearScreen() {
        system("cls");
    }
};

// Game Engine
class GameEngine {
private:
    vector<Player> players;
    GameState currentState;
    bool stateChanged;
    int frameCount;
    int totalFrames;
    string lastAction;
    int currentPlayerIndex;
    
public:
    GameEngine() : currentState(STATE_WAITING), stateChanged(true), 
                   frameCount(0), totalFrames(100), lastAction("START"),
                   currentPlayerIndex(0) {
        InitializePlayers();
    }
    
    void InitializePlayers() {
        players.clear();
        
        Player p1;
        p1.name = "Player_1";
        p1.posX = 5;
        p1.posY = 6;
        p1.hp = 5;
        p1.maxHp = 5;
        p1.score = 0;
        p1.symbol = 'P';
        p1.alive = true;
        players.push_back(p1);
        
        Player p2;
        p2.name = "Player_2";
        p2.posX = 15;
        p2.posY = 6;
        p2.hp = 5;
        p2.maxHp = 5;
        p2.score = 0;
        p2.symbol = 'E';
        p2.alive = true;
        players.push_back(p2);
        
        currentState = STATE_PLAYER_TURN;
        stateChanged = true;
    }
    
    void ProcessPlayerInput(char input) {
        if (currentState != STATE_PLAYER_TURN) return;
        
        stateChanged = true;
        input = tolower(input);
        
        Player& currentPlayer = players[currentPlayerIndex];
        
        switch (input) {
            case 'w':
                if (currentPlayer.posY > 0) {
                    currentPlayer.posY--;
                    lastAction = "MOVE_UP";
                }
                break;
            case 's':
                if (currentPlayer.posY < 15) {
                    currentPlayer.posY++;
                    lastAction = "MOVE_DOWN";
                }
                break;
            case 'a':
                if (currentPlayer.posX > 0) {
                    currentPlayer.posX--;
                    lastAction = "MOVE_LEFT";
                }
                break;
            case 'd':
                if (currentPlayer.posX < 20) {
                    currentPlayer.posX++;
                    lastAction = "MOVE_RIGHT";
                }
                break;
            case ' ':
                currentPlayer.score += 10;
                lastAction = "ATTACK";
                break;
            case 'h':
                if (currentPlayer.hp < currentPlayer.maxHp) {
                    currentPlayer.hp++;
                }
                lastAction = "HEAL";
                break;
            case 'q':
                currentState = STATE_GAME_OVER;
                lastAction = "QUIT";
                return;
        }
        
        // Move to next player
        currentPlayerIndex = (currentPlayerIndex + 1) % players.size();
        currentState = STATE_UPDATE;
    }
    
    void UpdateGameLogic() {
        if (currentState != STATE_UPDATE) return;
        
        stateChanged = true;
        
        // Simulate some game logic
        for (auto& player : players) {
            if (player.hp > 0 && rand() % 100 > 70) {
                player.hp = max(0, player.hp - 1);
                player.score += 5;
            }
        }
        
        // Check win condition
        int aliveCount = 0;
        for (const auto& player : players) {
            if (player.hp > 0) aliveCount++;
        }
        
        if (aliveCount <= 0 || frameCount >= totalFrames) {
            currentState = STATE_GAME_OVER;
        } else {
            currentState = STATE_PLAYER_TURN;
        }
        
        frameCount++;
    }
    
    void Render() {
        if (!stateChanged) return;
        
        RenderSystem::ClearScreen();
        ScreenBuffer buffer;
        
        // Header
        vector<string> header;
        header.push_back("================== STANDALONE TERMINAL GAME ==================");
        header.push_back("Status: PLAYING | Frame: " + to_string(frameCount) + "/" + to_string(totalFrames));
        header.push_back("=============================================================");
        buffer.AddLines(header);
        
        // Game state info
        buffer.AddLine("");
        buffer.AddLine("+----------- GAME STATE INFO -----------+");
        buffer.AddLine("| State: " + GetStateName() + "");
        buffer.AddLine("| Current Player: " + to_string(currentPlayerIndex + 1) + " / " + to_string(players.size()));
        buffer.AddLine("| Frame: " + to_string(frameCount));
        buffer.AddLine("| Last Action: " + lastAction);
        buffer.AddLine("+---------------------------------------+");
        
        // Player panels
        buffer.AddLine("");
        for (size_t i = 0; i < players.size(); i++) {
            const Player& p = players[i];
            buffer.AddLine("+--------- " + p.name + " ---------+");
            buffer.AddLine("| Position: (" + to_string(p.posX) + ", " + to_string(p.posY) + ")");
            buffer.AddLine("| HP: " + to_string(p.hp) + "/" + to_string(p.maxHp) + "  Score: " + to_string(p.score));
            buffer.AddLine("| Status: " + (p.hp > 0 ? string("ALIVE") : string("DEAD")));
            buffer.AddLine("+-------------------------------------------+");
            buffer.AddLine("");
        }
        
        // Controls
        buffer.AddLine("CONTROLS:");
        buffer.AddLine("[W]Up  [S]Down  [A]Left  [D]Right");
        buffer.AddLine("[SPACE]Attack  [H]Heal  [Q]Quit");
        buffer.AddLine("=============================================================");
        
        cout << buffer.GetBuffer();
        cout.flush();
        
        stateChanged = false;
    }
    
    string GetStateName() const {
        switch (currentState) {
            case STATE_WAITING: return "WAITING";
            case STATE_PLAYER_TURN: return "PLAYER_TURN";
            case STATE_UPDATE: return "UPDATE";
            case STATE_GAME_OVER: return "GAME_OVER";
            default: return "UNKNOWN";
        }
    }
    
    GameState GetState() const {
        return currentState;
    }
    
    bool IsGameOver() const {
        return currentState == STATE_GAME_OVER;
    }
    
    string GetWinner() const {
        int maxScore = -1;
        string winner = "DRAW";
        
        for (const auto& p : players) {
            if (p.score > maxScore) {
                maxScore = p.score;
                winner = p.name;
            }
        }
        
        return winner;
    }
};

// Input handler (non-blocking)
char GetNonBlockingInput() {
    if (_kbhit()) {
        return _getch();
    }
    return '\0';
}

// Main game
int main() {
    system("mode con: cols=100 lines=35");
    RenderSystem::SetColor(COLOR_LIGHT_GREEN, COLOR_BLACK);
    
    cout << "Initializing Standalone Terminal Game...\n";
    Sleep(1000);
    
    GameEngine engine;
    bool gameRunning = true;
    
    RenderSystem::ClearScreen();
    
    while (gameRunning) {
        // Step 1: Get input
        char input = GetNonBlockingInput();
        if (input != '\0') {
            engine.ProcessPlayerInput(input);
        }
        
        // Step 2: Update logic
        engine.UpdateGameLogic();
        
        // Step 3: Render
        engine.Render();
        
        // Step 4: Throttle (10 FPS)
        Sleep(100);
        
        // Step 5: Check exit
        if (engine.IsGameOver()) {
            gameRunning = false;
        }
    }
    
    // Game over screen
    RenderSystem::ClearScreen();
    cout << "\n";
    cout << "================= GAME OVER =================\n";
    cout << "Winner: " << engine.GetWinner() << "\n";
    cout << "============================================\n\n";
    
    RenderSystem::ResetColor();
    
    return 0;
}
