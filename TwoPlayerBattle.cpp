#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <conio.h>
#include <algorithm>
#include <iomanip>

using namespace std;

// ============================================================================
// ANSI COLOR CODES
// ============================================================================

class Color {
public:
    static const string BLACK, RED, GREEN, YELLOW, BLUE, MAGENTA, CYAN, WHITE;
    static const string GRAY, LIGHT_RED, LIGHT_GREEN, LIGHT_YELLOW;
    static const string LIGHT_BLUE, LIGHT_MAGENTA, LIGHT_CYAN, LIGHT_WHITE;
    static const string RESET, BOLD, DIM;
    
    static string MoveCursor(int row, int col) {
        return "\033[" + to_string(row) + ";" + to_string(col) + "H";
    }
    
    static string HideCursor() { return "\033[?25l"; }
    static string ShowCursor() { return "\033[?25h"; }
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

// ============================================================================
// GAME STATE & LOGIC
// ============================================================================

struct Player {
    string name;
    int x, y;
    int hp, maxHp;
    int score;
    int movesMade;
    bool isAlive;
    int attacksPower;
    int defensePower;
};

class Game {
private:
    Player p1, p2;
    int currentPlayerTurn;
    int roundNumber;
    int gameFrames;
    string lastLog;
    vector<string> gameLog;
    bool gameOver;
    string winner;
    
public:
    Game() : currentPlayerTurn(1), roundNumber(0), gameFrames(0), gameOver(false) {
        InitializePlayers();
    }
    
    void InitializePlayers() {
        // Player 1
        p1.name = "Player 1";
        p1.x = 5;
        p1.y = 5;
        p1.hp = 100;
        p1.maxHp = 100;
        p1.score = 0;
        p1.movesMade = 0;
        p1.isAlive = true;
        p1.attacksPower = 15;
        p1.defensePower = 10;
        
        // Player 2
        p2.name = "Player 2";
        p2.x = 35;
        p2.y = 15;
        p2.hp = 100;
        p2.maxHp = 100;
        p2.score = 0;
        p2.movesMade = 0;
        p2.isAlive = true;
        p2.attacksPower = 15;
        p2.defensePower = 10;
        
        gameLog.push_back("[GAME START] Both players ready for battle!");
        gameLog.push_back("[ROUND 1] Player 1 starts first. Use WASD to move.");
    }
    
    void ProcessPlayerAction(char input) {
        input = tolower(input);
        Player& currentPlayer = (currentPlayerTurn == 1) ? p1 : p2;
        Player& opponent = (currentPlayerTurn == 1) ? p2 : p1;
        
        bool actionTaken = false;
        
        switch (input) {
            case 'w':
                if (currentPlayer.y > 1) {
                    currentPlayer.y--;
                    gameLog.push_back("[" + currentPlayer.name + "] Moved UP to (" + 
                                     to_string(currentPlayer.x) + "," + to_string(currentPlayer.y) + ")");
                    actionTaken = true;
                }
                break;
                
            case 's':
                if (currentPlayer.y < 20) {
                    currentPlayer.y++;
                    gameLog.push_back("[" + currentPlayer.name + "] Moved DOWN");
                    actionTaken = true;
                }
                break;
                
            case 'a':
                if (currentPlayer.x > 1) {
                    currentPlayer.x--;
                    gameLog.push_back("[" + currentPlayer.name + "] Moved LEFT");
                    actionTaken = true;
                }
                break;
                
            case 'd':
                if (currentPlayer.x < 40) {
                    currentPlayer.x++;
                    gameLog.push_back("[" + currentPlayer.name + "] Moved RIGHT");
                    actionTaken = true;
                }
                break;
                
            case 'e':  // Attack
            {
                int distance = abs(currentPlayer.x - opponent.x) + abs(currentPlayer.y - opponent.y);
                if (distance <= 5) {
                    int damage = currentPlayer.attacksPower + (rand() % 10) - opponent.defensePower / 2;
                    damage = max(1, damage);
                    opponent.hp -= damage;
                    currentPlayer.score += damage;
                    gameLog.push_back("[ATTACK] " + currentPlayer.name + " attacks " + opponent.name + 
                                     " for " + to_string(damage) + " damage!");
                    
                    if (opponent.hp <= 0) {
                        opponent.isAlive = false;
                        gameOver = true;
                        winner = currentPlayer.name;
                        gameLog.push_back("[GAME OVER] " + winner + " WINS! Final Score: " + 
                                         to_string(currentPlayer.score));
                    }
                    actionTaken = true;
                } else {
                    gameLog.push_back("[ERROR] " + currentPlayer.name + " is too far to attack!");
                }
                break;
            }
            
            case 'h':  // Heal
                if (currentPlayer.hp < currentPlayer.maxHp) {
                    int heal = 20;
                    currentPlayer.hp = min(currentPlayer.maxHp, currentPlayer.hp + heal);
                    gameLog.push_back("[HEAL] " + currentPlayer.name + " healed for " + to_string(heal) + " HP");
                    actionTaken = true;
                }
                break;
                
            case 'q':
                gameOver = true;
                gameLog.push_back("[QUIT] Game ended by player");
                break;
        }
        
        if (actionTaken) {
            currentPlayer.movesMade++;
            SwitchTurn();
        }
    }
    
