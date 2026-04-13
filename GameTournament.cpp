#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <cmath>
#include <conio.h>
using namespace std;

// ============ CONSTANTS ============
const int TANK_WIDTH = 35;
const int TANK_HEIGHT = 16;
const int SNAKE_WIDTH = 35;
const int SNAKE_HEIGHT = 16;
const int MAZE_WIDTH = 35;
const int MAZE_HEIGHT = 16;
const int PANEL_GAP = 2;

// ============ TANK GAME ============
class TankGame {
public:
    struct Tank {
        int x, y;
        int hp, maxHp;
        int score;
        char direction; // U, D, L, R
    };
    
    Tank p1, p2;
    vector<string> log;
    int round;
    int currentTurn;
    bool gameOver;
    string winner;
    
    TankGame() {
        Reset();
    }
    
    void Reset() {
        p1 = {2, 2, 50, 50, 0, 'R'};
        p2 = {TANK_WIDTH-3, TANK_HEIGHT-3, 50, 50, 0, 'L'};
        round = 1;
        currentTurn = 1;
        gameOver = false;
        winner = "";
        log.clear();
        log.push_back("[GAME START] Tank 1 vs Tank 2");
    }
    
    void ProcessInput(char key) {
        if (gameOver) return;
        
        Tank& current = (currentTurn == 1) ? p1 : p2;
        Tank& opponent = (currentTurn == 1) ? p2 : p1;
        string player = (currentTurn == 1) ? "P1" : "P2";
        
        if (key == 'w' && current.y > 1) {
            current.y--;
            current.direction = 'U';
            AddLog("[" + player + "] Moved UP");
        }
        else if (key == 's' && current.y < TANK_HEIGHT-2) {
            current.y++;
            current.direction = 'D';
            AddLog("[" + player + "] Moved DOWN");
        }
        else if (key == 'a' && current.x > 1) {
            current.x--;
            current.direction = 'L';
            AddLog("[" + player + "] Moved LEFT");
        }
        else if (key == 'd' && current.x < TANK_WIDTH-2) {
            current.x++;
            current.direction = 'R';
            AddLog("[" + player + "] Moved RIGHT");
        }
        else if (key == 'e') {
            int dist = abs(current.x - opponent.x) + abs(current.y - opponent.y);
            if (dist <= 6) {
                int damage = 8 + rand() % 7;
                opponent.hp -= damage;
                opponent.score -= 2;
                AddLog("[" + player + "] SHOT! DMG: " + to_string(damage));
                if (opponent.hp <= 0) {
                    opponent.hp = 0;
                    gameOver = true;
                    winner = player + " WINS";
                    current.score += 10;
                }
            } else {
                AddLog("[" + player + "] MISSED - Too far");
            }
        }
        else if (key == 'h') {
            int heal = 10;
            current.hp = min(current.hp + heal, current.maxHp);
            AddLog("[" + player + "] Healed +10 HP");
        }
        
        currentTurn = (currentTurn == 1) ? 2 : 1;
    }
    
    void AddLog(string msg) {
        if (log.size() > 4) log.erase(log.begin());
        log.push_back(msg);
    }
    
    void Render(int startX, int startY) {
        // Draw border
        cout << "\033[" << startY << ";" << startX << "H";
        cout << "\033[36m╔"; // Cyan
        for (int i = 0; i < TANK_WIDTH - 2; i++) cout << "═";
        cout << "╗\033[0m";
        
        // Draw title
        string title = " [T] TANK BATTLE ";
        int padL = (TANK_WIDTH - title.length()) / 2;
        cout << "\033[" << startY+1 << ";" << startX << "H";
        cout << "\033[36m║\033[33m" << string(padL, ' ') << title << string(TANK_WIDTH - padL - title.length() - 2, ' ') << "\033[36m║\033[0m";
        
        // Draw content
        for (int y = 0; y < TANK_HEIGHT; y++) {
            cout << "\033[" << (startY+2+y) << ";" << startX << "H";
            cout << "\033[36m║\033[0m";
            
            for (int x = 0; x < TANK_WIDTH - 2; x++) {
                if (p1.y == y && p1.x == x) cout << "\033[32mT\033[0m"; // Green
                else if (p2.y == y && p2.x == x) cout << "\033[31mT\033[0m"; // Red
                else cout << ".";
            }
            
            cout << "\033[36m║\033[0m";
        }
        
        // Draw bottom
        cout << "\033[" << (startY+TANK_HEIGHT+2) << ";" << startX << "H";
        cout << "\033[36m╚"; 
        for (int i = 0; i < TANK_WIDTH - 2; i++) cout << "═";
        cout << "╝\033[0m";
        
        // Draw stats
        cout << "\033[" << (startY+TANK_HEIGHT+3) << ";" << startX << "H";
        cout << "\033[32mP1 HP:" << p1.hp << "/" << p1.maxHp << "\033[0m ";
        cout << "\033[31mP2 HP:" << p2.hp << "/" << p2.maxHp << "\033[0m";
        
        // Draw log
        int logY = startY+TANK_HEIGHT+4;
        for (int i = 0; i < log.size() && i < 2; i++) {
            cout << "\033[" << (logY+i) << ";" << (startX+1) << "H";
            cout << "\033[37m" << log[i].substr(0, TANK_WIDTH-3) << "\033[0m";
        }
    }
};

