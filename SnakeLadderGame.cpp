#include <windows.h>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <conio.h>
using namespace std;

class SnakeLadderGame {
public:
    struct Player {
        int position;
        int score;
    };
    
    Player p1, p2;
    int round;
    bool gameOver;
    string winner;
    vector<string> gameLog;
    int lastDice;
    
    SnakeLadderGame() {
        Reset();
    }
    
    void Reset() {
        p1 = {0, 0};
        p2 = {0, 0};
        round = 1;
        gameOver = false;
        winner = "";
        lastDice = 0;
        gameLog.clear();
        gameLog.push_back("[GAME START] Race to 100!");
    }
    
    void ProcessInputP1(char key) {
        if (gameOver) return;
        
        if (key == ' ') {
            int roll = 1 + rand() % 6;
            lastDice = roll;
            p1.position += roll;
            
            AddLog("[P1] Rolled " + to_string(roll));
            
            // Snakes
            if (p1.position == 17) { p1.position = 4; AddLog("[SNAKE!] Down to 4"); }
            else if (p1.position == 54) { p1.position = 31; AddLog("[SNAKE!] Down to 31"); }
            else if (p1.position == 62) { p1.position = 19; AddLog("[SNAKE!] Down to 19"); }
            else if (p1.position == 87) { p1.position = 36; AddLog("[SNAKE!] Down to 36"); }
            else if (p1.position == 93) { p1.position = 73; AddLog("[SNAKE!] Down to 73"); }
            else if (p1.position == 99) { p1.position = 60; AddLog("[SNAKE!] Down to 60"); }
            // Ladders
            else if (p1.position == 2) { p1.position = 38; AddLog("[LADDER!] Up to 38"); }
            else if (p1.position == 7) { p1.position = 14; AddLog("[LADDER!] Up to 14"); }
            else if (p1.position == 21) { p1.position = 42; AddLog("[LADDER!] Up to 42"); }
            else if (p1.position == 28) { p1.position = 84; AddLog("[LADDER!] Up to 84"); }
            else if (p1.position == 51) { p1.position = 67; AddLog("[LADDER!] Up to 67"); }
            else if (p1.position == 72) { p1.position = 91; AddLog("[LADDER!] Up to 91"); }
            
            if (p1.position > 100) {
                p1.position = 100;
                gameOver = true;
                winner = "P1 WINS!";
                p1.score = 100;
            } else if (p1.position == 100) {
                gameOver = true;
                winner = "P1 WINS!";
                p1.score = 100;
            }
        }
    }
    
    void ProcessInputP2(char key) {
        if (gameOver) return;
        
        if (key == '\r' || key == 13) {  // Enter key
            int roll = 1 + rand() % 6;
            lastDice = roll;
            p2.position += roll;
            
            AddLog("[P2] Rolled " + to_string(roll));
            
            // Snakes
            if (p2.position == 17) { p2.position = 4; AddLog("[SNAKE!] Down to 4"); }
            else if (p2.position == 54) { p2.position = 31; AddLog("[SNAKE!] Down to 31"); }
            else if (p2.position == 62) { p2.position = 19; AddLog("[SNAKE!] Down to 19"); }
            else if (p2.position == 87) { p2.position = 36; AddLog("[SNAKE!] Down to 36"); }
            else if (p2.position == 93) { p2.position = 73; AddLog("[SNAKE!] Down to 73"); }
            else if (p2.position == 99) { p2.position = 60; AddLog("[SNAKE!] Down to 60"); }
            // Ladders
            else if (p2.position == 2) { p2.position = 38; AddLog("[LADDER!] Up to 38"); }
            else if (p2.position == 7) { p2.position = 14; AddLog("[LADDER!] Up to 14"); }
            else if (p2.position == 21) { p2.position = 42; AddLog("[LADDER!] Up to 42"); }
            else if (p2.position == 28) { p2.position = 84; AddLog("[LADDER!] Up to 84"); }
            else if (p2.position == 51) { p2.position = 67; AddLog("[LADDER!] Up to 67"); }
            else if (p2.position == 72) { p2.position = 91; AddLog("[LADDER!] Up to 91"); }
            
            if (p2.position > 100) {
                p2.position = 100;
                gameOver = true;
                winner = "P2 WINS!";
                p2.score = 100;
            } else if (p2.position == 100) {
                gameOver = true;
                winner = "P2 WINS!";
                p2.score = 100;
            }
        }
    }
    
    void AddLog(string msg) {
        if (gameLog.size() > 6) gameLog.erase(gameLog.begin());
        gameLog.push_back(msg);
    }
    
