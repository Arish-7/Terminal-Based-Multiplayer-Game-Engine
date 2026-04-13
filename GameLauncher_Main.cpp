#include <windows.h>
#include <iostream>
#include <string>
#include <conio.h>
using namespace std;

const int MENU_GAMES = 4;
string games[MENU_GAMES] = {
    "Tournament Mode (All 3 Games)",
    "Tank Shooting Game",
    "Snake & Ladder Game",
    "Maze Explorer"
};

string descriptions[MENU_GAMES] = {
    "Play all 3 games simultaneously!",
    "2-Player tank battle arena",
    "Race to position 100!",
    "Navigate the maze first!"
};

string executables[MENU_GAMES] = {
    "GameTournament.exe",
    "TankGame.exe",
    "SnakeLadderGame.exe",
    "MazeGame.exe"
};

void DrawMenu(int selected) {
    string output;
    output += "\033[2J\033[H";  // ANSI clear screen + home (fast, no subprocess)
    output += "\033[1;36m";
    output += "╔════════════════════════════════════════════════════════════╗\n";
    output += "║                  GAME COLLECTION MENU                      ║\n";
    output += "║           Choose a game to play (2-Player)                 ║\n";
    output += "╚════════════════════════════════════════════════════════════╝\n";
    output += "\033[0m\n";
    
    for (int i = 0; i < MENU_GAMES; i++) {
        if (i == selected) {
            output += "\033[1;33m▶ [" + to_string(i+1) + "] " + games[i] + "\033[0m\n";
            output += "  \033[1;37m→ " + descriptions[i] + "\033[0m\n";
        } else {
            output += "  [\033[37m" + to_string(i+1) + "\033[0m] " + games[i] + "\n";
            output += "    " + descriptions[i] + "\n";
        }
        output += "\n";
    }
    
    output += "\033[1;37m";
    output += "═══════════════════════════════════════════════════════════\n";
    output += "Controls: [↑↓] or [W/S] Navigate | [ENTER] or [SPACE] Select\n";
    output += "          [1-" + to_string(MENU_GAMES) + "] Quick Select | [Q] Quit\n";
    output += "\033[0m";
    
    cout << output;
    cout.flush();
}

int main() {
    ios::sync_with_stdio(false);
    cout.tie(nullptr);
    
    int selected = 0;
    bool running = true;
    
    while (running) {
        DrawMenu(selected);
        
        char input = _getch();
        input = tolower(input);
        
        if (input == 'q') {
            cout << "\033[2J\033[H";
            cout << "\033[1;32m";
            cout << "╔════════════════════════════════════════╗\n";
            cout << "║     Thanks for playing! Goodbye! >C    ║\n";
            cout << "╚════════════════════════════════════════╝\n";
            cout << "\033[0m";
            cout.flush();
            running = false;
        }
        else if (input == 'w' || input == 72) { // UP arrow
            selected = (selected - 1 + MENU_GAMES) % MENU_GAMES;
            if (input == 72) _getch(); // Consume second byte of arrow key
        }
        else if (input == 's' || input == 80) { // DOWN arrow
            selected = (selected + 1) % MENU_GAMES;
            if (input == 80) _getch(); // Consume second byte of arrow key
        }
        else if (input == 13 || input == ' ') { // ENTER or SPACE
            cout << "\033[2J\033[H";
            cout << "\033[1;32m▶ Loading: " << games[selected] << "...\033[0m\n\n";
            cout.flush();
            Sleep(500);
            
            string cmd = executables[selected];
            system(cmd.c_str());
            
            cout << "\n\033[1;37mPress any key to return to menu...\033[0m";
            cout.flush();
            _getch();
        }
        else if (input >= '1' && input < ('1' + MENU_GAMES)) {
            int choice = input - '1';
            cout << "\033[2J\033[H";
            cout << "\033[1;32m▶ Loading: " << games[choice] << "...\033[0m\n\n";
            cout.flush();
            Sleep(500);
            
            string cmd = executables[choice];
            system(cmd.c_str());
            
            cout << "\n\033[1;37mPress any key to return to menu...\033[0m";
            cout.flush();
            _getch();
        }
    }
    
    return 0;
}
