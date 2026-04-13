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
// COLOR & STYLING SYSTEM
// ============================================================================

class Style {
public:
    static const string BLACK, RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN, WHITE;
    static const string GRAY, L_RED, L_GREEN, L_YELLOW, L_BLUE, L_MAGENTA, L_CYAN, L_WHITE;
    static const string RESET, BOLD, DIM;
    
    static string MoveCursor(int row, int col) {
        return "\033[" + to_string(row) + ";" + to_string(col) + "H";
    }
    
    static string HideCursor() { return "\033[?25l"; }
    static string ShowCursor() { return "\033[?25h"; }
};

const string Style::BLACK = "\033[30m";
const string Style::RED = "\033[31m";
const string Style::GREEN = "\033[32m";
const string Style::YELLOW = "\033[33m";
const string Style::BLUE = "\033[34m";
const string Style::MAGENTA = "\033[35m";
const string Style::CYAN = "\033[36m";
const string Style::WHITE = "\033[37m";
const string Style::GRAY = "\033[90m";
const string Style::L_RED = "\033[91m";
const string Style::L_GREEN = "\033[92m";
const string Style::L_YELLOW = "\033[93m";
const string Style::L_BLUE = "\033[94m";
const string Style::L_MAGENTA = "\033[95m";
const string Style::L_CYAN = "\033[96m";
const string Style::L_WHITE = "\033[97m";
const string Style::RESET = "\033[0m";
const string Style::BOLD = "\033[1m";
const string Style::DIM = "\033[2m";

// ============================================================================
// PROFESSIONAL FRAME SYSTEM
// ============================================================================

class GameFrame {
private:
    int width, height;
    string title;
    string color;
    string contentColor;
    
public:
    GameFrame(int w, int h, const string& t, const string& c, const string& cc)
        : width(w), height(h), title(t), color(c), contentColor(cc) {}
    
    void DrawTop() {
        cout << color << "╔";
        int titleLen = title.length();
        int padding = (width - 4 - titleLen) / 2;
        
        for (int i = 0; i < padding; i++) cout << "═";
        cout << " " << Style::BOLD << title << Style::RESET << color << " ";
        for (int i = 0; i < width - 4 - padding - titleLen - 2; i++) cout << "═";
        cout << "╗" << Style::RESET << "\n";
    }
    
    void DrawSide() {
        cout << color << "║" << Style::RESET;
    }
    
    void DrawEndSide() {
        cout << color << " ║" << Style::RESET;
    }
    
    void DrawBottom() {
        cout << color << "╚" << string(width - 2, '═') << "╝" << Style::RESET << "\n";
    }
    
    void DrawLine(const string& content) {
        DrawSide();
        int contentLen = content.length();
        int padding = width - 4 - contentLen;
        cout << contentColor << " " << content;
        for (int i = 0; i < padding; i++) cout << " ";
        cout << Style::RESET;
        DrawEndSide();
        cout << "\n";
    }
    
    void DrawHLine() {
        cout << color << "╠" << string(width - 2, '═') << "╣" << Style::RESET << "\n";
    }
    
    void DrawBlankLine() {
        DrawSide();
        for (int i = 0; i < width - 2; i++) cout << " ";
        DrawEndSide();
        cout << "\n";
    }
};

// ============================================================================
// TANK GAME WITH FRAME
// ============================================================================

struct TankPlayer {
    int x, y, hp, maxHp, score;
    string name;
};

class TankGameWithFrame {
private:
    TankPlayer p1, p2;
    int frameCount, currentTurn;
    
public:
    TankGameWithFrame() : frameCount(0), currentTurn(0) {
        p1 = {5, 4, 5, 5, 0, "Tank 1"};
        p2 = {20, 6, 5, 5, 0, "Tank 2"};
    }
    