    void RenderBoard() {
        string output;
        output += "\033[2J\033[H";  // Fast ANSI screen clear
        output += "\033[1;35m╔"; 
        for (int i = 0; i < 60; i++) output += "═";
        output += "╗\033[0m\n";
        output += "\033[1;35m║ \033[1;33mSNAKE & LADDER - Round " + to_string(round) + " | 2-PLAYER MODE";
        output += string(30, ' ') + "\033[1;35m║\033[0m\n";
        output += "\033[1;35m╠"; 
        for (int i = 0; i < 60; i++) output += "═";
        output += "╣\033[0m\n";
        output += "\033[1;35m║\033[0m\n";
        
        // Board visualization - refactored to build string
        for (int row = 9; row >= 0; row--) {
            output += "\033[1;35m║\033[0m ";
            if (row % 2 == 0) {
                for (int col = 0; col < 10; col++) {
                    int cell = row * 10 + col + 1;
                    if (p1.position == cell && p2.position == cell) {
                        output += "\033[1;33m" + to_string(cell) + "\033[0m";
                    } else if (p1.position == cell) {
                        output += "\033[1;32m" + to_string(cell) + "\033[0m";
                    } else if (p2.position == cell) {
                        output += "\033[1;31m" + to_string(cell) + "\033[0m";
                    } else {
                        output += to_string(cell);
                    }
                    output += " ";
                }
            } else {
                for (int col = 9; col >= 0; col--) {
                    int cell = row * 10 + col + 1;
                    if (p1.position == cell && p2.position == cell) {
                        output += "\033[1;33m" + to_string(cell) + "\033[0m";
                    } else if (p1.position == cell) {
                        output += "\033[1;32m" + to_string(cell) + "\033[0m";
                    } else if (p2.position == cell) {
                        output += "\033[1;31m" + to_string(cell) + "\033[0m";
                    } else {
                        output += to_string(cell);
                    }
                    output += " ";
                }
            }
            output += " \033[1;35m║\033[0m\n";
        }
        
        output += "\033[1;35m║\033[0m\n";
        output += "\033[1;35m╠"; 
        for (int i = 0; i < 60; i++) output += "═";
        output += "╣\033[0m\n";
        output += "\033[1;35m║\033[0m \033[1;32mPlayer 1: " + to_string(p1.position) + "/100\033[0m";
        output += string(15, ' ');
        output += "\033[1;31mPlayer 2: " + to_string(p2.position) + "/100\033[0m";
        output += string(20, ' ') + "\033[1;35m║\033[0m\n";
        output += "\033[1;35m║\033[0m \033[1;37mLast Actions:\033[0m\n";
        
        for (int i = max(0, (int)gameLog.size() - 3); i < gameLog.size(); i++) {
            output += "\033[1;35m║\033[0m  " + gameLog[i];
            int padding = max(0, 55 - (int)gameLog[i].length());
            output += string(padding, ' ') + "\033[1;35m║\033[0m\n";
        }
        
        output += "\033[1;35m╠"; 
        for (int i = 0; i < 60; i++) output += "═";
        output += "╣\033[0m\n";
        output += "\033[1;35m║\033[0m \033[1;37m[SPACE] P1 Dice  [ENTER] P2 Dice  [Q] Quit";
        output += string(12, ' ') + "\033[1;35m║\033[0m\n";
        
        if (gameOver) {
            output += "\033[1;35m║\033[0m\n";
            output += "\033[1;35m║\033[1;32m  " + winner;
            output += string(53 - winner.length(), ' ') + "\033[1;35m║\033[0m\n";
            output += "\033[1;35m║\033[1;32m  Game Over! Press Q to return to menu...      \033[1;35m║\033[0m\n";
            output += "\033[1;35m║\033[0m\n";
        }
        
        output += "\033[1;35m╚"; 
        for (int i = 0; i < 60; i++) output += "═";
        output += "╝\033[0m";
        
        cout << output;
        cout.flush();
    }
    
    void PrintCell(int pos) {
        if (p1.position == pos && p2.position == pos) {
            cout << "\033[1;33m" << pos << "\033[0m";
        } else if (p1.position == pos) {
            cout << "\033[1;32m" << pos << "\033[0m";
        } else if (p2.position == pos) {
            cout << "\033[1;31m" << pos << "\033[0m";
        } else {
            cout << pos;
        }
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
    SnakeLadderGame game;
    
    WaitForGameStart();
    
    bool running = true;
    int maxRounds = 500;  // Safety limit
    
    while (running && game.round < maxRounds) {
        game.RenderBoard();
        
        // Non-blocking input - simultaneous 2-player
        if (_kbhit()) {
            char input = _getch();  // Don't use tolower for special keys
            
            if (tolower(input) == 'q') {
                cout << "\033[2J\033[H";
                cout << "\033[1;35m╔════════════════════════════════════╗\033[0m\n";
                cout << "\033[1;35m║ Snake & Ladder Ended - Returning..║\033[0m\n";
                cout << "\033[1;35m╚════════════════════════════════════╝\033[0m\n";
                cout.flush();
                Sleep(500);
                running = false;
                break;
            }
            else if (input == ' ') {
                if (!game.gameOver) {
                    game.ProcessInputP1(input);
                    game.round++;
                }
            }
            else if (input == '\r' || input == 13) {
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
                game.RenderBoard();  // Keep rendering the buffered output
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
        
        Sleep(100);
    }
    
    return 0;
}