// ============ SNAKE & LADDER GAME ============
class SnakeLadderGame {
public:
    struct Player {
        int position;
        int score;
        int diceRoll;
    };
    
    Player p1, p2;
    int round;
    int currentTurn;
    bool gameOver;
    string winner;
    vector<string> log;
    
    SnakeLadderGame() {
        Reset();
    }
    
    void Reset() {
        p1 = {1, 0, 0};
        p2 = {1, 0, 0};
        round = 1;
        currentTurn = 1;
        gameOver = false;
        winner = "";
        log.clear();
        log.push_back("[GAME START] Let's play!");
    }
    
    void ProcessInput(char key) {
        if (gameOver) return;
        
        Player& current = (currentTurn == 1) ? p1 : p2;
        string player = (currentTurn == 1) ? "P1" : "P2";
        
        if (key == ' ') {
            int roll = 1 + rand() % 6;
            current.position += roll;
            current.diceRoll = roll;
            
            // Check snakes and ladders
            if (current.position == 14) current.position = 5;
            else if (current.position == 28) current.position = 10;
            else if (current.position == 51) current.position = 20;
            else if (current.position == 88) current.position = 35;
            else if (current.position == 6) current.position = 15;
            else if (current.position == 20) current.position = 40;
            else if (current.position == 42) current.position = 72;
            
            if (current.position >= 100) {
                current.position = 100;
                gameOver = true;
                winner = player + " WINS";
                current.score += 20;
            }
            
            AddLog("[" + player + "] Rolled: " + to_string(roll));
            currentTurn = (currentTurn == 1) ? 2 : 1;
            round++;
        }
    }
    
    void AddLog(string msg) {
        if (log.size() > 4) log.erase(log.begin());
        log.push_back(msg);
    }
    
    void Render(int startX, int startY) {
        // Draw border
        cout << "\033[" << startY << ";" << startX << "H";
        cout << "\033[35m╔"; // Magenta
        for (int i = 0; i < SNAKE_WIDTH - 2; i++) cout << "═";
        cout << "╗\033[0m";
        
        // Title
        string title = " [S] SNAKE LADDER ";
        int padL = (SNAKE_WIDTH - title.length()) / 2;
        cout << "\033[" << startY+1 << ";" << startX << "H";
        cout << "\033[35m║\033[33m" << string(padL, ' ') << title << string(SNAKE_WIDTH - padL - title.length() - 2, ' ') << "\033[35m║\033[0m";
        
        // Content
        for (int y = 0; y < SNAKE_HEIGHT; y++) {
            cout << "\033[" << (startY+2+y) << ";" << startX << "H";
            cout << "\033[35m║\033[0m";
            
            for (int x = 0; x < SNAKE_WIDTH - 2; x++) {
                int pos = y * 10 + x;
                if (p1.position == pos) cout << "\033[32m1\033[0m";
                else if (p2.position == pos) cout << "\033[31m2\033[0m";
                else if ((pos % 10 == 0) || (pos % 5 == 0)) cout << "\033[37m+\033[0m";
                else cout << ".";
            }
            
            cout << "\033[35m║\033[0m";
        }
        
        // Bottom
        cout << "\033[" << (startY+SNAKE_HEIGHT+2) << ";" << startX << "H";
        cout << "\033[35m╚"; 
        for (int i = 0; i < SNAKE_WIDTH - 2; i++) cout << "═";
        cout << "╝\033[0m";
        
        // Stats
        cout << "\033[" << (startY+SNAKE_HEIGHT+3) << ";" << startX << "H";
        cout << "\033[32mP1: " << p1.position << "/100\033[0m ";
        cout << "\033[31mP2: " << p2.position << "/100\033[0m";
        
        // Log
        int logY = startY+SNAKE_HEIGHT+4;
        for (int i = 0; i < log.size() && i < 2; i++) {
            cout << "\033[" << (logY+i) << ";" << (startX+1) << "H";
            cout << "\033[37m" << log[i].substr(0, SNAKE_WIDTH-3) << "\033[0m";
        }
    }
};

