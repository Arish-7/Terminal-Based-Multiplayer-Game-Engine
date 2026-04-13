#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
#include <cstring>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <thread>
#include <chrono>
#include <algorithm>

using namespace std;

// Forward declarations
class TankGame;
class SnakeLadderGame;
class MazeGame;

// ============================================================================
// TANK GAME STATE & LOGIC
// ============================================================================

struct Bullet {
    int x, y;
    char direction;  // 'U' = up, 'D' = down, 'L' = left, 'R' = right
    int owner;       // 1 or 2 (player)
    bool active;

    Bullet(int px, int py, char dir, int own) : x(px), y(py), direction(dir), owner(own), active(true) {}

    bool Move() {
        if (direction == 'U') y--;
        else if (direction == 'D') y++;
        else if (direction == 'L') x--;
        else if (direction == 'R') x++;

        // Out of bounds?
        if (x < 0 || x >= 10 || y < 0 || y >= 10) {
            active = false;
            return false;
        }
        return true;
    }
};

struct Tank {
    int x, y;
    int hp;
    int playerId;
    char lastDirection;

    Tank(int px, int py, int player) : x(px), y(py), hp(5), playerId(player), lastDirection('U') {}

    bool CanMove(int newX, int newY, Tank& otherTank) {
        // Check bounds
        if (newX < 0 || newX >= 10 || newY < 0 || newY >= 10) return false;
        // Check collision with other tank
        if (newX == otherTank.x && newY == otherTank.y) return false;
        return true;
    }
};

class TankGame {
public:
    Tank player1, player2;
    vector<Bullet> bullets;
    int currentTurn;  // 1 or 2
    int gameWinner;   // 0 = none, 1 = player1, 2 = player2
    bool gameActive;

    TankGame() : player1(2, 2, 1), player2(8, 8, 2), currentTurn(1), gameWinner(0), gameActive(true) {}

    void HandleInput(char input) {
        if (!gameActive) return;

        if (input == 'Q' || input == 'q') {
            gameActive = false;
            return;
        }

        Tank* currentPlayer = (currentTurn == 1) ? &player1 : &player2;

        // Movement
        if (input == 'W') MoveTank(*currentPlayer, 0, -1);
        else if (input == 'S') MoveTank(*currentPlayer, 0, 1);
        else if (input == 'A') MoveTank(*currentPlayer, -1, 0);
        else if (input == 'D') MoveTank(*currentPlayer, 1, 0);
        // Shooting
        else if (input == 'I') Fire(*currentPlayer, 'U');
        else if (input == 'K') Fire(*currentPlayer, 'D');
        else if (input == 'J') Fire(*currentPlayer, 'L');
        else if (input == 'L') Fire(*currentPlayer, 'R');
        // End turn
        else if (input == ' ') {
            EndTurn();
        }
    }

    void MoveTank(Tank& tank, int dx, int dy) {
        Tank& other = (tank.playerId == 1) ? player2 : player1;
        int newX = tank.x + dx;
        int newY = tank.y + dy;

        if (tank.CanMove(newX, newY, other)) {
            tank.x = newX;
            tank.y = newY;
        }
    }

    void Fire(Tank& tank, char direction) {
        tank.lastDirection = direction;

        int bulletX = tank.x;
        int bulletY = tank.y;

        // Start bullet one step ahead
        if (direction == 'U') bulletY--;
        else if (direction == 'D') bulletY++;
        else if (direction == 'L') bulletX--;
        else if (direction == 'R') bulletX++;

        if (bulletX >= 0 && bulletX < 10 && bulletY >= 0 && bulletY < 10) {
            bullets.emplace_back(bulletX, bulletY, direction, tank.playerId);
        }
    }