    void SwitchTurn() {
        currentPlayerTurn = (currentPlayerTurn == 1) ? 2 : 1;
        if (currentPlayerTurn == 1) {
            roundNumber++;
        }
    }
    
    void RenderGame() {
        system("cls");
        
        // Header
        cout << Color::BOLD + Color::LIGHT_MAGENTA
             << "╔════════════════════════════════════════════════════════════════════════════════════════════════════╗\n"
             << "║                         🎮 TWO PLAYER BATTLE ARENA - SINGLE TERMINAL 🎮                          ║\n"
             << "║                                                                                                    ║\n"
             << "║                              Round " << setw(3) << roundNumber 
             << "  |  Turn: " << (currentPlayerTurn == 1 ? "PLAYER 1" : "PLAYER 2") << "                           "
             << "║\n"
             << "╚════════════════════════════════════════════════════════════════════════════════════════════════════╝\n"
             << Color::RESET << "\n";
        
        // Battle Arena
        cout << Color::BOLD + Color::LIGHT_CYAN
             << "┌────────────────────────────────────────────────────────────────────────────────────────────────────┐\n"
             << Color::RESET;
        
        // Game field
        for (int y = 1; y <= 20; y++) {
            cout << Color::LIGHT_CYAN << "│" << Color::RESET;
            
            for (int x = 1; x <= 100; x++) {
                if (p1.x == x && p1.y == y) {
                    cout << Color::LIGHT_CYAN + Color::BOLD << "P1" << Color::RESET;
                } else if (p2.x == x && p2.y == y) {
                    cout << Color::LIGHT_RED + Color::BOLD << "P2" << Color::RESET;
                } else {
                    cout << ".";
                }
            }
            
            cout << Color::LIGHT_CYAN << "│" << Color::RESET << "\n";
        }
        
        cout << Color::BOLD + Color::LIGHT_CYAN
             << "└────────────────────────────────────────────────────────────────────────────────────────────────────┘\n"
             << Color::RESET << "\n";
        
        // Player Stats Side by Side
        cout << Color::BOLD + Color::LIGHT_CYAN << "PLAYER STATISTICS:\n" << Color::RESET;
        
        // Player 1 Stats
        cout << Color::LIGHT_CYAN << "┌─────────────────────────────┐  ";
        // Player 2 Stats
        cout << Color::LIGHT_RED << "┌─────────────────────────────┐\n";
        
        cout << Color::LIGHT_CYAN << "│ " + Color::BOLD + p1.name + Color::RESET + string(15 - p1.name.length(), ' ') + "  │  "
             << Color::LIGHT_RED << "│ " + Color::BOLD + p2.name + Color::RESET + string(15 - p2.name.length(), ' ') + "  │\n";
        
        cout << Color::LIGHT_CYAN << "├─────────────────────────────┤  " << Color::LIGHT_RED << "├─────────────────────────────┤\n";
        
        // HP bars
        cout << Color::LIGHT_CYAN << "│ HP: " << setw(3) << p1.hp << "/" << setw(3) << p1.maxHp;
        int hpBar1 = (p1.hp * 16) / p1.maxHp;
        cout << " [" << string(hpBar1, '#') << string(16 - hpBar1, ' ') << "] " << "│  "
             << Color::LIGHT_RED << "│ HP: " << setw(3) << p2.hp << "/" << setw(3) << p2.maxHp;
        int hpBar2 = (p2.hp * 16) / p2.maxHp;
        cout << " [" << string(hpBar2, '#') << string(16 - hpBar2, ' ') << "] " << "│\n";
        
        cout << Color::LIGHT_CYAN << "│ Score: " << setw(4) << p1.score << " pts"
             << string(12, ' ') << "│  " << Color::LIGHT_RED << "│ Score: " << setw(4) << p2.score << " pts"
             << string(12, ' ') << "│\n";
        
        cout << Color::LIGHT_CYAN << "│ Moves: " << setw(2) << p1.movesMade 
             << string(16, ' ') << "│  " << Color::LIGHT_RED << "│ Moves: " << setw(2) << p2.movesMade 
             << string(16, ' ') << "│\n";
        
        cout << Color::LIGHT_CYAN << "│ ATK: " << setw(2) << p1.attacksPower 
             << "  DEF: " << setw(2) << p1.defensePower << string(11, ' ') << "│  " 
             << Color::LIGHT_RED << "│ ATK: " << setw(2) << p2.attacksPower 
             << "  DEF: " << setw(2) << p2.defensePower << string(11, ' ') << "│\n";
        
        cout << Color::LIGHT_CYAN << "│ Status: " << (p1.isAlive ? "ALIVE" : "DEAD") 
             << string(15, ' ') << "│  " << Color::LIGHT_RED << "│ Status: " << (p2.isAlive ? "ALIVE" : "DEAD") 
             << string(15, ' ') << "│\n";
        
        cout << Color::LIGHT_CYAN << "└─────────────────────────────┘  " << Color::LIGHT_RED << "└─────────────────────────────┘\n" << Color::RESET << "\n";
        
        // Game Log (last 6 entries)
        cout << Color::BOLD + Color::YELLOW << "GAME LOG:\n" << Color::RESET;
        cout << Color::YELLOW << "┌────────────────────────────────────────────────────────────────────────────────────────────────────┐\n";
        
        int logStart = max(0, (int)gameLog.size() - 6);
        for (int i = logStart; i < gameLog.size(); i++) {
            cout << Color::YELLOW << "│ " << setw(98) << left << gameLog[i].substr(0, 98) << "│\n";
        }
        
        for (int i = gameLog.size() - logStart; i < 6; i++) {
            cout << Color::YELLOW << "│" << string(100, ' ') << "│\n";
        }
        
        cout << Color::YELLOW << "└────────────────────────────────────────────────────────────────────────────────────────────────────┘\n" << Color::RESET << "\n";
        
        // Instructions
        cout << Color::BOLD + Color::LIGHT_GREEN << "CURRENT TURN: " 
             << (currentPlayerTurn == 1 ? Color::LIGHT_CYAN + "PLAYER 1" : Color::LIGHT_RED + "PLAYER 2")
             << Color::RESET << "\n\n";
        
        cout << Color::GREEN 
             << "CONTROLS: [W] Up  [S] Down  [A] Left  [D] Right  [E] Attack  [H] Heal  [Q] Quit\n"
             << Color::RESET;
        
        // End game message
        if (gameOver) {
            cout << "\n" << Color::BOLD + Color::LIGHT_YELLOW 
                 << "╔════════════════════════════════════════════════════════════════════════════════════════════════════╗\n"
                 << "║                                     🏆 GAME OVER 🏆                                              ║\n"
                 << "║                              WINNER: " << setw(50) << left << winner << "║\n"
                 << "║                         Press any key to exit...                                                 ║\n"
                 << "╚════════════════════════════════════════════════════════════════════════════════════════════════════╝\n"
                 << Color::RESET;
        }
    }
    