// ============ MAZE GAME ============
class MazeGame {
public:
    struct Player {
        int x, y;
        int score;
    };
    
    Player p1, p2;
    int round;
    int currentTurn;
    bool gameOver;
    string winner;
    vector<string> log;
    bool maze[MAZE_HEIGHT][MAZE_WIDTH];
    
    MazeGame() {
        Reset();
    }
    
    void Reset() {
        p1 = {2, 2, 0};
        p2 = {MAZE_WIDTH-3, MAZE_HEIGHT-3, 0};
        round = 1;
        currentTurn = 1;
        gameOver = false;
        winner = "";
        log.clear();
        log.push_back("[GAME START] Reach exit!");
        
        // Simple maze pattern
        for (int y = 0; y < MAZE_HEIGHT; y++) {
            for (int x = 0; x < MAZE_WIDTH; x++) {
                maze[y][x] = ((x % 2 == 0) || (y % 3 == 0));
            }
        }
    }
    
    void ProcessInput(char key) {
        if (gameOver) return;
        
        Player& current = (currentTurn == 1) ? p1 : p2;
        Player& opponent = (currentTurn == 1) ? p2 : p1;
        string player = (currentTurn == 1) ? "P1" : "P2";
        
        if (key == 'w' && current.y > 1 && !maze[current.y-1][current.x]) {
            current.y--;
            AddLog("[" + player + "] UP");
        }
        else if (key == 's' && current.y < MAZE_HEIGHT-2 && !maze[current.y+1][current.x]) {
            current.y++;
            AddLog("[" + player + "] DOWN");
        }
        else if (key == 'a' && current.x > 1 && !maze[current.y][current.x-1]) {
            current.x--;
            AddLog("[" + player + "] LEFT");
        }
        else if (key == 'd' && current.x < MAZE_WIDTH-2 && !maze[current.y][current.x+1]) {
            current.x++;
            AddLog("[" + player + "] RIGHT");
        }
        
        // Check exit
        if ((current.x == MAZE_WIDTH-3 && current.y == 2) || 
            (current.x == 2 && current.y == MAZE_HEIGHT-3)) {
            gameOver = true;
            winner = player + " ESCAPED";
            current.score += 15;
        }
        
        currentTurn = (currentTurn == 1) ? 2 : 1;
    }
    
    void AddLog(string msg) {
        if (log.size() > 4) log.erase(log.begin());
        log.push_back(msg);
    }
    
    void Render(int startX, int startY) {
        // Draw border
        cout << "\033[" << startY << ";" << startX << "H";
        cout << "\033[34m╔"; // Blue
        for (int i = 0; i < MAZE_WIDTH - 2; i++) cout << "═";
        cout << "╗\033[0m";
        
        // Title
        string title = " [M] MAZE EXPLORER ";
        int padL = (MAZE_WIDTH - title.length()) / 2;
        cout << "\033[" << startY+1 << ";" << startX << "H";
        cout << "\033[34m║\033[33m" << string(padL, ' ') << title << string(MAZE_WIDTH - padL - title.length() - 2, ' ') << "\033[34m║\033[0m";
        
        // Content
        for (int y = 0; y < MAZE_HEIGHT; y++) {
            cout << "\033[" << (startY+2+y) << ";" << startX << "H";
            cout << "\033[34m║\033[0m";
            
            for (int x = 0; x < MAZE_WIDTH - 2; x++) {
                if (p1.x == x && p1.y == y) cout << "\033[32m1\033[0m";
                else if (p2.x == x && p2.y == y) cout << "\033[31m2\033[0m";
                else if (maze[y][x]) cout << "\033[37m#\033[0m";
                else if ((x == MAZE_WIDTH-3 && y == 2) || (x == 2 && y == MAZE_HEIGHT-3)) cout << "\033[33mE\033[0m";
                else cout << " ";
            }
            
            cout << "\033[34m║\033[0m";
        }
        
        // Bottom
        cout << "\033[" << (startY+MAZE_HEIGHT+2) << ";" << startX << "H";
        cout << "\033[34m╚"; 
        for (int i = 0; i < MAZE_WIDTH - 2; i++) cout << "═";
        cout << "╝\033[0m";
        
        // Stats
        cout << "\033[" << (startY+MAZE_HEIGHT+3) << ";" << startX << "H";
        cout << "\033[32mP1 Pos: (" << p1.x << "," << p1.y << ")\033[0m ";
        cout << "\033[31mP2 Pos: (" << p2.x << "," << p2.y << ")\033[0m";
        
        // Log
        int logY = startY+MAZE_HEIGHT+4;
        for (int i = 0; i < log.size() && i < 2; i++) {
            cout << "\033[" << (logY+i) << ";" << (startX+1) << "H";
            cout << "\033[37m" << log[i].substr(0, MAZE_WIDTH-3) << "\033[0m";
        }
    }
};