    void Update() {
        if (!gameActive) return;

        // Update bullets
        for (auto& bullet : bullets) {
            if (bullet.active) {
                bullet.Move();

                // Check collision with player1
                if (bullet.owner == 2 && bullet.x == player1.x && bullet.y == player1.y) {
                    player1.hp--;
                    bullet.active = false;
                    if (player1.hp <= 0) {
                        gameWinner = 2;
                        gameActive = false;
                    }
                }

                // Check collision with player2
                if (bullet.owner == 1 && bullet.x == player2.x && bullet.y == player2.y) {
                    player2.hp--;
                    bullet.active = false;
                    if (player2.hp <= 0) {
                        gameWinner = 1;
                        gameActive = false;
                    }
                }
            }
        }

        // Remove inactive bullets
        bullets.erase(
            remove_if(bullets.begin(), bullets.end(), [](const Bullet& b) { return !b.active; }),
            bullets.end()
        );
    }

    void EndTurn() {
        currentTurn = (currentTurn == 1) ? 2 : 1;
    }

    int GetBulletCount() {
        return bullets.size();
    }
};

// ============================================================================
// PLACEHOLDER GAME CLASSES (SNAKE & MAZE)
// ============================================================================

class SnakeLadderGame {
public:
    int diceRoll;
    int p1Pos, p2Pos;
    int currentTurn;

    SnakeLadderGame() : diceRoll(0), p1Pos(1), p2Pos(1), currentTurn(1) {}

    void HandleInput(char input) {
        if (input == ' ') {
            diceRoll = (rand() % 6) + 1;
            if (currentTurn == 1) {
                p1Pos += diceRoll;
                if (p1Pos > 100) p1Pos = 100;
            } else {
                p2Pos += diceRoll;
                if (p2Pos > 100) p2Pos = 100;
            }
            currentTurn = (currentTurn == 1) ? 2 : 1;
        }
    }

    void Update() {}
};

class MazeGame {
public:
    int p1X, p1Y, p2X, p2Y;
    int moves;
    bool p1Alive, p2Alive;

    MazeGame() : p1X(3), p1Y(4), p2X(2), p2Y(3), moves(0), p1Alive(true), p2Alive(true) {}

    void HandleInput(char input) {
        if (input == 'U') {
            if (p1Y > 0) {
                p1Y--;
                moves++;
            }
        } else if (input == 'D') {
            if (p1Y < 7) {
                p1Y++;
                moves++;
            }
        } else if (input == 'L') {
            if (p1X > 0) {
                p1X--;
                moves++;
            }
        } else if (input == 'R') {
            if (p1X < 18) {
                p1X++;
                moves++;
            }
        }
    }

    void Update() {}
};

enum ConsoleColor {
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    YELLOW = 6,
    WHITE = 7,
    GRAY = 8,
    LIGHT_BLUE = 9,
    LIGHT_GREEN = 10,
    LIGHT_CYAN = 11,
    LIGHT_RED = 12,
    LIGHT_MAGENTA = 13,
    LIGHT_YELLOW = 14,
    BRIGHT_WHITE = 15
};

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

