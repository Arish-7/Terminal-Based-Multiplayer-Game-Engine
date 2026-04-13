#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <thread>
#include <conio.h>
#include <algorithm>
#include <iomanip>
#include <cmath>

using namespace std;

// ============================================================================
// ANSI COLOR CODES & UTILITIES
// ============================================================================

class ANSIColor {
public:
    // Foreground colors (ANSI 30-37)
    static const string BLACK;
    static const string RED;
    static const string GREEN;
    static const string YELLOW;
    static const string BLUE;
    static const string MAGENTA;
    static const string CYAN;
    static const string WHITE;
    
    // Bright colors (ANSI 90-97)
    static const string GRAY;
    static const string LIGHT_RED;
    static const string LIGHT_GREEN;
    static const string LIGHT_YELLOW;
    static const string LIGHT_BLUE;
    static const string LIGHT_MAGENTA;
    static const string LIGHT_CYAN;
    static const string BRIGHT_WHITE;
    
    // Background colors
    static const string BG_BLACK;
    static const string BG_RED;
    static const string BG_GREEN;
    static const string BG_YELLOW;
    static const string BG_BLUE;
    static const string BG_MAGENTA;
    static const string BG_CYAN;
    static const string BG_WHITE;
    
    // Styles
    static const string RESET;
    static const string BOLD;
    static const string DIM;
    static const string ITALIC;
    static const string UNDERLINE;
    static const string BLINK;
    static const string REVERSE;
    
    // Utilities
    static string RGBColor(int r, int g, int b) {
        return "\033[38;2;" + to_string(r) + ";" + to_string(g) + ";" + to_string(b) + "m";
    }
    
    static string MoveCursor(int row, int col) {
        return "\033[" + to_string(row) + ";" + to_string(col) + "H";
    }
    
    static string ClearLine() {
        return "\033[2K";
    }
    
    static string HideCursor() {
        return "\033[?25l";
    }
    
    static string ShowCursor() {
        return "\033[?25h";
    }
};

// Define color codes
const string ANSIColor::BLACK = "\033[30m";
const string ANSIColor::RED = "\033[31m";
const string ANSIColor::GREEN = "\033[32m";
const string ANSIColor::YELLOW = "\033[33m";
const string ANSIColor::BLUE = "\033[34m";
const string ANSIColor::MAGENTA = "\033[35m";
const string ANSIColor::CYAN = "\033[36m";
const string ANSIColor::WHITE = "\033[37m";

const string ANSIColor::GRAY = "\033[90m";
const string ANSIColor::LIGHT_RED = "\033[91m";
const string ANSIColor::LIGHT_GREEN = "\033[92m";
const string ANSIColor::LIGHT_YELLOW = "\033[93m";
const string ANSIColor::LIGHT_BLUE = "\033[94m";
const string ANSIColor::LIGHT_MAGENTA = "\033[95m";
const string ANSIColor::LIGHT_CYAN = "\033[96m";
const string ANSIColor::BRIGHT_WHITE = "\033[97m";

const string ANSIColor::BG_BLACK = "\033[40m";
const string ANSIColor::BG_RED = "\033[41m";
const string ANSIColor::BG_GREEN = "\033[42m";
const string ANSIColor::BG_YELLOW = "\033[43m";
const string ANSIColor::BG_BLUE = "\033[44m";
const string ANSIColor::BG_MAGENTA = "\033[45m";
const string ANSIColor::BG_CYAN = "\033[46m";
const string ANSIColor::BG_WHITE = "\033[47m";

const string ANSIColor::RESET = "\033[0m";
const string ANSIColor::BOLD = "\033[1m";
const string ANSIColor::DIM = "\033[2m";
const string ANSIColor::ITALIC = "\033[3m";
const string ANSIColor::UNDERLINE = "\033[4m";
const string ANSIColor::BLINK = "\033[5m";
const string ANSIColor::REVERSE = "\033[7m";

// ============================================================================
// RENDERER CLASS - Professional Terminal UI
// ============================================================================

