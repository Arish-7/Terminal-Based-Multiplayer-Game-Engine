#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <conio.h>
using namespace std;

const int ARENA_WIDTH = 60;
const int ARENA_HEIGHT = 20;

class TankGame {
public:
    struct Tank {
        int x, y;
        int hp, maxHp;
        int score;
        char direction;
    };
    
    struct Bullet {
        int x, y;
        char direction;
        int playerId;  // 1 for P1, 2 for P2
    };
    
    Tank p1, p2;
    vector<Bullet> bullets;
    vector<string> gameLog;
    int round;
    bool gameOver;
    string winner;
    
    TankGame() {
        Reset();
    }
    
    void Reset() {
        p1 = {5, 5, 100, 100, 0, 'R'};
        p2 = {ARENA_WIDTH-6, ARENA_HEIGHT-6, 100, 100, 0, 'L'};
        round = 1;
        gameOver = false;
        winner = "";
        bullets.clear();
        gameLog.clear();
        gameLog.push_back("[GAME START] Tank 1 (Green) vs Tank 2 (Red)");
    }
    
    void ProcessInputP1(char key) {
        if (gameOver) return;
        
        if (key == 'w' && p1.y > 1) {
            p1.y--;
            p1.direction = 'U';
            AddLog("[P1] Moved UP");
        }
        else if (key == 's' && p1.y < ARENA_HEIGHT-2) {
            p1.y++;
            p1.direction = 'D';
            AddLog("[P1] Moved DOWN");
        }
        else if (key == 'a' && p1.x > 1) {
            p1.x--;
            p1.direction = 'L';
            AddLog("[P1] Moved LEFT");
        }
        else if (key == 'd' && p1.x < ARENA_WIDTH-2) {
            p1.x++;
            p1.direction = 'R';
            AddLog("[P1] Moved RIGHT");
        }
        else if (key == 'e') {
            // Create bullet from P1 tank
            Bullet b = {p1.x, p1.y, p1.direction, 1};
            bullets.push_back(b);
            AddLog("[P1] FIRED!");
        }
        else if (key == 'h') {
            p1.hp = min(p1.hp + 15, p1.maxHp);
            AddLog("[P1] Healed +15 HP");
        }
    }
    
    void ProcessInputP2(char key) {
        if (gameOver) return;
        
        if (key == 'i' && p2.y > 1) {
            p2.y--;
            p2.direction = 'U';
            AddLog("[P2] Moved UP");
        }
        else if (key == 'k' && p2.y < ARENA_HEIGHT-2) {
            p2.y++;
            p2.direction = 'D';
            AddLog("[P2] Moved DOWN");
        }
        else if (key == 'j' && p2.x > 1) {
            p2.x--;
            p2.direction = 'L';
            AddLog("[P2] Moved LEFT");
        }
        else if (key == 'l' && p2.x < ARENA_WIDTH-2) {
            p2.x++;
            p2.direction = 'R';
            AddLog("[P2] Moved RIGHT");
        }
        else if (key == 'u') {
            // Create bullet from P2 tank
            Bullet b = {p2.x, p2.y, p2.direction, 2};
            bullets.push_back(b);
            AddLog("[P2] FIRED!");
        }
        else if (key == 'o') {
            p2.hp = min(p2.hp + 15, p2.maxHp);
            AddLog("[P2] Healed +15 HP");
        }
    }
    
    void AddLog(string msg) {
        if (gameLog.size() > 5) gameLog.erase(gameLog.begin());
        gameLog.push_back(msg);
    }
    
    void UpdateBullets() {
        vector<Bullet> activeBullets;
        
        for (auto& bullet : bullets) {
            // Move bullet in its direction
            if (bullet.direction == 'U') bullet.y--;
            else if (bullet.direction == 'D') bullet.y++;
            else if (bullet.direction == 'L') bullet.x--;
            else if (bullet.direction == 'R') bullet.x++;
            
            // Check if bullet is out of bounds
            if (bullet.x < 0 || bullet.x >= ARENA_WIDTH || 
                bullet.y < 0 || bullet.y >= ARENA_HEIGHT) {
                continue;  // Remove from active bullets
            }
            
            // Check collision with tanks
            bool hitTarget = false;
            if (bullet.playerId == 1 && bullet.x == p2.x && bullet.y == p2.y) {
                // P1's bullet hit P2
                int damage = 5 + rand() % 10;
                p2.hp -= damage;
                AddLog("[HIT!] P1 damaged P2 by " + to_string(damage));
                if (p2.hp <= 0) {
                    p2.hp = 0;
                    gameOver = true;
                    winner = "P1 WINS!";
                    p1.score += 50;
                }
                hitTarget = true;
            }
            else if (bullet.playerId == 2 && bullet.x == p1.x && bullet.y == p1.y) {
                // P2's bullet hit P1
                int damage = 5 + rand() % 10;
                p1.hp -= damage;
                AddLog("[HIT!] P2 damaged P1 by " + to_string(damage));
                if (p1.hp <= 0) {
                    p1.hp = 0;
                    gameOver = true;
                    winner = "P2 WINS!";
                    p2.score += 50;
                }
                hitTarget = true;
            }
            
            if (!hitTarget) {
                activeBullets.push_back(bullet);
            }
        }
        
        bullets = activeBullets;
    }
    
