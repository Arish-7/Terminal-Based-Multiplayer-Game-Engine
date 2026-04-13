#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <thread>
#include <conio.h>
#include <algorithm>

using namespace std;

// ============================================================================
// ANSI COLOR CODES
// ============================================================================

class Color {
public:
    static const string BLACK;
    static const string RED;
    static const string GREEN;
    static const string YELLOW;
    static const string BLUE;
    static const string MAGENTA;
    static const string CYAN;
    static const string WHITE;
    static const string GRAY;
    static const string LIGHT_RED;
    static const string LIGHT_GREEN;
    static const string LIGHT_YELLOW;
    static const string LIGHT_BLUE;
    static const string LIGHT_MAGENTA;
    static const string LIGHT_CYAN;
    static const string LIGHT_WHITE;
    static const string RESET;
    static const string BOLD;
    static const string DIM;
    static const string REVERSE;
    
    static string MoveCursor(int row, int col) {
        return "\033[" + to_string(row) + ";" + to_string(col) + "H";
    }
    
    static string HideCursor() {
        return "\033[?25l";
    }
    
    static string ShowCursor() {
        return "\033[?25h";
    }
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
const string Color::REVERSE = "\033[7m";

// ============================================================================
// GAME MENU SYSTEM
// ============================================================================

class GameLauncher {
private:
    struct GameOption {
        string name;
        string description;
        string exeName;
        string color;
    };
    
    vector<GameOption> games;
    int selectedGame;
    
public:
    GameLauncher() : selectedGame(0) {
        InitializeGames();
    }
    
    void InitializeGames() {
        games.push_back({
            "Tank Shooting Game",
            "Lead your tank into battle! Control movement,\nfire at enemies, and dominate the arena.",
            "GameStandalone.exe",
            Color::LIGHT_YELLOW
        });
        
        games.push_back({
            "Multi-Panel Dashboard",
            "Play THREE games simultaneously! Tank Shooting,\nSnake & Ladder, and Maze Explorer all in one view.",
            "GameDashboard_Professional.exe",
            Color::LIGHT_MAGENTA
        });
        
        games.push_back({
            "Standalone Single Terminal",
            "Classic multiplayer game with smooth rendering.\nTwo players competing in real-time.",
            "GameStandalone.exe",
            Color::LIGHT_CYAN
        });
    }
    
    void ClearScreen() {
        system("cls");
    }
    
    void DisplayTitleBanner() {
        cout << Color::BOLD + Color::LIGHT_MAGENTA;
        cout << "\n";
        cout << "   ╔════════════════════════════════════════════════════════════════════════════════════════════════════╗\n";
        cout << "   ║                                                                                                    ║\n";
        cout << "   ║                        🎮 TERMINAL GAME LAUNCHER - SELECT YOUR ADVENTURE 🎮                       ║\n";
        cout << "   ║                                                                                                    ║\n";
        cout << "   ║                          Advanced Terminal UI | Double Buffered Rendering                         ║\n";
        cout << "   ║                                                                                                    ║\n";
        cout << "   ╚════════════════════════════════════════════════════════════════════════════════════════════════════╝\n";
        cout << Color::RESET << "\n";
    }
    
    void DisplayGameOptions() {
        cout << Color::BOLD + Color::LIGHT_CYAN << "\n   SELECT A GAME:\n" << Color::RESET;
        cout << Color::CYAN << "   " << string(96, '-') << Color::RESET << "\n\n";
        
        for (size_t i = 0; i < games.size(); i++) {
            string prefix = (i == selectedGame) ? "  ▶ " : "     ";
            string bgColor = (i == selectedGame) ? Color::BOLD + games[i].color : games[i].color;
            string highlight = (i == selectedGame) ? Color::BOLD + Color::REVERSE : "";
            
            cout << prefix << bgColor << highlight;
            cout << "[" << (char)('1' + i) << "] " << games[i].name;
            cout << Color::RESET << "\n";
            
            cout << "         " << Color::DIM << games[i].description << Color::RESET << "\n\n";
        }
        
        cout << Color::CYAN << "   " << string(96, '-') << Color::RESET << "\n";
    }
    