// ============ MAIN TOURNAMENT ============
int main() {
    srand(time(0));
    system("cls");
    
    TankGame tank;
    SnakeLadderGame snake;
    MazeGame maze;
    
    int turnCount = 0;
    
    while (true) {
        system("cls");
        
        // Draw title
        cout << "\033[1;1H";
        cout << "\033[1;33m╔════════════════════════════════════════════════════════════════════════════════════════════════════╗\033[0m\n";
        cout << "\033[1;33m║\033[1;36m              MULTIPLAYER GAME TOURNAMENT - TAP [Q] TO QUIT              \033[1;33m║\033[0m\n";
        cout << "\033[1;33m╚════════════════════════════════════════════════════════════════════════════════════════════════════╝\033[0m\n";
        
        // Render three games side-by-side
        int tankX = 2, tankY = 4;
        int snakeX = tankX + TANK_WIDTH + PANEL_GAP;
        int snakeY = 4;
        int mazeX = snakeX + SNAKE_WIDTH + PANEL_GAP;
        int mazeY = 4;
        
        tank.Render(tankX, tankY);
        snake.Render(snakeX, snakeY);
        maze.Render(mazeX, mazeY);
        
        // Draw status bar
        cout << "\033[" << (tankY + TANK_HEIGHT + 10) << ";" << 2 << "H";
        cout << "\033[1;37mTurn: " << (tank.currentTurn) << " | ";
        cout << "Status: " << (tank.gameOver ? "TANK OVER " : "TANK... ") << "| ";
        cout << "Controls: [WASD] Move  [E] Action  [H] Heal  [Q] Quit\033[0m\n";
        
        // Input handling
        if (_kbhit()) {
            char input = tolower(_getch());
            
            if (input == 'q') {
                system("cls");
                cout << "\033[1;32m╔════════════════════════════════════════╗\033[0m\n";
                cout << "\033[1;32m║\033[1;37m    TOURNAMENT ENDED - THANKS FOR PLAYING!    \033[1;32m║\033[0m\n";
                cout << "\033[1;32m║                                        \033[1;32m║\033[0m\n";
                cout << "\033[1;32m║  FINAL SCORES:                         \033[1;32m║\033[0m\n";
                cout << "\033[1;32m║\033[1;36m  Tank Battle  - P1: " << tank.p1.score << "  P2: " << tank.p2.score << "\033[1;32m║\033[0m\n";
                cout << "\033[1;32m║\033[1;35m  Snake/Ladder - P1: " << snake.p1.score << "  P2: " << snake.p2.score << "\033[1;32m║\033[0m\n";
                cout << "\033[1;32m║\033[1;34m  Maze Explorer - P1: " << maze.p1.score << "  P2: " << maze.p2.score << "\033[1;32m║\033[0m\n";
                cout << "\033[1;32m║                                        \033[1;32m║\033[0m\n";
                cout << "\033[1;32m╚════════════════════════════════════════╝\033[0m\n";
                break;
            }
            
            // Route input to active game
            if (input == 't' || !tank.gameOver) tank.ProcessInput(input);
            if (input == 's' || !snake.gameOver) snake.ProcessInput(input);
            if (input == 'm' || !maze.gameOver) maze.ProcessInput(input);
        }
        
        Sleep(100);
        turnCount++;
    }
    
    return 0;
}
