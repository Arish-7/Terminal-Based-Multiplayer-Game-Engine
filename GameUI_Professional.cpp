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

using namespace std;

// ============================================================================
// ANSI COLOR & UTILITIES
// ============================================================================

class Color {
public:
    // Colors
    static const string BLACK, RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN, WHITE;
    static const string GRAY, LIGHT_RED, LIGHT_GREEN, LIGHT_YELLOW;
    static const string LIGHT_BLUE, LIGHT_MAGENTA, LIGHT_CYAN, LIGHT_WHITE;
    
    // Styles
    static const string RESET, BOLD, DIM, ITALIC, UNDERLINE;
    
    static string MoveCursor(int row, int col) {
        return "\033[" + to_string(row) + ";" + to_string(col) + "H";
    }
    
    static string HideCursor() { return "\033[?25l"; }
    static string ShowCursor() { return "\033[?25h"; }
    static string ClearLine() { return "\033[2K"; }
};

const string Color::BLACK = "\033[30m";
const string Color::RED = "\033[31m";
const string Color::GREEN = "\033[32m";
const string Color::YELLOW = "\033[33m";
const string Color::BLUE = "\033[34m";
const string Color::MAGENTA = "\033[35m";
const string Color::CYAN = "\033[36m";
const string Color::WHITE = "\033[37m";
const string Color::GRAY = "\033[90m";
const string Color::LIGHT_RED = "\033[91m";
const string Color::LIGHT_GREEN = "\033[92m";
const string Color::LIGHT_YELLOW = "\033[93m";
const string Color::LIGHT_BLUE = "\033[94m";
const string Color::LIGHT_MAGENTA = "\033[95m";
const string Color::LIGHT_CYAN = "\033[96m";
const string Color::LIGHT_WHITE = "\033[97m";
const string Color::RESET = "\033[0m";
const string Color::BOLD = "\033[1m";
const string Color::DIM = "\033[2m";
const string Color::ITALIC = "\033[3m";
const string Color::UNDERLINE = "\033[4m";

// ============================================================================
// WINDOW RENDERER - Professional IDE-Style UI
// ============================================================================

class WindowRenderer {
private:
    struct Window {
        int x, y, width, height;
        string title;
        string icon;
        string color;
        bool active;
        vector<string> content;
    };
    
    vector<Window> windows;
    stringstream buffer;
    
public:
    WindowRenderer() {}
    
    void AddWindow(int x, int y, int width, int height, 
                   const string& title, const string& icon, const string& color) {
        Window w;
        w.x = x;
        w.y = y;
        w.width = width;
        w.height = height;
        w.title = title;
        w.icon = icon;
        w.color = color;
        w.active = false;
        windows.push_back(w);
    }
    
    void SetWindowContent(int windowIdx, const vector<string>& content) {
        if (windowIdx < windows.size()) {
            windows[windowIdx].content = content;
        }
    }
    
    void SetActiveWindow(int windowIdx) {
        for (size_t i = 0; i < windows.size(); i++) {
            windows[i].active = (i == windowIdx);
        }
    }
    
    void DrawTitleBar(int windowIdx, int row, int col, int width) {
        Window& w = windows[windowIdx];
        
        // Build title bar
        string titleBar = "";
        
        // Active indicator and icon
        if (w.active) {
            titleBar += Color::BOLD + Color::LIGHT_CYAN + "[●] ";
        } else {
            titleBar += Color::DIM + Color::GRAY + "[○] ";
        }
        
        // Icon
        titleBar += Color::BOLD + w.color + w.icon + " ";
        
        // Title
        titleBar += Color::BOLD + w.color + w.title;
        
        // Padding
        int used = 5 + w.icon.length() + 1 + w.title.length();
        for (int i = used; i < width - 4; i++) {
            titleBar += " ";
        }
        
        // Close button
        titleBar += Color::LIGHT_RED + "[X]" + Color::RESET;
        
        buffer << Color::MoveCursor(row, col) << titleBar << Color::RESET;
    }
    
