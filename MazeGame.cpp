#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
using namespace std;

const int MAZE_W = 45;
const int MAZE_H = 20;

class MazeGame {
public:
    struct Player {
        int x, y;
        int score;
    };
    
    Player p1, p2;
    bool maze[MAZE_H][MAZE_W];
    int round;
    bool gameOver;
    string winner;
    vector<string> gameLog;
    
    MazeGame() {
        Reset();
    }
    
    void Reset() {
        p1 = {2, 2, 0};
        p2 = {MAZE_W-3, MAZE_H-3, 0};
        round = 1;
        gameOver = false;
        winner = "";
        gameLog.clear();
        gameLog.push_back("[START] Reach the opposite corner!");
        
        GenerateMaze();
    }
    
    void GenerateMaze() {
        for (int y = 0; y < MAZE_H; y++) {
            for (int x = 0; x < MAZE_W; x++) {
                maze[y][x] = ((x % 3 == 0) || (y % 4 == 0));
            }
        }
        // Clear some paths
        for (int i = 0; i < MAZE_H * MAZE_W / 8; i++) {
            int x = 2 + rand() % (MAZE_W - 4);
            int y = 2 + rand() % (MAZE_H - 4);
            maze[y][x] = false;
        }
    }
    
    void ProcessInputP1(char key) {
        if (gameOver) return;
        
        int newX = p1.x;
        int newY = p1.y;
        string dir = "";
        
        if (key == 'w' && p1.y > 1) {
            newY = p1.y - 1;
            dir = "UP";
        }
        else if (key == 's' && p1.y < MAZE_H - 2) {
            newY = p1.y + 1;
            dir = "DOWN";
        }
        else if (key == 'a' && p1.x > 1) {
            newX = p1.x - 1;
            dir = "LEFT";
        }
        else if (key == 'd' && p1.x < MAZE_W - 2) {
            newX = p1.x + 1;
            dir = "RIGHT";
        }
        
        if (dir != "" && !maze[newY][newX]) {
            p1.x = newX;
            p1.y = newY;
            p1.score++;
            AddLog("[P1] Moved " + dir);
            
            if ((p1.x >= MAZE_W - 3 && p1.y >= MAZE_H - 3)) {
                gameOver = true;
                winner = "P1 ESCAPED!";
                p1.score += 100;
            }
        } else if (dir != "") {
            AddLog("[P1] Hit wall!");
        }
    }
    
    void ProcessInputP2(char key) {
        if (gameOver) return;
        
        int newX = p2.x;
        int newY = p2.y;
        string dir = "";
        
        if (key == 'i' && p2.y > 1) {
            newY = p2.y - 1;
            dir = "UP";
        }
        else if (key == 'k' && p2.y < MAZE_H - 2) {
            newY = p2.y + 1;
            dir = "DOWN";
        }
        else if (key == 'j' && p2.x > 1) {
            newX = p2.x - 1;
            dir = "LEFT";
        }
        else if (key == 'l' && p2.x < MAZE_W - 2) {
            newX = p2.x + 1;
            dir = "RIGHT";
        }
        
        if (dir != "" && !maze[newY][newX]) {
            p2.x = newX;
            p2.y = newY;
            p2.score++;
            AddLog("[P2] Moved " + dir);
            
            if ((p2.x <= 2 && p2.y <= 2)) {
                gameOver = true;
                winner = "P2 ESCAPED!";
                p2.score += 100;
            }
        } else if (dir != "") {
            AddLog("[P2] Hit wall!");
        }
    }
    
    void AddLog(string msg) {
        if (gameLog.size() > 5) gameLog.erase(gameLog.begin());
        gameLog.push_back(msg);
    }
    