    bool IsGameOver() { return gameOver; }
    
    void ProcessInput(char input) {
        ProcessPlayerAction(input);
    }
};

// ============================================================================
// MAIN GAME LOOP
// ============================================================================

int main() {
    system("mode con: cols=130 lines=60");
    system("title Two Player Battle Arena");
    
    cout << Color::HideCursor();
    
    Game game;
    
    cout << Color::BOLD + Color::LIGHT_GREEN
         << "\n╔════════════════════════════════════════════════════════════╗\n"
         << "║        Welcome to TWO PLAYER BATTLE ARENA                ║\n"
         << "║                                                            ║\n"
         << "║   Command your character to victory!                     ║\n"
         << "║   Move, Attack, and Defend your way to championship.     ║\n"
         << "║                                                            ║\n"
         << "║   Press any key to start the game...                     ║\n"
         << "╚════════════════════════════════════════════════════════════╝\n"
         << Color::RESET;
    
    _getch();
    
    while (!game.IsGameOver()) {
        game.RenderGame();
        
        if (!game.IsGameOver()) {
            char input = _getch();
            if (input == 'q' || input == 'Q') {
                break;
            }
            game.ProcessInput(input);
        }
    }
    
    game.RenderGame();
    _getch();
    
    cout << Color::ShowCursor() << Color::RESET;
    
    return 0;
}