    void DrawWindowBorder(int windowIdx, int row, int col, int width, int height) {
        Window& w = windows[windowIdx];
        string borderColor = w.active ? w.color : Color::GRAY;
        
        // Top border
        buffer << Color::MoveCursor(row, col) << borderColor << "┌";
        for (int i = 0; i < width - 2; i++) buffer << "─";
        buffer << "┐" << Color::RESET;
        
        // Side borders
        for (int i = 1; i < height - 1; i++) {
            buffer << Color::MoveCursor(row + i, col) << borderColor << "│" << Color::RESET;
            buffer << Color::MoveCursor(row + i, col + width - 1) << borderColor << "│" << Color::RESET;
        }
        
        // Bottom border
        buffer << Color::MoveCursor(row + height - 1, col) << borderColor << "└";
        for (int i = 0; i < width - 2; i++) buffer << "─";
        buffer << "┘" << Color::RESET;
    }
    
    void DrawWindowContent(int windowIdx, int row, int col, int width, int height) {
        Window& w = windows[windowIdx];
        
        int contentStartRow = row + 1;
        int contentHeight = height - 2;
        int contentWidth = width - 2;
        
        int lineIdx = 0;
        for (int i = 0; i < contentHeight; i++) {
            string line = "";
            line += " ";  // Left padding
            
            if (lineIdx < w.content.size()) {
                string content = w.content[lineIdx];
                if (content.length() > contentWidth - 2) {
                    content = content.substr(0, contentWidth - 2);
                }
                line += content;
                for (int j = content.length(); j < contentWidth - 1; j++) {
                    line += " ";
                }
            } else {
                for (int j = 0; j < contentWidth - 1; j++) {
                    line += " ";
                }
            }
            line += " ";  // Right padding
            
            buffer << Color::MoveCursor(contentStartRow + i, col) << Color::RESET << line;
            lineIdx++;
        }
    }
    
    void DrawWindow(int windowIdx) {
        if (windowIdx >= windows.size()) return;
        
        Window& w = windows[windowIdx];
        
        // Title bar
        DrawTitleBar(windowIdx, w.y, w.x, w.width);
        
        // Border
        DrawWindowBorder(windowIdx, w.y + 1, w.x, w.width, w.height - 1);
        
        // Content
        DrawWindowContent(windowIdx, w.y + 1, w.x, w.width, w.height - 1);
    }
    
    void DrawAllWindows() {
        for (size_t i = 0; i < windows.size(); i++) {
            DrawWindow(i);
        }
    }
    
    void DrawStatusBar(int screenHeight, const string& status) {
        buffer << Color::MoveCursor(screenHeight, 1)
               << Color::BOLD + Color::LIGHT_CYAN
               << "═══════════════════════════════════════════════════════════════════════════════════════════════════"
               << Color::RESET;
        
        buffer << Color::MoveCursor(screenHeight + 1, 1)
               << Color::LIGHT_GREEN << "  " << status << Color::RESET;
        
        buffer << Color::MoveCursor(screenHeight + 2, 1)
               << Color::BOLD + Color::LIGHT_CYAN
               << "═══════════════════════════════════════════════════════════════════════════════════════════════════"
               << Color::RESET;
    }
    
    void Render() {
        cout << Color::HideCursor();
        
        // Clear and draw
        DrawAllWindows();
        
        // Output buffer
        cout << buffer.str();
        cout.flush();
        
        buffer.str("");
        buffer.clear();
    }
    
    int GetWindowCount() { return windows.size(); }
};

// ============================================================================
// GAME LOGIC
// ============================================================================

class GameEngine {
private:
    struct Tank {
        int x, y, hp, maxHp, score;
    };
    
    struct SnakeBoard {
        int position;
    };
    
    struct Maze {
        int x, y, targetX, targetY, moves;
        string maze[10] = {
            "##########",
            "#P.......#",
            "#.#####.##",
            "#.....#.##",
            "####..#..#",
            "#.....#.##",
            "#.#####.##",
            "#.......X#",
            "##########",
            ""
        };
        
        Maze() : x(1), y(1), targetX(8), targetY(7), moves(0) {}
    };
    
    Tank tank1, tank2;
    SnakeBoard snake;
    Maze maze;
    int frameCount;
    int selectedGame;
    
public:
    GameEngine() : frameCount(0), selectedGame(0) {
        InitGame();
    }
    