    void Render() {
        string output;
        output += "\033[2J\033[H";  // Clear screen with ANSI, faster than system("cls")
        output += "\033[1;34m╔"; 
        for (int i = 0; i < MAZE_W + 2; i++) output += "═";
        output += "╗\033[0m\n";
        output += "\033[1;34m║\033[0m \033[1;33mMAZE EXPLORER - Round " + to_string(round) + " | 2-PLAYER MODE";
        output += string(MAZE_W - 40, ' ') + "\033[1;34m║\033[0m\n";
        output += "\033[1;34m╠"; 
        for (int i = 0; i < MAZE_W + 2; i++) output += "═";
        output += "╣\033[0m\n";
        
        // Maze
        for (int y = 0; y < MAZE_H; y++) {
            output += "\033[1;34m║\033[0m";
            for (int x = 0; x < MAZE_W; x++) {
                if (p1.x == x && p1.y == y) output += "\033[1;32mP\033[0m";
                else if (p2.x == x && p2.y == y) output += "\033[1;31mP\033[0m";
                else if (maze[y][x]) output += "\033[1;37m#\033[0m";
                else if ((x == MAZE_W - 3 && y == MAZE_H - 3) || 
                         (x == 2 && y == 2 && !(p1.x == 2 && p1.y == 2) && !(p2.x == 2 && p2.y == 2))) 
                    output += "\033[1;33mE\033[0m";
                else output += " ";
            }
            output += "  \033[1;34m║\033[0m\n";
        }
        
        output += "\033[1;34m╠"; 
        for (int i = 0; i < MAZE_W + 2; i++) output += "═";
        output += "╣\033[0m\n";
        output += "\033[1;34m║\033[0m \033[1;32mP1 Pos: (" + to_string(p1.x) + "," + to_string(p1.y) + ") Score: " + to_string(p1.score);
        output += string(12, ' ');
        output += "\033[1;31mP2 Pos: (" + to_string(p2.x) + "," + to_string(p2.y) + ") Score: " + to_string(p2.score);
        output += string(10, ' ') + "\033[1;34m║\033[0m\n";
        output += "\033[1;34m║\033[0m \033[1;37mActions:\033[0m\n";
        
        for (int i = max(0, (int)gameLog.size() - 3); i < gameLog.size(); i++) {
            output += "\033[1;34m║\033[0m  " + gameLog[i];
            int padding = max(0, MAZE_W - (int)gameLog[i].length());
            output += string(padding, ' ') + "\033[1;34m║\033[0m\n";
        }
        
        output += "\033[1;34m╠"; 
        for (int i = 0; i < MAZE_W + 2; i++) output += "═";
        output += "╣\033[0m\n";
        output += "\033[1;34m║\033[0m \033[1;32mP1:[WASD]  \033[1;31mP2:[IJKL]  \033[1;37m[Q] Quit";
        output += string(max(0, MAZE_W - 32), ' ') + "\033[1;34m║\033[0m\n";
        
        if (gameOver) {
            output += "\033[1;34m║\033[0m\n";
            output += "\033[1;34m║\033[1;32m  " + winner;
            output += string(MAZE_W - winner.length(), ' ') + "\033[1;34m║\033[0m\n";
            output += "\033[1;34m║\033[0m\n";
            output += "\033[1;34m║\033[1;32m  Game Over! Press Q to return to menu...";
            output += string(MAZE_W - 40, ' ') + "\033[1;34m║\033[0m\n";
            output += "\033[1;34m║\033[0m\n";
        }
        
        output += "\033[1;34m╚"; 
        for (int i = 0; i < MAZE_W + 2; i++) output += "═";
        output += "╝\033[0m";
        
        cout << output;
        cout.flush();
    }
};

void WaitForGameStart() {
    cout << "\033[2J\033[H";
    cout << "\033[1;32m╔════════════════════════════════════╗\033[0m\n";
    cout << "\033[1;32m║     Press SPACE to start game      ║\033[0m\n";
    cout << "\033[1;32m╚════════════════════════════════════╝\033[0m\n";
    
    Sleep(500);
    while (_kbhit()) _getch();
    
    while (true) {
        if (_kbhit()) {
            char c = _getch();
            if (c == ' ') break;
        }
        Sleep(50);
    }
    
    Sleep(200);
    while (_kbhit()) _getch();
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    
    srand(time(0));
    MazeGame game;
    
    WaitForGameStart();
    
    bool running = true;
    int maxRounds = 500;  // Safety limit
    
    while (running && game.round < maxRounds) {
        game.Render();
        
        // Non-blocking input - simultaneous 2-player
        if (_kbhit()) {
            char input = tolower(_getch());
            
            if (input == 'q') {
                cout << "\033[2J\033[H";
                cout << "\033[1;34m╔════════════════════════════════════╗\033[0m\n";
                cout << "\033[1;34m║  Maze Explorer Ended - Returning.. ║\033[0m\n";
                cout << "\033[1;34m╚════════════════════════════════════╝\033[0m\n";
                cout.flush();
                Sleep(500);
                running = false;
                break;
            }
            else if (input == 'w' || input == 'a' || input == 's' || input == 'd') {
                if (!game.gameOver) {
                    game.ProcessInputP1(input);
                    game.round++;
                }
            }
            else if (input == 'i' || input == 'j' || input == 'k' || input == 'l') {
                if (!game.gameOver) {
                    game.ProcessInputP2(input);
                }
            }
        }
        
        // Check if game is over
        if (game.gameOver) {
            Sleep(2000);  // Show message for 2 seconds
            
            // Wait for Q key specifically
            bool waitingForQ = true;
            while (waitingForQ && running) {
                game.Render();  // Keep rendering the buffered output
                if (_kbhit()) {
                    char c = tolower(_getch());
                    if (c == 'q') {
                        running = false;
                        waitingForQ = false;
                    }
                }
                Sleep(50);
            }
            break;
        }
        
        Sleep(50);
    }
    
    return 0;
}
