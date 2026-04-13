#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include <winsock2.h>
#include <thread>
#include <mutex>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include <sstream>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

// ============================================================================
// GAME STATE ENUMERATION
// ============================================================================

enum GameState {
    WAITING,        // Waiting for players
    PLAYER_TURN,    // Processing player input
    UPDATE,         // Updating game logic
    GAME_OVER       // Game finished
};

// ============================================================================
// GAME STRUCTURES
// ============================================================================

struct PlayerData {
    int id;
    int x, y;
    int hp;
    int score;
    bool connected;
    string name;
};

struct GameData {
    GameState state;
    int currentPlayer;
    int totalPlayers;
    int round;
    vector<PlayerData> players;
    string lastAction;
    bool stateChanged;
};

// ============================================================================
// COLOR MANAGEMENT (WINDOWS CONSOLE)
// ============================================================================

enum ConsoleColor {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3, RED = 4,
    MAGENTA = 5, YELLOW = 6, WHITE = 7, GRAY = 8, LIGHT_BLUE = 9,
    LIGHT_GREEN = 10, LIGHT_CYAN = 11, LIGHT_RED = 12, BRIGHT_WHITE = 15
};

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

void SetColor(ConsoleColor fg, ConsoleColor bg = BLACK) {
    SetConsoleTextAttribute(hConsole, (bg << 4) | fg);
}

void ResetColor() {
    SetColor(WHITE, BLACK);
}

void ClearScreen() {
    system("cls");
}

void SetCursorPosition(int x, int y) {
    COORD coord = {(SHORT)x, (SHORT)y};
    SetConsoleCursorPosition(hConsole, coord);
}

// ============================================================================
// DOUBLE BUFFERING - STRING BASED RENDERING
// ============================================================================

class ScreenBuffer {
private:
    stringstream buffer;
    int width, height;

public:
    ScreenBuffer(int w = 120, int h = 40) : width(w), height(h) {
        buffer.str("");
        buffer.clear();
    }

    void Clear() {
        buffer.str("");
        buffer.clear();
    }

    void AddLine(const string& line) {
        buffer << line << "\n";
    }

    void AddColoredText(const string& text, ConsoleColor color) {
        // Store color code in special format for later processing
        buffer << "[C:" << (int)color << "]" << text << "[/C]";
    }

    string GetBuffer() const {
        return buffer.str();
    }

    void Render() {
        string content = buffer.str();
        // Replace color codes with actual console colors
        cout << content;
    }
};

// ============================================================================
// RENDER SYSTEM (DOUBLE BUFFERED)
// ============================================================================

class RenderSystem {
private:
    ScreenBuffer screenBuffer;
    mutex renderMutex;

public:
    RenderSystem() : screenBuffer(120, 40) {}

    string BuildPlayerPanel(const PlayerData& player, int panelIndex) {
        stringstream ss;
        ss << "\n+--------- PLAYER " << player.id << " (PANEL " << panelIndex << ") ---------+\n";
        ss << "| Name: " << setw(20) << player.name << " |\n";
        ss << "| Position: (" << setw(2) << player.x << ", " << setw(2) << player.y << ")";
        ss << "              |\n";
        ss << "| HP: " << setw(2) << player.hp << "/5  Score: " << setw(3) << player.score;
        ss << "          |\n";
        ss << "| Status: " << (player.connected ? "CONNECTED" : "DISCONNECTED");
        ss << "        |\n";
        ss << "+-------------------------------------------+\n";
        return ss.str();
    }

    string BuildGameStatePanel(const GameData& gameData) {
        stringstream ss;
        ss << "\n+----------- GAME STATE INFO -----------+\n";
        ss << "| State: ";
        
        switch (gameData.state) {
            case WAITING: ss << "WAITING FOR PLAYERS    "; break;
            case PLAYER_TURN: ss << "PLAYER TURN           "; break;
            case UPDATE: ss << "UPDATING GAME         "; break;
            case GAME_OVER: ss << "GAME OVER             "; break;
        }
        ss << " |\n";
        
        ss << "| Current Player: " << setw(2) << gameData.currentPlayer << " / " 
           << gameData.totalPlayers << "        |\n";
        ss << "| Round: " << setw(3) << gameData.round << "                        |\n";
        ss << "| Last Action: " << setw(20) << gameData.lastAction << " |\n";
        ss << "| State Changed: " << (gameData.stateChanged ? "YES" : "NO") << "            |\n";
        ss << "+---------------------------------------+\n";
        return ss.str();
    }