    void InitGame() {
        tank1 = {5, 4, 5, 5, 0};
        tank2 = {15, 6, 5, 5, 0};
        snake = {0};
        maze = Maze();  // Use default constructor
        frameCount = 0;
    }
    
    void ProcessInput(char input) {
        input = tolower(input);
        
        // Tank controls
        if (input == 'w' && tank1.y > 0) tank1.y--;
        if (input == 's' && tank1.y < 10) tank1.y++;
        if (input == 'a' && tank1.x > 0) tank1.x--;
        if (input == 'd' && tank1.x < 18) tank1.x++;
        if (input == ' ') tank1.score += 10;
        
        // Snake controls
        if (input == 'r') snake.position += (rand() % 6) + 1;
        if (snake.position > 100) snake.position = 100;
        
        // Maze controls
        if (input == 'i' && maze.y > 0 && maze.maze[maze.y - 1][maze.x] != '#') maze.y--;
        if (input == 'k' && maze.y < 8 && maze.maze[maze.y + 1][maze.x] != '#') maze.y++;
        if (input == 'j' && maze.x > 0 && maze.maze[maze.y][maze.x - 1] != '#') maze.x--;
        if (input == 'l' && maze.x < 9 && maze.maze[maze.y][maze.x + 1] != '#') maze.x++;
    }
    
    void Update() {
        frameCount++;
        
        // AI for tank2
        if (frameCount % 5 == 0) {
            int rand_dir = rand() % 4;
            if (rand_dir == 0 && tank2.y > 0) tank2.y--;
            if (rand_dir == 1 && tank2.y < 10) tank2.y++;
            if (rand_dir == 2 && tank2.x > 0) tank2.x--;
            if (rand_dir == 3 && tank2.x < 18) tank2.x++;
        }
    }
    
    vector<string> GetTankGameContent() {
        vector<string> content;
        
        // Header
        content.push_back(Color::BOLD + Color::CYAN + "Tank Battle Arena - 20x12" + Color::RESET);
        content.push_back("");
        
        // Grid
        for (int y = 0; y < 10; y++) {
            string row = "  ";
            for (int x = 0; x < 20; x++) {
                if (tank1.x == x && tank1.y == y) {
                    row += Color::CYAN + "T1" + Color::RESET + " ";
                } else if (tank2.x == x && tank2.y == y) {
                    row += Color::RED + "T2" + Color::RESET + " ";
                } else {
                    row += ".. ";
                }
            }
            content.push_back(row);
        }
        
        content.push_back("");
        content.push_back("  " + Color::CYAN + "Tank1: HP " + to_string(tank1.hp) + "/" + to_string(tank1.maxHp) +
                         "  Score: " + to_string(tank1.score) + Color::RESET);
        content.push_back("  " + Color::RED + "Tank2: HP " + to_string(tank2.hp) + "/" + to_string(tank2.maxHp) +
                         "  Score: " + to_string(tank2.score) + Color::RESET);
        
        return content;
    }
    
    vector<string> GetSnakeGameContent() {
        vector<string> content;
        
        content.push_back(Color::BOLD + Color::GREEN + "Snake & Ladder Board" + Color::RESET);
        content.push_back("");
        
        // Small board display
        for (int row = 0; row < 5; row++) {
            string boardRow = "  ";
            for (int col = 0; col < 5; col++) {
                int pos = 100 - (row * 5 + col);
                if (pos == snake.position) {
                    boardRow += Color::LIGHT_CYAN + "[*]" + Color::RESET + " ";
                } else if (pos % 11 == 0) {
                    boardRow += Color::LIGHT_YELLOW + " ^ " + Color::RESET + " ";
                } else if (pos % 13 == 0) {
                    boardRow += Color::RED + " v " + Color::RESET + " ";
                } else {
                    boardRow += "  " + to_string(pos % 10) + " ";
                }
            }
            content.push_back(boardRow);
        }
        
        content.push_back("");
        content.push_back("  " + Color::LIGHT_CYAN + "Player Position: " + to_string(snake.position) + Color::RESET);
        content.push_back("  " + Color::YELLOW + "Press [R] to roll dice" + Color::RESET);
        
        return content;
    }
    