class Renderer {
private:
    int screenWidth;
    int screenHeight;
    int panelWidth;
    vector<string> buffer;
    
public:
    Renderer(int w = 240, int h = 40) : screenWidth(w), screenHeight(h), panelWidth(w / 3 - 2) {
        buffer.resize(screenHeight);
    }
    
    void Clear() {
        for (auto& line : buffer) {
            line = "";
        }
    }
    
    void DrawBox(int startRow, int startCol, int width, int height, 
                 const string& color, const string& title = "") {
        // Top border with title
        string topBorder = "╔";
        if (!title.empty()) {
            int titlePad = (width - 2 - title.length()) / 2;
            for (int i = 0; i < titlePad; i++) topBorder += "═";
            topBorder += " " + title + " ";
            for (int i = 0; i < width - 2 - titlePad - title.length() - 2; i++) topBorder += "═";
        } else {
            for (int i = 0; i < width - 2; i++) topBorder += "═";
        }
        topBorder += "╗";
        
        AddText(startRow, startCol, color + topBorder + ANSIColor::RESET);
        
        // Side borders
        for (int i = 1; i < height - 1; i++) {
            AddText(startRow + i, startCol, color + "║");
            AddText(startRow + i, startCol + width - 1, color + "║" + ANSIColor::RESET);
        }
        
        // Bottom border
        string bottomBorder = "╚";
        for (int i = 0; i < width - 2; i++) bottomBorder += "═";
        bottomBorder += "╝";
        AddText(startRow + height - 1, startCol, color + bottomBorder + ANSIColor::RESET);
    }
    
    void DrawGradientBox(int startRow, int startCol, int width, int height,
                        const string& colorTop, const string& colorBottom, 
                        const string& title = "") {
        // Top border
        string topBorder = "╔";
        if (!title.empty()) {
            int titlePad = (width - 2 - title.length()) / 2;
            for (int i = 0; i < titlePad; i++) topBorder += "═";
            topBorder += " " + title + " ";
            for (int i = 0; i < width - 2 - titlePad - title.length() - 2; i++) topBorder += "═";
        } else {
            for (int i = 0; i < width - 2; i++) topBorder += "═";
        }
        topBorder += "╗";
        
        AddText(startRow, startCol, colorTop + topBorder + ANSIColor::RESET);
        
        // Gradient sides
        for (int i = 1; i < height - 1; i++) {
            string gradient = (i < height / 2) ? colorTop : colorBottom;
            AddText(startRow + i, startCol, gradient + "║" + ANSIColor::RESET);
            AddText(startRow + i, startCol + width - 1, gradient + "║" + ANSIColor::RESET);
        }
        
        // Bottom border
        string bottomBorder = "╚";
        for (int i = 0; i < width - 2; i++) bottomBorder += "═";
        bottomBorder += "╝";
        AddText(startRow + height - 1, startCol, colorBottom + bottomBorder + ANSIColor::RESET);
    }
    
    void AddText(int row, int col, const string& text) {
        if (row < 0 || row >= screenHeight) return;
        buffer[row] += ANSIColor::MoveCursor(row + 1, col + 1) + text;
    }
    
    void AddTextCentered(int row, int col, int width, const string& text, const string& color) {
        int padding = (width - text.length()) / 2;
        string centered(padding, ' ');
        centered += text;
        for (int i = centered.length(); i < width; i++) centered += " ";
        AddText(row, col, color + centered + ANSIColor::RESET);
    }
    
    void Render() {
        cout << ANSIColor::HideCursor();
        for (const auto& line : buffer) {
            if (!line.empty()) {
                cout << line;
            }
        }
        cout.flush();
    }
    
    void EnableAlternateBuffer() {
        cout << "\033[?1049h";  // Enter alternate buffer
    }
    
    void DisableAlternateBuffer() {
        cout << "\033[?1049l";  // Exit alternate buffer
    }
};

// ============================================================================
// GAME STRUCTURES
// ============================================================================

struct TankInfo {
    int x, y;
    int hp, maxHp;
    int score;
    char symbol;
};

struct SnakeLadderBoard {
    int playerPos;
    int diceValue;
};

struct MazeCell {
    int x, y;
    bool isWall;
    bool isPlayer;
};

