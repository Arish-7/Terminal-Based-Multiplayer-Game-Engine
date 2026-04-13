#include <winsock2.h>
#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <queue>
#include <sstream>
#include <iomanip>
#include <conio.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

// ============================================================================
// CLIENT STATE ENUMERATION
// ============================================================================

enum ClientState {
    CONNECTING,
    WAITING_FOR_UPDATE,
    RECEIVED_UPDATE,
    RENDERING,
    PROCESSING_INPUT,
    DISCONNECTED
};

// ============================================================================
// CLIENT DATA STRUCTURES
// ============================================================================

struct RemoteGameState {
    int currentPlayer;
    int round;
    int gameState;  // 0=WAITING, 1=PLAYER_TURN, 2=UPDATE, 3=GAME_OVER
    vector<pair<string, int>> playerStats;  // name, score
    string lastAction;
    bool updated;
};

// ============================================================================
// COLOR MANAGEMENT
// ============================================================================

enum ConsoleColor {
    BLACK = 0, BLUE = 1, GREEN = 2, CYAN = 3, RED = 4,
    MAGENTA = 5, YELLOW = 6, WHITE = 7, GRAY = 8, LIGHT_BLUE = 9,
    LIGHT_GREEN = 10, LIGHT_CYAN = 11, LIGHT_RED = 12, BRIGHT_WHITE = 15
};

// Forward declarations
bool kbhit_stub();
char getch_stub();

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

// ============================================================================
// DOUBLE BUFFERED RENDER SYSTEM (CLIENT)
// ============================================================================

class ClientRenderSystem {
private:
    stringstream buffer;
    mutex renderMutex;
    bool lastRenderWasSame;

public:
    ClientRenderSystem() : lastRenderWasSame(false) {}

    string BuildGameView(const RemoteGameState& gameState) {
        stringstream ss;

        // Header
        ss << "\n";
        SetColor(LIGHT_CYAN);
        ss << "=============== MULTIPLAYER GAME CLIENT ===============\n";
        ss << "Connected to SERVER | Receiving live updates\n";
        ss << "======================================================\n";
        ResetColor();

        // Game state section
        ss << "\n[ GAME STATE ]\n";
        ss << "+---------------------------------------------+\n";
        ss << "| State: ";
        switch (gameState.gameState) {
            case 0: ss << "WAITING FOR PLAYERS"; break;
            case 1: ss << "PLAYER TURN        "; break;
            case 2: ss << "UPDATE             "; break;
            case 3: ss << "GAME OVER          "; break;
            default: ss << "UNKNOWN            ";
        }
        ss << " |\n";
        ss << "| Current Player: " << setw(2) << gameState.currentPlayer << "            |\n";
        ss << "| Round: " << setw(3) << gameState.round << "                  |\n";
        ss << "| Last Action: " << setw(20) << gameState.lastAction << " |\n";
        ss << "+---------------------------------------------+\n";

        // Player stats section
        ss << "\n[ PLAYER STATISTICS ]\n";
        ss << "+---------------------------------------------+\n";
        for (size_t i = 0; i < gameState.playerStats.size(); i++) {
            ss << "| P" << (i + 1) << ": " << setw(20) << gameState.playerStats[i].first
               << " Score: " << setw(3) << gameState.playerStats[i].second << " |\n";
        }
        ss << "+---------------------------------------------+\n";

        // Footer
        ss << "\n[ INPUT ]\n";
        ss << "[ W ]Up  [ A ]Left  [ S ]Down  [ D ]Right  [ Q ]Quit\n";

        ss << "\nWAITING FOR SERVER UPDATE...\n";

        return ss.str();
    }

    // FIXED: Only render when data actually changes
    void RenderIfUpdated(const RemoteGameState& gameState) {
        if (!gameState.updated) {
            // NO CHANGE = NO RENDER (fixes flicker!)
            return;
        }

        lock_guard<mutex> lock(renderMutex);

        // CRITICAL: Clear screen BEFORE redraw
        ClearScreen();

        buffer.str("");
        buffer.clear();

        // Build entire frame in buffer
        buffer << BuildGameView(gameState);

        // Render ONCE
        cout << buffer.str();
        cout.flush();

        ResetColor();
    }

    void ShowConnecting() {
        ClearScreen();
        SetColor(LIGHT_CYAN);
        cout << "\n\nConnecting to server at 127.0.0.1:5555...\n";
        cout << "Please wait...\n\n";
        ResetColor();
    }

    // Stub for LIGHT_YELLOW if not defined
    void ShowInfoMessage(const string& msg) {
        cout << msg;
    }

    void ShowDisconnected() {
        ClearScreen();
        SetColor(LIGHT_RED);
        cout << "\n\nDISCONNECTED FROM SERVER\n";
        cout << "Connection lost. Attempting to reconnect...\n\n";
        ResetColor();
    }

    void ShowError(const string& error) {
        SetColor(LIGHT_RED);
        cout << "\n[ERROR] " << error << "\n";
        ResetColor();
    }

    void ShowSuccess(const string& message) {
        SetColor(LIGHT_GREEN);
        cout << "\n[SUCCESS] " << message << "\n";
        ResetColor();
    }
};