    vector<string> GetMazeGameContent() {
        vector<string> content;
        
        content.push_back(Color::BOLD + Color::BLUE + "Maze Explorer" + Color::RESET);
        content.push_back("");
        
        // Maze display
        for (int y = 0; y < 9; y++) {
            string mazeRow = "  ";
            for (int x = 0; x < 10; x++) {
                if (x == maze.x && y == maze.y) {
                    mazeRow += Color::LIGHT_CYAN + "P" + Color::RESET + " ";
                } else if (x == maze.targetX && y == maze.targetY) {
                    mazeRow += Color::LIGHT_YELLOW + "X" + Color::RESET + " ";
                } else if (maze.maze[y][x] == '#') {
                    mazeRow += Color::BLUE + "#" + Color::RESET + " ";
                } else {
                    mazeRow += ". ";
                }
            }
            content.push_back(mazeRow);
        }
        
        content.push_back("");
        content.push_back("  " + Color::CYAN + "Position: (" + to_string(maze.x) + "," + to_string(maze.y) + 
                         ")  Moves: " + to_string(maze.moves) + Color::RESET);
        
        return content;
    }
    
    int GetFrameCount() { return frameCount; }
};

// ============================================================================
// MAIN APPLICATION
// ============================================================================

int main() {
    system("mode con: cols=130 lines=45");
    system("title Advanced Terminal Game UI");
    
    WindowRenderer renderer;
    GameEngine game;
    
    // Create 3 windows side by side
    renderer.AddWindow(2, 2, 40, 20, "Tank Shooting", "DT", Color::LIGHT_YELLOW);
    renderer.AddWindow(44, 2, 40, 20, "Snake Ladder", "SL", Color::LIGHT_GREEN);
    renderer.AddWindow(86, 2, 40, 20, "Maze Explorer", "MZ", Color::LIGHT_BLUE);
    
    renderer.SetActiveWindow(0);
    
    int frameCount = 0;
    bool running = true;
    
    cout << Color::HideCursor();
    
    while (running && frameCount < 500) {
        // Update game
        game.Update();
        
        // Get game content
        vector<string> tankContent = game.GetTankGameContent();
        vector<string> snakeContent = game.GetSnakeGameContent();
        vector<string> mazeContent = game.GetMazeGameContent();
        
        // Set window content
        renderer.SetWindowContent(0, tankContent);
        renderer.SetWindowContent(1, snakeContent);
        renderer.SetWindowContent(2, mazeContent);
        
        // Render all windows
        renderer.Render();
        
        // Status bar
        string status = " Frame: " + to_string(game.GetFrameCount()) + 
                       " | Windows: 3 | FPS: 10 | Buffer Mode: ON | Press [Q] to quit or select windows [1-3]";
        
        cout << Color::MoveCursor(23, 1) 
             << Color::BOLD + Color::LIGHT_CYAN 
             << string(128, '=') << Color::RESET;
        
        cout << Color::MoveCursor(24, 1) 
             << Color::LIGHT_GREEN << status << Color::RESET;
        
        cout << Color::MoveCursor(25, 1)
             << Color::BOLD + Color::LIGHT_CYAN
             << string(128, '=') << Color::RESET;
        
        cout << Color::MoveCursor(26, 1)
             << Color::DIM << "  [TANK] WASD+Space | [SNAKE] R | [MAZE] IJKL | [1-3] Select Window"
             << Color::RESET;
        
        cout.flush();
        
        // Input
        if (_kbhit()) {
            char input = _getch();
            if (input == 'q' || input == 'Q') {
                running = false;
            } else if (input == '1') {
                renderer.SetActiveWindow(0);
            } else if (input == '2') {
                renderer.SetActiveWindow(1);
            } else if (input == '3') {
                renderer.SetActiveWindow(2);
            } else {
                game.ProcessInput(input);
            }
        }
        
        // Throttle to 10 FPS
        Sleep(100);
        frameCount++;
    }
    
    cout << Color::ShowCursor() << Color::RESET << "\n";
    
    return 0;
}