struct MazeGame {
    int playerX, playerY;
    int targetX, targetY;
    int moves;
};

// ============================================================================
// GAME LOGIC CLASSES
// ============================================================================

class TankGame {
private:
    TankInfo tank1, tank2;
    int frameCount;
    
public:
    TankGame() : frameCount(0) {
        tank1 = {5, 4, 5, 5, 0, 'T'};
        tank2 = {15, 6, 5, 5, 0, 'E'};
    }
    
    void Update(char input) {
        frameCount++;
        static int turn = 0;
        
        if (input == 'w' && turn % 2 == 0 && tank1.y > 0) tank1.y--;
        if (input == 's' && turn % 2 == 0 && tank1.y < 10) tank1.y++;
        if (input == 'a' && turn % 2 == 0 && tank1.x > 0) tank1.x--;
        if (input == 'd' && turn % 2 == 0 && tank1.x < 18) tank1.x++;
        if (input == ' ' && turn % 2 == 0) { tank1.score += 10; turn++; }
        
        if (input == 'i' && turn % 2 == 1 && tank2.y > 0) tank2.y--;
        if (input == 'k' && turn % 2 == 1 && tank2.y < 10) tank2.y++;
        if (input == 'j' && turn % 2 == 1 && tank2.x > 0) tank2.x--;
        if (input == 'l' && turn % 2 == 1 && tank2.x < 18) tank2.x++;
        if (input == 'p' && turn % 2 == 1) { tank2.score += 10; turn++; }
    }
    
    void Render(Renderer& renderer, int startRow, int startCol) {
        renderer.DrawGradientBox(startRow, startCol, 32, 18, 
                                ANSIColor::YELLOW, ANSIColor::LIGHT_YELLOW, 
                                "Tank Shooting");
        
        // Grid background
        for (int y = 1; y < 16; y++) {
            string gridLine = "║ ";
            for (int x = 0; x < 20; x++) {
                if (tank1.x == x && tank1.y == y) gridLine += ANSIColor::CYAN + "T1" + ANSIColor::RESET + " ";
                else if (tank2.x == x && tank2.y == y) gridLine += ANSIColor::RED + "T2" + ANSIColor::RESET + " ";
                else gridLine += "·· ";
            }
            gridLine += "║";
            renderer.AddText(startRow + y, startCol, gridLine);
        }
        
        // Stats
        renderer.AddText(startRow + 17, startCol + 1, 
                        ANSIColor::CYAN + "T1: HP " + to_string(tank1.hp) + "/" + to_string(tank1.maxHp) + 
                        " Score: " + to_string(tank1.score) + ANSIColor::RESET);
        renderer.AddText(startRow + 17, startCol + 18,
                        ANSIColor::RED + "T2: HP " + to_string(tank2.hp) + "/" + to_string(tank2.maxHp) +
                        " Score: " + to_string(tank2.score) + ANSIColor::RESET);
    }
    
    TankInfo GetTank(int id) { return id == 1 ? tank1 : tank2; }
};

class SnakeLadderGame {
private:
    int playerPos;
    int diceValue;
    int frameCount;
    
public:
    SnakeLadderGame() : playerPos(0), diceValue(0), frameCount(0) {}
    
    void Update(char input) {
        frameCount++;
        if (input == 'r' || input == 'R') {
            diceValue = (rand() % 6) + 1;
            playerPos += diceValue;
            if (playerPos > 100) playerPos = 100;
        }
    }
    