    string BuildHeader() {
        stringstream ss;
        ss << "\n";
        ss << "=============== MULTIPLAYER GAME SERVER - TCP ===============\n";
        ss << "Status: Online | All games synchronized | Clean rendering\n";
        ss << "============================================================\n";
        return ss.str();
    }

    string BuildFooter() {
        stringstream ss;
        ss << "\n";
        ss << "Commands: N (new game) | Q (quit) | S (single-player test)\n";
        ss << "============================================================\n";
        return ss.str();
    }

    void RenderFrame(const GameData& gameData, const vector<PlayerData>& players) {
        lock_guard<mutex> lock(renderMutex);

        // CRITICAL: Always clear screen first
        ClearScreen();

        // Build entire frame in buffer
        screenBuffer.Clear();

        // Add all content to buffer
        screenBuffer.AddLine(BuildHeader());

        screenBuffer.AddLine(BuildGameStatePanel(gameData));

        // Add player panels
        for (size_t i = 0; i < players.size(); i++) {
            screenBuffer.AddLine(BuildPlayerPanel(players[i], i + 1));
        }

        screenBuffer.AddLine(BuildFooter());

        // Render buffer ONCE
        cout << screenBuffer.GetBuffer();
        cout.flush();  // Ensure output is flushed

        ResetColor();
    }
};

// ============================================================================
// GAME LOGIC ENGINE
// ============================================================================

class GameEngine {
private:
    GameData gameData;
    vector<PlayerData> players;
    RenderSystem renderer;
    int updateCounter;

public:
    GameEngine() : updateCounter(0) {
        gameData.state = WAITING;
        gameData.currentPlayer = 0;
        gameData.totalPlayers = 0;
        gameData.round = 0;
        gameData.lastAction = "None";
        gameData.stateChanged = true;
    }

    void Initialize(int numPlayers) {
        gameData.totalPlayers = numPlayers;
        gameData.currentPlayer = 0;
        gameData.state = PLAYER_TURN;
        gameData.stateChanged = true;

        players.clear();
        for (int i = 0; i < numPlayers; i++) {
            PlayerData p;
            p.id = i + 1;
            p.x = rand() % 10;
            p.y = rand() % 10;
            p.hp = 5;
            p.score = 0;
            p.connected = true;
            p.name = "Player_" + to_string(i + 1);
            players.push_back(p);
        }
    }

    // CONTROLLED: Process input ONCE per turn
    void ProcessPlayerAction(const string& action) {
        if (gameData.state != PLAYER_TURN) return;

        gameData.lastAction = action;

        // Process action
        if (action == "MOVE_UP") {
            players[gameData.currentPlayer].y--;
        } else if (action == "MOVE_DOWN") {
            players[gameData.currentPlayer].y++;
        } else if (action == "MOVE_LEFT") {
            players[gameData.currentPlayer].x--;
        } else if (action == "MOVE_RIGHT") {
            players[gameData.currentPlayer].x++;
        } else if (action == "ATTACK") {
            players[gameData.currentPlayer].score += 10;
        }

        // Validate bounds
        if (players[gameData.currentPlayer].x < 0) players[gameData.currentPlayer].x = 0;
        if (players[gameData.currentPlayer].y < 0) players[gameData.currentPlayer].y = 0;
        if (players[gameData.currentPlayer].x > 19) players[gameData.currentPlayer].x = 19;
        if (players[gameData.currentPlayer].y > 19) players[gameData.currentPlayer].y = 19;

        gameData.state = UPDATE;
        gameData.stateChanged = true;
    }