void SetColor(ConsoleColor foreground, ConsoleColor background = BLACK) {
    SetConsoleTextAttribute(hConsole, (background << 4) | foreground);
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
// FRAME DRAWING UTILITIES
// ============================================================================

string CreateHorizontalLine(int width, bool thick = false) {
    string border = thick ? "="  : "-";
    string result = "";
    for (int i = 0; i < width; i++) result += border;
    return result;
}

void DrawFrame(int startX, int startY, int width, int height, 
               ConsoleColor frameColor, bool thick = false) {
    string topLeft = thick ? "#" : "+";
    string topRight = thick ? "#" : "+";
    string bottomLeft = thick ? "#" : "+";
    string bottomRight = thick ? "#" : "+";
    string vertical = thick ? "|" : "|";
    string horizontal = thick ? "=" : "-";

    SetColor(frameColor);

    // Top border
    SetCursorPosition(startX, startY);
    cout << topLeft;
    for (int i = 1; i < width - 1; i++) cout << horizontal;
    cout << topRight;

    // Side borders
    for (int y = startY + 1; y < startY + height - 1; y++) {
        SetCursorPosition(startX, y);
        cout << vertical;
        SetCursorPosition(startX + width - 1, y);
        cout << vertical;
    }

    // Bottom border
    SetCursorPosition(startX, startY + height - 1);
    cout << bottomLeft;
    for (int i = 1; i < width - 1; i++) cout << horizontal;
    cout << bottomRight;

    ResetColor();
}

void DrawTitle(int centerX, int y, string title, ConsoleColor color) {
    SetColor(color);
    SetCursorPosition(centerX - title.length() / 2, y);
    cout << title;
    ResetColor();
}

// ============================================================================
// TANK SHOOTING GAME PANEL
// ============================================================================

void DrawTankGame(TankGame& game) {
    int startX = 2;
    int startY = 1;
    int width = 40;
    int height = 30;

    // Draw frame
    DrawFrame(startX, startY, width, height, YELLOW, true);

    // Draw title
    DrawTitle(startX + width / 2, startY + 1, "◆ TANK SHOOTING ◆", LIGHT_YELLOW);

    // Draw separator
    SetColor(YELLOW);
    SetCursorPosition(startX + 1, startY + 3);
    for (int i = 0; i < width - 3; i++) cout << "-";
    ResetColor();

    // Draw grid coordinates (top)
    SetColor(CYAN);
    SetCursorPosition(startX + 4, startY + 4);
    cout << "  1 2 3 4 5 6 7 8 910";
    ResetColor();

    // Draw 10x10 battlefield grid
    int gridStartX = startX + 3;
    int gridStartY = startY + 5;

    for (int row = 0; row < 10; row++) {
        // Row number
        SetColor(CYAN);
        SetCursorPosition(gridStartX, gridStartY + row);
        if (row < 9) cout << row + 1 << " ";
        else cout << "10";
        ResetColor();

        // Grid cells
        for (int col = 0; col < 10; col++) {
            SetCursorPosition(gridStartX + 2 + col * 2, gridStartY + row);

            bool drawnContent = false;

            // Check for player1 tank
            if (game.player1.x == col && game.player1.y == row) {
                SetColor(LIGHT_CYAN);
                cout << "T";
                drawnContent = true;
            }
            // Check for player2 tank
            else if (game.player2.x == col && game.player2.y == row) {
                SetColor(LIGHT_RED);
                cout << "T";
                drawnContent = true;
            }
            // Check for bullets
            else {
                for (const auto& bullet : game.bullets) {
                    if (bullet.active && bullet.x == col && bullet.y == row) {
                        if (bullet.owner == 1) SetColor(LIGHT_CYAN);
                        else SetColor(LIGHT_RED);
                        cout << "*";
                        drawnContent = true;
                        break;
                    }
                }
            }

            if (!drawnContent) {
                SetColor(BLUE);
                cout << ".";
            }

            ResetColor();
            cout << " ";
        }
    }

    // Health status
    int healthBarLength = 6;
    SetColor(LIGHT_GREEN);
    SetCursorPosition(gridStartX, gridStartY + 11);
    cout << "P1-HP:";
    for (int i = 0; i < game.player1.hp; i++) cout << "#";
    for (int i = game.player1.hp; i < 5; i++) cout << "-";
    ResetColor();

    SetColor(LIGHT_RED);
    SetCursorPosition(gridStartX, gridStartY + 12);
    cout << "P2-HP:";
    for (int i = 0; i < game.player2.hp; i++) cout << "#";
    for (int i = game.player2.hp; i < 5; i++) cout << "-";
    ResetColor();

    // Turn indicator
    if (game.gameActive) {
        if (game.currentTurn == 1) {
            SetColor(LIGHT_CYAN);
        } else {
            SetColor(LIGHT_RED);
        }
        SetCursorPosition(gridStartX, gridStartY + 14);
        cout << "PLAYER " << game.currentTurn << "'s TURN";
    } else {
        SetColor(LIGHT_YELLOW);
        SetCursorPosition(gridStartX, gridStartY + 14);
        cout << "PLAYER " << game.gameWinner << " WON!";
    }
    ResetColor();

    // Bullets count
    SetColor(YELLOW);
    SetCursorPosition(gridStartX, gridStartY + 15);
    cout << "BULLETS: " << game.GetBulletCount();
    ResetColor();

    // Commands
    SetColor(CYAN);
    SetCursorPosition(gridStartX, gridStartY + 17);
    cout << "MOVE: W/A/S/D";
    ResetColor();

    SetColor(YELLOW);
    SetCursorPosition(gridStartX, gridStartY + 18);
    cout << "SHOOT: I/J/K/L";
    ResetColor();

    SetColor(GREEN);
    SetCursorPosition(gridStartX, gridStartY + 19);
    cout << "NEXT: SPACE | QUIT: Q";
    ResetColor();
}

// ============================================================================
// SNAKE AND LADDER GAME PANEL
// ============================================================================

void DrawSnakeLadderGame(SnakeLadderGame& game) {
    int startX = 44;
    int startY = 1;
    int width = 40;
    int height = 30;

    // Draw frame
    DrawFrame(startX, startY, width, height, CYAN, true);

    // Draw title
    DrawTitle(startX + width / 2, startY + 1, "▲ SNAKE & LADDER ▲", LIGHT_CYAN);

    // Draw separator
    SetColor(CYAN);
    SetCursorPosition(startX + 1, startY + 3);
    for (int i = 0; i < width - 3; i++) cout << "~";
    ResetColor();

    // Draw mini board representation
    int boardStartX = startX + 4;
    int boardStartY = startY + 5;

    // Title row
    SetColor(LIGHT_GREEN);
    SetCursorPosition(boardStartX, boardStartY);
    cout << " 1  2  3  4  5  6  7  8";
    ResetColor();

    // Board rows (simplified 3x8 view)
    vector<vector<int>> board = {
        {64, 63, 62, 61, 60, 59, 58, 57},
        {48, 49, 50, 51, 52, 53, 54, 55},
        {32, 31, 30, 29, 28, 27, 26, 25}
    };

    for (int row = 0; row < 3; row++) {
        SetCursorPosition(boardStartX, boardStartY + 1 + row);
        for (int col = 0; col < 8; col++) {
            int cellNum = board[row][col];

            // Highlight certain cells
            if (cellNum == game.p1Pos) {
                SetColor(LIGHT_GREEN);
                cout << "[P1]";
                ResetColor();
            } else if (cellNum == game.p2Pos) {
                SetColor(LIGHT_YELLOW);
                cout << "[P2]";
                ResetColor();
            } else if (cellNum == 37 || cellNum == 46) {
                // Ladder positions
                SetColor(LIGHT_YELLOW);
                cout << setw(4) << "^";
                ResetColor();
            } else if (cellNum == 57 || cellNum == 63) {
                // Snake positions
                SetColor(LIGHT_RED);
                cout << setw(4) << "v";
                ResetColor();
            } else {
                SetColor(LIGHT_CYAN);
                cout << setw(4) << cellNum;
                ResetColor();
            }
            cout << " ";
        }
    }

    // Dice roll info
    SetColor(YELLOW);
    SetCursorPosition(boardStartX, boardStartY + 5);
    if (game.diceRoll > 0) {
        cout << "ROLLED: ▸ " << game.diceRoll << " ◂  ";
    } else {
        cout << "ROLLED: - (pending)";
    }
    ResetColor();

    // Player positions
    SetColor(LIGHT_GREEN);
    SetCursorPosition(boardStartX, boardStartY + 7);
    cout << "P1: " << game.p1Pos << "  ";
    ResetColor();

    SetColor(LIGHT_YELLOW);
    cout << " P2: " << game.p2Pos;
    ResetColor();

    // Turn indicator
    SetColor(LIGHT_CYAN);
    SetCursorPosition(boardStartX, boardStartY + 9);
    cout << "PLAYER " << game.currentTurn << "'s TURN";
    ResetColor();

    SetColor(GREEN);
    SetCursorPosition(boardStartX, boardStartY + 10);
    cout << "Roll dice...";
    ResetColor();

    SetColor(LIGHT_YELLOW);
    SetCursorPosition(boardStartX, boardStartY + 12);
    cout << "Press SPACE to roll!";
    ResetColor();
}

// ============================================================================
// MAZE GAME PANEL
// ============================================================================

void DrawMazeGame(MazeGame& game) {
    int startX = 86;
    int startY = 1;
    int width = 40;
    int height = 30;

    // Draw frame
    DrawFrame(startX, startY, width, height, LIGHT_RED, true);

    // Draw title
    DrawTitle(startX + width / 2, startY + 1, "◇ MAZE ESCAPE ◇", LIGHT_YELLOW);

    // Draw separator
    SetColor(LIGHT_RED);
    SetCursorPosition(startX + 1, startY + 3);
    for (int i = 0; i < width - 3; i++) cout << "-";
    ResetColor();

    // Draw maze grid
    int mazeStartX = startX + 3;
    int mazeStartY = startY + 5;

    vector<string> maze = {
        "█ █████ █ █████ █",
        "█ █   █ █ █   █ █",
        "█   █ █ █ █ █   █",
        "███ █   █ █ █████",
        "█   ███ █ █   █ X",
        "█ █████   ███ █  ",
        "█       █   █ ███"
    };

    // Draw maze with colors
    for (int row = 0; row < (int)maze.size() && row < 7; row++) {
        SetCursorPosition(mazeStartX, mazeStartY + row);

        for (int col = 0; col < (int)maze[row].length(); col++) {
            char c = maze[row][col];

            if (game.p1X == col && game.p1Y == row) {
                SetColor(LIGHT_GREEN);
                cout << "P";
            } else if (game.p2X == col && game.p2Y == row) {
                SetColor(LIGHT_YELLOW);
                cout << "Q";
            } else if (c == '#') {
                SetColor(LIGHT_CYAN);
                cout << c;
            } else if (c == 'X') {
                SetColor(LIGHT_YELLOW);
                cout << c;
            } else {
                SetColor(BLACK);
                cout << c;
            }
        }
        ResetColor();
    }

    // Player positions
    SetColor(LIGHT_GREEN);
    SetCursorPosition(mazeStartX, mazeStartY + 8);
    cout << "P1: (" << game.p1X << "," << game.p1Y << ")";
    ResetColor();

    SetColor(LIGHT_YELLOW);
    SetCursorPosition(mazeStartX + 13, mazeStartY + 8);
    cout << "P2: (R)";
    ResetColor();

    // Status info
    SetColor(CYAN);
    SetCursorPosition(mazeStartX, mazeStartY + 10);
    cout << "MOVES: " << game.moves;
    ResetColor();

    SetColor(YELLOW);
    SetCursorPosition(mazeStartX, mazeStartY + 11);
    int alive = (game.p1Alive ? 1 : 0) + (game.p2Alive ? 1 : 0);
    cout << "ALIVE: " << alive << "/2";
    ResetColor();

    // Movement buttons
    SetColor(LIGHT_CYAN);
    SetCursorPosition(mazeStartX, mazeStartY + 13);
    cout << "    ▲";
    SetCursorPosition(mazeStartX, mazeStartY + 14);
    cout << "  ◄ P ►";
    SetCursorPosition(mazeStartX, mazeStartY + 15);
    cout << "    ▼";
    ResetColor();

    SetColor(LIGHT_YELLOW);
    SetCursorPosition(mazeStartX + 13, mazeStartY + 13);
    cout << "W";
    SetCursorPosition(mazeStartX + 13, mazeStartY + 14);
    cout << "ASD";
    ResetColor();
}

// ============================================================================
// HEADER AND FOOTER
// ============================================================================

void DrawHeader() {
    SetColor(BRIGHT_WHITE);
    SetCursorPosition(10, 0);
    cout << "╔════════════════════════════════════ MULTIPLAYER GAME DASHBOARD ════════════════════════════════════╗";
    ResetColor();
}

void DrawFooter() {
    int footerY = 31;
    SetColor(BRIGHT_WHITE);
    SetCursorPosition(10, footerY);
    cout << "╚═════════════════════════════════════════════════════════════════════════════════════════════════════╝";
    ResetColor();

    SetColor(LIGHT_CYAN);
    SetCursorPosition(15, footerY + 1);
    cout << "[ TANK: U/D/L/R MOVE | W/S/A/D SHOOT ]";
    ResetColor();

    SetColor(LIGHT_YELLOW);
    SetCursorPosition(55, footerY + 1);
    cout << "[ SNAKE: SPACE ROLL ]";
    ResetColor();

    SetColor(LIGHT_RED);
    SetCursorPosition(80, footerY + 1);
    cout << "[ MAZE: U/D/L/R MOVE ]";
    ResetColor();

    SetColor(WHITE);
    SetCursorPosition(15, footerY + 2);
    cout << "Press Q to QUIT | ESC for MENU";
    ResetColor();
}

// ============================================================================
// MAIN DASHBOARD RENDERER
// ============================================================================

void RenderDashboard(TankGame& tank, SnakeLadderGame& snake, MazeGame& maze) {
    ClearScreen();
    DrawHeader();
    DrawTankGame(tank);
    DrawSnakeLadderGame(snake);
    DrawMazeGame(maze);
    DrawFooter();

    // Restore cursor to safe position
    SetCursorPosition(0, 33);
    ResetColor();
}

// ============================================================================
// INPUT HANDLING
// ============================================================================

bool kbhit_custom() {
    HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hStdin, &dwMode);
    SetConsoleMode(hStdin, dwMode & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT));

    DWORD numRead = 0;
    INPUT_RECORD irBuffer;
    PeekConsoleInput(hStdin, &irBuffer, 1, &numRead);

    SetConsoleMode(hStdin, dwMode);
    return numRead > 0 && irBuffer.EventType == KEY_EVENT && irBuffer.Event.KeyEvent.bKeyDown;
}