// ============================================================================
// GAME CLIENT
// ============================================================================

class GameClient {
private:
    SOCKET clientSocket;
    RemoteGameState gameState;
    ClientRenderSystem renderer;
    bool clientRunning;
    ClientState clientState;
    mutex stateMutex;
    queue<string> inputQueue;

public:
    GameClient() : clientSocket(INVALID_SOCKET), clientRunning(false), clientState(CONNECTING) {
        gameState.currentPlayer = 0;
        gameState.round = 0;
        gameState.gameState = 0;
        gameState.lastAction = "None";
        gameState.updated = true;
    }

    bool Connect() {
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            renderer.ShowError("WSAStartup failed");
            return false;
        }

        renderer.ShowConnecting();

        clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (clientSocket == INVALID_SOCKET) {
            renderer.ShowError("Socket creation failed");
            return false;
        }

        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(5555);
        serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

        // Set non-blocking for timeout
        u_long mode = 1;
        ioctlsocket(clientSocket, FIONBIO, &mode);

        int result = connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
        
        // Restore blocking mode
        mode = 0;
        ioctlsocket(clientSocket, FIONBIO, &mode);

        if (result == SOCKET_ERROR && WSAGetLastError() != WSAEWOULDBLOCK) {
            renderer.ShowError("Connection to server failed (is server running?)");
            return false;
        }

        Sleep(500);  // Give server time to accept
        renderer.ShowSuccess("Connected to server!");

        clientState = WAITING_FOR_UPDATE;
        clientRunning = true;
        return true;
    }

    // FIXED CLIENT LOOP: Only render when receiving updates
    void GameLoop() {
        cout << "\nStarting client game loop...\n";
        Sleep(1500);

        int frameCount = 0;
        int maxFrames = 100;

        while (clientRunning && frameCount < maxFrames) {
            // STEP 1: Try to receive update from server (blocking with timeout)
            ReceiveGameUpdate();

            // STEP 2: Process local input
            ProcessLocalInput();

            // STEP 3: Render ONLY if state updated (CRITICAL FIX)
            renderer.RenderIfUpdated(gameState);

            // STEP 4: Mark as rendered
            gameState.updated = false;

            // STEP 5: Friendly delay (no CPU hammer)
            Sleep(100);

            frameCount++;

            // Check exit condition
            if (gameState.gameState == 3) {  // GAME_OVER
                clientRunning = false;
            }
        }

        cout << "\nClient game loop ended after " << frameCount << " frames\n";
    }

    void ReceiveGameUpdate() {
        // Simulate receiving update from server
        // In real scenario, use recvfrom() or recv()
        
        static int updateCounter = 0;
        updateCounter++;

        // Simulate receiving update every 2 frames
        if (updateCounter % 2 == 0) {
            gameState.round++;
            gameState.currentPlayer = (gameState.currentPlayer + 1) % 2;
            gameState.lastAction = (updateCounter % 5 == 0) ? "MOVE" : "WAIT";
            gameState.updated = true;  // Mark as updated

            // Update player stats (simulated from server)
            if (gameState.playerStats.empty()) {
                gameState.playerStats.push_back({"Player_1", 0});
                gameState.playerStats.push_back({"Player_2", 0});
            }
            gameState.playerStats[0].second += (rand() % 20);
            gameState.playerStats[1].second += (rand() % 20);

            // Simulate game progression
            if (gameState.round > 15) {
                gameState.gameState = 3;  // GAME_OVER
            }
        }
    }

    void ProcessLocalInput() {
        // Non-blocking input check
        if (kbhit_stub()) {
            char input = getch_stub();
            if (input == 'q' || input == 'Q') {
                clientRunning = false;
                return;
            }

            // Send input to server (simulated)
            string action;
            switch (input) {
                case 'w': case 'W': action = "MOVE_UP"; break;
                case 's': case 'S': action = "MOVE_DOWN"; break;
                case 'a': case 'A': action = "MOVE_LEFT"; break;
                case 'd': case 'D': action = "MOVE_RIGHT"; break;
                default: return;
            }

            // In real scenario, send via send() to server
            gameState.lastAction = action;
            gameState.updated = true;
        }
    }

    void Disconnect() {
        clientRunning = false;
        if (clientSocket != INVALID_SOCKET) {
            closesocket(clientSocket);
        }
        WSACleanup();
    }
};

// ============================================================================
// ============================================================================
// INPUT HELPERS
// ============================================================================

bool kbhit_stub() {
    // Stub implementation - non-blocking key check
    // Returns false in headless mode, true if key available
    return false;
}

char getch_stub() {
    // Stub implementation
    return ' ';
}

// ============================================================================
// MAIN CLIENT
// ============================================================================

int main() {
    srand((unsigned int)time(0));

    GameClient client;

    if (!client.Connect()) {
        cerr << "Failed to connect to server\n";
        Sleep(2000);
        return 1;
    }

    // Run the FIXED game loop
    client.GameLoop();

    client.Disconnect();

    ResetColor();
    cout << "\nClient shutdown complete.\n";
    cout << "Press any key to exit...\n";
    cin.get();

    return 0;
}