    void Update(char input) {
        frameCount++;
        if (frameCount > 150) return;
        
        input = tolower(input);
        if (currentTurn % 2 == 0) {
            if (input == 'w' && p1.y > 1) p1.y--;
            if (input == 's' && p1.y < 10) p1.y++;
            if (input == 'a' && p1.x > 1) p1.x--;
            if (input == 'd' && p1.x < 23) p1.x++;
            if (input == ' ') { p1.score += 10; currentTurn++; }
        } else {
            if (input == 'i' && p2.y > 1) p2.y--;
            if (input == 'k' && p2.y < 10) p2.y++;
            if (input == 'j' && p2.x > 1) p2.x--;
            if (input == 'l' && p2.x < 23) p2.x++;
            if (input == 'p') { p2.score += 10; currentTurn++; }
        }
    }
    
    void Render() {
        system("cls");
        
        GameFrame frame(60, 20, "TANK SHOOTING GAME", Style::L_YELLOW, Style::CYAN);
        frame.DrawTop();
        frame.DrawBlankLine();
        
        // Game arena
        frame.DrawLine("Game Arena:");
        string arena = "";
        for (int x = 0; x < 25; x++) {
            if (p1.x == x && p1.y == 0) arena += Style::L_CYAN + "T1" + Style::RESET;
            else if (p2.x == x && p2.y == 0) arena += Style::L_RED + "T2" + Style::RESET;
            else arena += "..";
        }
        frame.DrawLine(" " + arena);
        frame.DrawBlankLine();
        
        // Player 1 stats
        frame.DrawLine(Style::L_CYAN + "P1: " + p1.name + " | HP: " + to_string(p1.hp) + 
                      "/" + to_string(p1.maxHp) + " | Score: " + to_string(p1.score) + Style::RESET);
        frame.DrawLine(" Pos: (" + to_string(p1.x) + "," + to_string(p1.y) + 
                      ") | Controls: WASD+SPACE");
        
        frame.DrawBlankLine();
        
        // Player 2 stats
        frame.DrawLine(Style::L_RED + "P2: " + p2.name + " | HP: " + to_string(p2.hp) + 
                      "/" + to_string(p2.maxHp) + " | Score: " + to_string(p2.score) + Style::RESET);
        frame.DrawLine(" Pos: (" + to_string(p2.x) + "," + to_string(p2.y) + 
                      ") | Controls: IJKL+P");
        
        frame.DrawBlankLine();
        frame.DrawHLine();
        frame.DrawLine("Frame: " + to_string(frameCount) + "/150  |  Turn: P" + 
                      to_string((currentTurn % 2) + 1));
        frame.DrawLine("Press Q to quit");
        frame.DrawBlankLine();
        frame.DrawBottom();
    }
    
    bool IsRunning() { return frameCount < 150; }
    char GetInput() {
        if (_kbhit()) return _getch();
        return '\0';
    }
};

// ============================================================================
// SNAKE LADDER GAME WITH FRAME
// ============================================================================

class SnakeGameWithFrame {
private:
    int playerPos, frameCount, diceValue;
    
public:
    SnakeGameWithFrame() : playerPos(1), frameCount(0), diceValue(0) {}
    
    void Update(char input) {
        frameCount++;
        if (input == 'r' || input == 'R') {
            diceValue = (rand() % 6) + 1;
            playerPos += diceValue;
            if (playerPos > 100) playerPos = 100;
        }
    }
    
    void Render() {
        system("cls");
        
        GameFrame frame(60, 22, "SNAKE & LADDER GAME", Style::L_GREEN, Style::GREEN);
        frame.DrawTop();
        frame.DrawBlankLine();
        
        frame.DrawLine("Board (simplified view):");
        frame.DrawBlankLine();
        
        for (int row = 0; row < 5; row++) {
            string boardRow = " ";
            for (int col = 0; col < 5; col++) {
                int pos = 100 - (row * 5 + col);
                if (pos == playerPos) {
                    boardRow += Style::L_CYAN + "[P]" + Style::RESET + " ";
                } else if (pos % 7 == 0) {
                    boardRow += Style::L_GREEN + "[L]" + Style::RESET + " ";
                } else if (pos % 11 == 0) {
                    boardRow += Style::L_RED + "[S]" + Style::RESET + " ";
                } else {
                    boardRow += "[" + to_string(pos % 10) + "] ";
                }
            }
            frame.DrawLine(boardRow);
        }
        
        frame.DrawBlankLine();
        frame.DrawHLine();
        frame.DrawLine("Position: " + to_string(playerPos) + "/100");
        frame.DrawLine("Last Dice: " + to_string(diceValue));
        frame.DrawBlankLine();
        frame.DrawLine("Press [R] to Roll Dice");
        frame.DrawLine("Press [Q] to Quit");
        frame.DrawBlankLine();
        frame.DrawBottom();
    }
    