    void Render(Renderer& renderer, int startRow, int startCol) {
        renderer.DrawGradientBox(startRow, startCol, 32, 18,
                                ANSIColor::GREEN, ANSIColor::LIGHT_GREEN,
                                "Snake & Ladder");
        
        // Board visualization
        int boardRow = startRow + 1;
        for (int row = 0; row < 5; row++) {
            string boardLine = "║ ";
            for (int col = 0; col < 5; col++) {
                int pos = 100 - (row * 5 + col);
                if (pos == playerPos) {
                    boardLine += ANSIColor::LIGHT_CYAN + "P" + ANSIColor::RESET + " ";
                } else if (pos % 5 == 0) {
                    boardLine += ANSIColor::LIGHT_YELLOW + "▲" + ANSIColor::RESET + " ";
                } else if (pos % 7 == 0) {
                    boardLine += ANSIColor::RED + "▼" + ANSIColor::RESET + " ";
                } else {
                    boardLine += ANSIColor::DIM + to_string(pos).substr(0, 1) + ANSIColor::RESET + " ";
                }
            }
            boardLine += "║";
            renderer.AddText(boardRow++, startCol, boardLine);
        }
        
        renderer.AddText(startRow + 6, startCol + 1,
                        ANSIColor::YELLOW + string(28, '-') + ANSIColor::RESET);
        
        renderer.AddText(startRow + 7, startCol + 1,
                        ANSIColor::LIGHT_CYAN + "Position: " + to_string(playerPos) + ANSIColor::RESET);
        renderer.AddText(startRow + 8, startCol + 1,
                        ANSIColor::LIGHT_YELLOW + "Dice: " + to_string(diceValue) + ANSIColor::RESET);
        renderer.AddText(startRow + 9, startCol + 1,
                        ANSIColor::GREEN + "Press [R] to Roll" + ANSIColor::RESET);
        
        for (int i = 10; i < 16; i++) {
            renderer.AddText(startRow + i, startCol + 1, string(28, ' '));
        }
    }
};

class MazeGameEngine {
private:
    int playerX, playerY;
    int targetX, targetY;
    int moves;
    
    // Simple 10x8 maze
    string maze[10] = {
        "##########",
        "#P.......#",
        "#.#####.##",
        "#.....#.##",
        "####..#..#",
        "#.....#.##",
        "#.#####.##",
        "#.......X#",
        "#########",
    };
    
public:
    MazeGameEngine() : playerX(1), playerY(1), targetX(8), targetY(7), moves(0) {}
    
    void Update(char input) {
        int newX = playerX;
        int newY = playerY;
        
        if (input == 'w' || input == '8') newY--;
        if (input == 's' || input == '2') newY++;
        if (input == 'a' || input == '4') newX--;
        if (input == 'd' || input == '6') newX++;
        
        if (newX > 0 && newX < 9 && newY > 0 && newY < 9 && maze[newY][newX] != '#') {
            playerX = newX;
            playerY = newY;
            moves++;
        }
    }
    
    void Render(Renderer& renderer, int startRow, int startCol) {
        renderer.DrawGradientBox(startRow, startCol, 32, 18,
                                ANSIColor::BLUE, ANSIColor::LIGHT_BLUE,
                                "Maze Explorer");
        
        // Draw maze
        int mazeRow = startRow + 1;
        for (int y = 0; y < 9; y++) {
            string mazeDisplay = "║ ";
            for (int x = 0; x < 10; x++) {
                if (x == playerX && y == playerY) {
                    mazeDisplay += ANSIColor::LIGHT_CYAN + "P" + ANSIColor::RESET;
                } else if (x == targetX && y == targetY) {
                    mazeDisplay += ANSIColor::LIGHT_YELLOW + "X" + ANSIColor::RESET;
                } else if (maze[y][x] == '#') {
                    mazeDisplay += ANSIColor::BLUE + "█" + ANSIColor::RESET;
                } else {
                    mazeDisplay += " ";
                }
            }
            mazeDisplay += " ║";
            renderer.AddText(mazeRow++, startCol, mazeDisplay);
        }
        
        renderer.AddText(startRow + 10, startCol + 1,
                        ANSIColor::YELLOW + string(28, '-') + ANSIColor::RESET);
        
        renderer.AddText(startRow + 11, startCol + 1,
                        ANSIColor::CYAN + "Pos: (" + to_string(playerX) + "," + to_string(playerY) + 
                        ")  Target: (" + to_string(targetX) + "," + to_string(targetY) + ")" + ANSIColor::RESET);
        
        renderer.AddText(startRow + 12, startCol + 1,
                        ANSIColor::GREEN + "Moves: " + to_string(moves) + ANSIColor::RESET);
        
        if (playerX == targetX && playerY == targetY) {
            renderer.AddText(startRow + 13, startCol + 1,
                            ANSIColor::LIGHT_GREEN + ANSIColor::BOLD + "★ MAZE COMPLETE! ★" + ANSIColor::RESET);
        }
    }
};