    // CONTROLLED: Update ONCE per state change
    void UpdateGameLogic() {
        if (gameData.state != UPDATE) return;

        updateCounter++;

        // Simulate simple game logic
        if (rand() % 10 < 2) {
            players[gameData.currentPlayer].hp--;
        }

        // Check win condition
        if (players[gameData.currentPlayer].hp <= 0) {
            gameData.state = GAME_OVER;
        } else {
            // Move to next player
            gameData.currentPlayer = (gameData.currentPlayer + 1) % gameData.totalPlayers;
            gameData.round++;
            gameData.state = PLAYER_TURN;
        }

        gameData.stateChanged = true;
    }

    // RENDER: Only called when state changes
    void Render() {
        if (!gameData.stateChanged) return;  // Skip if nothing changed

        renderer.RenderFrame(gameData, players);
        gameData.stateChanged = false;  // Mark rendered
    }

    GameState GetState() const { return gameData.state; }
    bool StateChanged() const { return gameData.stateChanged; }
};

// ============================================================================
// SERVER WITH PROPER GAME LOOP
// ============================================================================

class GameServer {
private:
    GameEngine engine;
    SOCKET serverSocket;
    vector<SOCKET> clientSockets;
    bool serverRunning;
    mutex networkMutex;

public:
    GameServer() : serverSocket(INVALID_SOCKET), serverRunning(false) {}

    bool Initialize() {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            cerr << "WSAStartup failed\n";
            return false;
        }

        serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (serverSocket == INVALID_SOCKET) {
            cerr << "Socket creation failed\n";
            return false;
        }

        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(5555);
        serverAddr.sin_addr.s_addr = INADDR_ANY;

        if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
            cerr << "Bind failed\n";
            return false;
        }

        if (listen(serverSocket, 5) == SOCKET_ERROR) {
            cerr << "Listen failed\n";
            return false;
        }

        cout << "Server initialized on port 5555\n";
        return true;
    }

    // FIXED GAME LOOP: Controlled states, no infinite unmanaged looping
    void GameLoop() {
        engine.Initialize(2);  // 2 players for demo
        serverRunning = true;

        cout << "Starting game loop...\n";
        Sleep(1000);

        int frameCount = 0;
        int totalFrames = 50;  // Run for 50 frames then stop

        while (serverRunning && frameCount < totalFrames) {
            // STEP 1: Process input (blocking or with timeout)
            string playerInput = GetPlayerInput();
            if (!playerInput.empty()) {
                engine.ProcessPlayerAction(playerInput);
            }

            // STEP 2: Update game logic only if state changed
            if (engine.StateChanged()) {
                engine.UpdateGameLogic();
            }

            // STEP 3: Render only when state changed (CRITICAL FIX)
            engine.Render();

            // STEP 4: Prevent CPU overuse (safety throttle)
            Sleep(100);  // 100ms = 10 FPS, controlled timing

            frameCount++;

            // Check for exit condition
            if (engine.GetState() == GAME_OVER) {
                serverRunning = false;
            }
        }

        cout << "\nGame loop ended after " << frameCount << " frames\n";
    }

    string GetPlayerInput() {
        // Non-blocking input simulation
        static int inputCounter = 0;
        inputCounter++;

        if (inputCounter % 3 == 0) {
            switch (inputCounter % 8) {
                case 0: return "MOVE_UP";
                case 1: return "MOVE_DOWN";
                case 2: return "MOVE_LEFT";
                case 3: return "MOVE_RIGHT";
                case 4: return "ATTACK";
                default: return "";
            }
        }
        return "";
    }

    void Shutdown() {
        serverRunning = false;
        if (serverSocket != INVALID_SOCKET) {
            closesocket(serverSocket);
        }
        WSACleanup();
    }
};

// ============================================================================
// MAIN SERVER
// ============================================================================

int main() {
    srand((unsigned int)time(0));

    GameServer server;

    if (!server.Initialize()) {
        cerr << "Failed to initialize server\n";
        return 1;
    }

    // Run the FIXED game loop
    server.GameLoop();

    server.Shutdown();

    ResetColor();
    cout << "\nServer shutdown complete.\n";
    cout << "Press any key to exit...\n";
    cin.get();

    return 0;
}