    bool IsRunning() { return frameCount < 200; }
    char GetInput() {
        if (_kbhit()) return _getch();
        return '\0';
    }
};

// ============================================================================
// MAZE GAME WITH FRAME
// ============================================================================

class MazeGameWithFrame {
private:
    int playerX, playerY, frameCount, moves;
    const int targetX = 8, targetY = 7;
    
    string maze[10] = {
        "##########",
        "#P.......#",
        "#.#####.##",
        "#.....#.##",
        "####..#..#",
        "#.....#.##",
        "#.#####.##",
        "#.......X#",
        "##########"
    };
    
public:
    MazeGameWithFrame() : playerX(1), playerY(1), frameCount(0), moves(0) {}
    
    void Update(char input) {
        frameCount++;
        int newX = playerX, newY = playerY;
        
        input = tolower(input);
        if (input == 'w') newY--;
        if (input == 's') newY++;
        if (input == 'a') newX--;
        if (input == 'd') newX++;
        
        if (newX > 0 && newX < 9 && newY > 0 && newY < 9 && maze[newY][newX] != '#') {
            playerX = newX;
            playerY = newY;
            moves++;
        }
    }
    
    void Render() {
        system("cls");
        
        GameFrame frame(60, 18, "MAZE EXPLORER", Style::L_BLUE, Style::BLUE);
        frame.DrawTop();
        frame.DrawBlankLine();
        
        frame.DrawLine("Navigate the maze to reach the exit!");
        frame.DrawBlankLine();
        
        for (int y = 0; y < 9; y++) {
            string mazeLine = " ";
            for (int x = 0; x < 10; x++) {
                if (x == playerX && y == playerY) {
                    mazeLine += Style::L_CYAN + "P" + Style::RESET;
                } else if (x == targetX && y == targetY) {
                    mazeLine += Style::L_YELLOW + "X" + Style::RESET;
                } else if (maze[y][x] == '#') {
                    mazeLine += Style::L_RED + "#" + Style::RESET;
                } else {
                    mazeLine += ".";
                }
            }
            frame.DrawLine(mazeLine);
        }
        
        frame.DrawBlankLine();
        frame.DrawHLine();
        frame.DrawLine("Position: (" + to_string(playerX) + "," + to_string(playerY) + 
                      ")  Target: (" + to_string(targetX) + "," + to_string(targetY) + ")");
        frame.DrawLine("Moves: " + to_string(moves));
        
        if (playerX == targetX && playerY == targetY) {
            frame.DrawLine(Style::L_GREEN + Style::BOLD + "★ MAZE COMPLETE! ★" + Style::RESET);
        }
        
        frame.DrawLine("Controls: WASD  |  Press Q to Quit");
        frame.DrawBlankLine();
        frame.DrawBottom();
    }
    
    bool IsRunning() { return frameCount < 150 || (playerX != targetX || playerY != targetY); }
    char GetInput() {
        if (_kbhit()) return _getch();
        return '\0';
    }
};

// ============================================================================
// MAIN GAME SELECTOR
// ============================================================================