// ============================================================================
// MAIN APPLICATION
// ============================================================================

int main() {
    // Setup console
    system("mode con: cols=130 lines=45");
    system("title Multi-Panel Terminal Game Dashboard");
    
    Renderer renderer(130, 45);
    TankGame tankGame;
    SnakeLadderGame snakeGame;
    MazeGameEngine mazeGame;
    
    renderer.EnableAlternateBuffer();
    cout << ANSIColor::HideCursor();
    
    int frameCount = 0;
    bool running = true;
    
    while (running && frameCount < 300) {  // 300 frames = 30 seconds at 10 FPS
        renderer.Clear();
        
        // Top banner
        renderer.AddText(0, 0, ANSIColor::BOLD + ANSIColor::LIGHT_MAGENTA + 
                        "═══════════════════════════ MULTIPLAYER TERMINAL GAME DASHBOARD ═══════════════════════════" + 
                        ANSIColor::RESET);
        
        // Render three panels side-by-side
        tankGame.Render(renderer, 2, 2);
        snakeGame.Render(renderer, 2, 36);
        mazeGame.Render(renderer, 2, 70);
        
        // Bottom HUD
        renderer.AddText(21, 0, ANSIColor::BOLD + ANSIColor::LIGHT_CYAN + 
                        "┌─────────────────────────────────────────────────────────────────────────────────────────────────────────────┐" + 
                        ANSIColor::RESET);
        
        renderer.AddText(22, 0, ANSIColor::LIGHT_CYAN + "│ " + ANSIColor::RESET +
                        ANSIColor::YELLOW + "[TANK]" + ANSIColor::RESET + " WASD+Space(shoot) " +
                        "│ " +
                        ANSIColor::GREEN + "[SNAKE]" + ANSIColor::RESET + " Press R to Roll " +
                        "│ " +
                        ANSIColor::BLUE + "[MAZE]" + ANSIColor::RESET + " WASD to Move " +
                        "│ " +
                        ANSIColor::WHITE + "Q: Quit" + ANSIColor::RESET +
                        "                                                 " + ANSIColor::LIGHT_CYAN + "│" + ANSIColor::RESET);
        
        renderer.AddText(23, 0, ANSIColor::BOLD + ANSIColor::LIGHT_CYAN + 
                        "├─────────────────────────────────────────────────────────────────────────────────────────────────────────────┤" + 
                        ANSIColor::RESET);
        
        renderer.AddText(24, 2, ANSIColor::DIM + 
                        "Frame: " + to_string(frameCount) + " | FPS: 10 | Double Buffered | ANSI Colors Enabled" + 
                        ANSIColor::RESET);
        
        renderer.AddText(25, 0, ANSIColor::BOLD + ANSIColor::LIGHT_CYAN + 
                        "└─────────────────────────────────────────────────────────────────────────────────────────────────────────────┘" + 
                        ANSIColor::RESET);
        
        renderer.Render();
        
        // Input handling
        if (_kbhit()) {
            char input = _getch();
            if (input == 'q' || input == 'Q') {
                running = false;
            } else {
                tankGame.Update(input);
                snakeGame.Update(input);
                mazeGame.Update(input);
            }
        }
        
        // Throttle to 10 FPS
        Sleep(100);
        frameCount++;
    }
    
    // Cleanup
    cout << ANSIColor::ShowCursor();
    renderer.DisableAlternateBuffer();
    cout << ANSIColor::RESET;
    
    cout << "\n\n" << ANSIColor::LIGHT_GREEN + ANSIColor::BOLD << 
            "╔════════════════════════════════════════════════════╗\n" <<
            "║   Thank you for playing Terminal Game Dashboard!  ║\n" <<
            "║          Created with Advanced Terminal UI         ║\n" <<
            "╚════════════════════════════════════════════════════╝" 
            << ANSIColor::RESET << "\n\n";
    
    return 0;
}