    void DisplayControls() {
        cout << "\n" << Color::BOLD + Color::LIGHT_GREEN;
        cout << "   CONTROLS:\n" << Color::RESET;
        cout << Color::GREEN;
        cout << "   [1-" << (char)('0' + games.size()) << "]    Select game\n";
        cout << "   [UP/DOWN]   Navigate menu\n";
        cout << "   [ENTER]     Play selected game\n";
        cout << "   [Q]         Quit launcher\n";
        cout << Color::RESET << "\n";
    }
    
    void DisplayStats() {
        cout << Color::BOLD + Color::LIGHT_YELLOW;
        cout << "   GAME STATISTICS:\n" << Color::RESET;
        cout << Color::YELLOW;
        cout << "   Total Games: " << games.size() << "\n";
        cout << "   All games feature:\n";
        cout << "   ✓ Smooth Terminal Rendering    ✓ Double Buffering\n";
        cout << "   ✓ Professional UI Design       ✓ ANSI Color Support\n";
        cout << "   ✓ Interactive Controls         ✓ Optimized Frame Rate\n";
        cout << Color::RESET << "\n";
    }
    
    void DisplayFooter() {
        cout << Color::BOLD + Color::LIGHT_MAGENTA;
        cout << "   " << string(96, '═') << "\n";
        cout << "   Status: Ready to Play | Press a key to continue..." << "\n";
        cout << "   " << string(96, '═') << "\n";
        cout << Color::RESET;
    }
    
    void ShowMenu() {
        while (true) {
            ClearScreen();
            DisplayTitleBanner();
            DisplayGameOptions();
            DisplayControls();
            DisplayStats();
            DisplayFooter();
            
            char input = _getch();
            input = tolower(input);
            
            if (input == 'q') {
                ExitProgram();
                return;
            }
            
            if (input >= '1' && input <= '0' + (char)games.size()) {
                int gameIndex = input - '1';
                PlayGame(gameIndex);
                continue;
            }
            
            if (input == 72 || input == 'w') {  // UP arrow or W
                selectedGame = (selectedGame - 1 + games.size()) % games.size();
            } else if (input == 80 || input == 's') {  // DOWN arrow or S
                selectedGame = (selectedGame + 1) % games.size();
            } else if (input == 13) {  // ENTER
                PlayGame(selectedGame);
            }
        }
    }
    
    void PlayGame(int gameIndex) {
        ClearScreen();
        
        cout << Color::BOLD + Color::LIGHT_GREEN;
        cout << "\n╔════════════════════════════════════════╗\n";
        cout << "║  STARTING: " << games[gameIndex].name << "   ║\n";
        cout << "║                                        ║\n";
        cout << "║    Launching game...                   ║\n";
        cout << "║    Please wait...                      ║\n";
        cout << "╚════════════════════════════════════════╝" << Color::RESET << "\n\n";
        Sleep(1500);
        
        // Launch the game executable
        string command = games[gameIndex].exeName;
        system(command.c_str());
        
        // Return to menu
        cout << "\n" << Color::BOLD + Color::LIGHT_CYAN;
        cout << "Game finished! Press any key to return to menu...";
        cout << Color::RESET << "\n";
        _getch();
    }
    
    void ExitProgram() {
        ClearScreen();
        cout << "\n";
        cout << Color::BOLD + Color::LIGHT_GREEN;
        cout << "╔═══════════════════════════════════════════════════════════╗\n";
        cout << "║                                                           ║\n";
        cout << "║     Thank you for playing Terminal Game Launcher!        ║\n";
        cout << "║                                                           ║\n";
        cout << "║         See you next time, brave gamer! ⚡              ║\n";
        cout << "║                                                           ║\n";
        cout << "╚═══════════════════════════════════════════════════════════╝\n";
        cout << Color::RESET << "\n";
        Sleep(2000);
    }
};

// ============================================================================
// MAIN ENTRY POINT
// ============================================================================

int main() {
    // Setup console
    system("mode con: cols=100 lines=50");
    system("title Terminal Game Launcher");
    
    cout << Color::HideCursor();
    
    GameLauncher launcher;
    launcher.ShowMenu();
    
    cout << Color::ShowCursor();
    cout << Color::RESET;
    
    return 0;
}