class GameSelector {
public:
    void ShowMenu() {
        while (true) {
            system("cls");
            
            cout << Style::BOLD + Style::L_MAGENTA;
            cout << "\n╔══════════════════════════════════════════════════════════╗\n";
            cout << "║                                                          ║\n";
            cout << "║          🎮 ADVANCED TERMINAL GAME COLLECTION 🎮         ║\n";
            cout << "║                                                          ║\n";
            cout << "║                    CHOOSE YOUR GAME                      ║\n";
            cout << "║                                                          ║\n";
            cout << "╚══════════════════════════════════════════════════════════╝" << Style::RESET;
            cout << "\n\n";
            
            cout << Style::BOLD + Style::L_CYAN << "  AVAILABLE GAMES:\n" << Style::RESET;
            cout << Style::CYAN << "  " << string(60, '-') << Style::RESET << "\n\n";
            
            cout << Style::L_YELLOW << "  [1] TANK SHOOTING GAME" << Style::RESET << "\n";
            cout << Style::DIM << "      Two players battle for supremacy!\n";
            cout << "      Player 1: WASD + SPACE | Player 2: IJKL + P\n" << Style::RESET << "\n";
            
            cout << Style::L_GREEN << "  [2] SNAKE & LADDER" << Style::RESET << "\n";
            cout << Style::DIM << "      Classic board game with dice rolls!\n";
            cout << "      Press R to roll the dice and climb to victory\n" << Style::RESET << "\n";
            
            cout << Style::L_BLUE << "  [3] MAZE EXPLORER" << Style::RESET << "\n";
            cout << Style::DIM << "      Navigate through maze to the exit!\n";
            cout << "      Use WASD to move, reach X to win\n" << Style::RESET << "\n";
            
            cout << Style::CYAN << "  " << string(60, '-') << Style::RESET << "\n";
            cout << "\n" << Style::BOLD + Style::L_WHITE << "  CONTROLS:\n" << Style::RESET;
            cout << Style::WHITE << "  [1-3]  Play Game\n";
            cout << "  [Q]    Quit\n" << Style::RESET << "\n\n";
            
            cout << Style::L_MAGENTA << "  Enter your choice: " << Style::RESET;
            char choice = _getch();
            
            if (choice == 'q' || choice == 'Q') {
                system("cls");
                cout << "\n" << Style::L_GREEN + Style::BOLD;
                cout << "╔════════════════════════════════════════╗\n";
                cout << "║  Thanks for playing! See you soon! ⚡ ║\n";
                cout << "╚════════════════════════════════════════╝\n";
                cout << Style::RESET << "\n";
                return;
            }
            
            if (choice == '1') PlayTankGame();
            else if (choice == '2') PlaySnakeGame();
            else if (choice == '3') PlayMazeGame();
        }
    }
    
private:
    void PlayTankGame() {
        TankGameWithFrame game;
        
        while (game.IsRunning()) {
            game.Render();
            char input = game.GetInput();
            if (input == 'q' || input == 'Q') break;
            game.Update(input);
            Sleep(100);
        }
        
        cout << "\n" << Style::L_YELLOW + Style::BOLD << "Game Over! Press any key to return to menu..." << Style::RESET;
        _getch();
    }
    
    void PlaySnakeGame() {
        SnakeGameWithFrame game;
        
        while (game.IsRunning()) {
            game.Render();
            char input = game.GetInput();
            if (input == 'q' || input == 'Q') break;
            game.Update(input);
            Sleep(100);
        }
        
        cout << "\n" << Style::L_GREEN + Style::BOLD << "Game Over! Press any key to return to menu..." << Style::RESET;
        _getch();
    }
    
    void PlayMazeGame() {
        MazeGameWithFrame game;
        
        while (game.IsRunning()) {
            game.Render();
            char input = game.GetInput();
            if (input == 'q' || input == 'Q') break;
            game.Update(input);
            Sleep(100);
        }
        
        cout << "\n" << Style::L_BLUE + Style::BOLD << "Game Over! Press any key to return to menu..." << Style::RESET;
        _getch();
    }
};

// ============================================================================
// MAIN
// ============================================================================

int main() {
    system("mode con: cols=75 lines=45");
    system("title Terminal Game Collection");
    
    cout << Style::HideCursor();
    
    GameSelector selector;
    selector.ShowMenu();
    
    cout << Style::ShowCursor();
    cout << Style::RESET;
    
    return 0;
}