char getch_custom() {
    HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hStdin, &dwMode);
    SetConsoleMode(hStdin, dwMode & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT));

    DWORD numRead = 0;
    INPUT_RECORD irBuffer;
    
    while (ReadConsoleInput(hStdin, &irBuffer, 1, &numRead)) {
        if (irBuffer.EventType == KEY_EVENT && irBuffer.Event.KeyEvent.bKeyDown) {
            SetConsoleMode(hStdin, dwMode);
            return (char)irBuffer.Event.KeyEvent.uChar.AsciiChar;
        }
    }

    SetConsoleMode(hStdin, dwMode);
    return 0;
}

// ============================================================================
// MAIN FUNCTION WITH GAME LOOP
// ============================================================================

int main() {
    srand((unsigned int)time(0));

    // Configure console
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);

    // Create game instances
    TankGame tankGame;
    SnakeLadderGame snakeGame;
    MazeGame mazeGame;

    bool systemRunning = true;
    auto lastUpdateTime = chrono::steady_clock::now();
    const int UpdateIntervalMs = 50;  // 50ms between updates

    // Initial render
    RenderDashboard(tankGame, snakeGame, mazeGame);

    while (systemRunning) {
        // Non-blocking input handling
        if (kbhit_custom()) {
            char input = getch_custom();

            if (input == 'Q' || input == 'q') {
                systemRunning = false;
                break;
            }

            // Tank game input (main keyboard)
            tankGame.HandleInput(input);

            // Snake game input (Share space)
            snakeGame.HandleInput(input);

            // Maze game input
            if (input == 'U' || input == 'u') mazeGame.HandleInput('U');
            if (input == 'D' || input == 'd') mazeGame.HandleInput('D');
            if (input == 'L' || input == 'l') mazeGame.HandleInput('L');
            if (input == 'R' || input == 'r') mazeGame.HandleInput('R');
        }

        // Update game logic
        auto now = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(now - lastUpdateTime);

        if (elapsed.count() >= UpdateIntervalMs) {
            // Update all games
            tankGame.Update();
            snakeGame.Update();
            mazeGame.Update();

            // Render dashboard
            RenderDashboard(tankGame, snakeGame, mazeGame);

            lastUpdateTime = now;
        } else {
            // Sleep for a bit to avoid 100% CPU usage
            this_thread::sleep_for(chrono::milliseconds(5));
        }
    }

    ClearScreen();
    ResetColor();

    SetColor(LIGHT_CYAN);
    cout << "\n\n╔═══════════════════════════════════════════════════════════════════╗\n";
    cout << "║           Thank you for playing MULTIPLAYER GAME SYSTEM!           ║\n";
    cout << "║                   Press any key to exit...                         ║\n";
    cout << "╚═══════════════════════════════════════════════════════════════════╝\n\n";
    ResetColor();

    cin.get();

    ResetColor();
    return 0;
}