    void Render() {
        string output;
        output += "\033[2J\033[H";  // Clear screen and move cursor home
        output += "\033[1;36m╔";
        for (int i = 0; i < ARENA_WIDTH; i++) output += "═";
        output += "╗\033[0m\n";
        output += "\033[1;36m║\033[1;33m TANK BATTLE ARENA - Round " + to_string(round) + " | 2-PLAYER MODE" + string(ARENA_WIDTH - 37, ' ') + "\033[1;36m║\033[0m\n";
        
        output += "\033[1;36m╠";
        for (int i = 0; i < ARENA_WIDTH; i++) output += "═";
        output += "╣\033[0m\n";
        
        // Arena
        for (int y = 0; y < ARENA_HEIGHT; y++) {
            output += "\033[1;36m║\033[0m";
            for (int x = 0; x < ARENA_WIDTH; x++) {
                if (p1.x == x && p1.y == y) output += "\033[1;32mT\033[0m";
                else if (p2.x == x && p2.y == y) output += "\033[1;31mT\033[0m";
                else {
                    // Check for bullets
                    bool bulletFound = false;
                    for (auto& bullet : bullets) {
                        if (bullet.x == x && bullet.y == y) {
                            if (bullet.playerId == 1) {
                                output += "\033[1;32m*\033[0m";  // Green bullet for P1
                            } else {
                                output += "\033[1;31m*\033[0m";  // Red bullet for P2
                            }
                            bulletFound = true;
                            break;
                        }
                    }
                    if (!bulletFound) output += ".";
                }
            }
            output += "\033[1;36m║\033[0m\n";
        }
        
        output += "\033[1;36m╠";
        for (int i = 0; i < ARENA_WIDTH; i++) output += "═";
        output += "╣\033[0m\n";
        
        // Stats
        output += "\033[1;36m║\033[0m \033[1;32mP1 HP: ";
        output += to_string(p1.hp) + "/" + to_string(p1.maxHp) + " ";
        int bar = (p1.hp * 15) / p1.maxHp;
        output += "[";
        for (int i = 0; i < 15; i++) output += (i < bar ? "█" : "░");
        output += "]";
        output += "  \033[1;31mP2 HP: " + to_string(p2.hp) + "/" + to_string(p2.maxHp) + " ";
        bar = (p2.hp * 15) / p2.maxHp;
        output += "[";
        for (int i = 0; i < 15; i++) output += (i < bar ? "█" : "░");
        output += "]" + string(max(0, ARENA_WIDTH - 70), ' ') + "\033[1;36m║\033[0m\n";
        output += "\033[1;36m║\033[0m Score: P1=" + to_string(p1.score) + " | P2=" + to_string(p2.score) + string(max(0, ARENA_WIDTH - 25), ' ') + "\033[1;36m║\033[0m\n";
        
        // Game Log
        output += "\033[1;36m║\033[0m \033[1;37mLast Actions:\033[0m\n";
        for (int i = max(0, (int)gameLog.size() - 4); i < gameLog.size(); i++) {
            int padding = max(0, ARENA_WIDTH - (int)gameLog[i].length() - 5);
            output += "\033[1;36m║\033[0m  " + gameLog[i] + string(padding, ' ') + "\033[1;36m║\033[0m\n";
        }
        output += "\033[1;36m╠";
        for (int i = 0; i < ARENA_WIDTH; i++) output += "═";
        output += "╣\033[0m\n";
        output += "\033[1;36m║\033[0m \033[1;32mP1:[WASD] Move [E] Shoot [H] Heal  \033[1;31mP2:[IJKL] Move [U] Shoot [O] Heal\033[0m\n";
        output += "\033[1;36m║\033[0m \033[1;37m[Q] Quit\033[0m" + string(max(0, ARENA_WIDTH - 8), ' ') + "\033[1;36m║\033[0m\n";
        
        // Game Over
        if (gameOver) {
            output += "\033[1;36m║\033[0m\n";
            output += "\033[1;36m║\033[1;32m  " + winner + string(ARENA_WIDTH - winner.length() - 2, ' ') + "\033[1;36m║\033[0m\n";
            output += "\033[1;36m║\033[1;32m  Game Over! Press Q to return to menu..." + string(ARENA_WIDTH - 44, ' ') + "\033[1;36m║\033[0m\n";
            output += "\033[1;36m║\033[0m\n";
        }
        output += "\033[1;36m╚";
        for (int i = 0; i < ARENA_WIDTH; i++) output += "═";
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
    TankGame game;
    
    WaitForGameStart();
    
    bool gameRunning = true;
    int maxRounds = 500;  // Safety limit
    
    while (gameRunning && game.round < maxRounds) {
        game.Render();
        
        // Update bullets first
        game.UpdateBullets();
        
        // Non-blocking input - simultaneous 2-player
        if (_kbhit()) {
            char input = tolower(_getch());
            
            if (input == 'q') {
                cout << "\033[2J\033[H";
                cout << "\033[1;31m╔════════════════════════════════════╗\033[0m\n";
                cout << "\033[1;31m║  Tank Battle Ended - Returning...  ║\033[0m\n";
                cout << "\033[1;31m╚════════════════════════════════════╝\033[0m\n";
                cout.flush();
                Sleep(500);
                gameRunning = false;
                break;
            }
            else if (input == 'w' || input == 'a' || input == 's' || input == 'd' || 
                     input == 'e' || input == 'h') {
                if (!game.gameOver) {
                    game.ProcessInputP1(input);
                    game.round++;
                }
            }
            else if (input == 'i' || input == 'j' || input == 'k' || input == 'l' || 
                     input == 'u' || input == 'o') {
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
            while (waitingForQ && gameRunning) {
                game.Render();  // Keep rendering the buffered output
                if (_kbhit()) {
                    char c = tolower(_getch());
                    if (c == 'q') {
                        gameRunning = false;
                        waitingForQ = false;
                    }
                }
                Sleep(50);
            }
            break;
        }
        
        Sleep(100);
    }
    
    return 0;
}
