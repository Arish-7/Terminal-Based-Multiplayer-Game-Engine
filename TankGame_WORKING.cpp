#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <conio.h>
using namespace std;

class SimpleTankGame {
private:
    int p1_x, p1_y, p1_hp;
    int p2_x, p2_y, p2_hp;
    int round_num;
    bool game_over;
    string winner;

public:
    SimpleTankGame() {
        p1_x = 5;   p1_y = 5;   p1_hp = 100;
        p2_x = 25;  p2_y = 15;  p2_hp = 100;
        round_num = 1;
        game_over = false;
        winner = "";
    }

    void display() {
        system("cls");
        cout << "\n";
        cout << "╔═══════════════════════════════════════════════════════╗\n";
        cout << "║        TANK BATTLE - Round " << round_num << "                        ║\n";
        cout << "╚═══════════════════════════════════════════════════════╝\n";
        cout << "\n";

        // Simple arena
        for (int y = 0; y < 20; y++) {
            for (int x = 0; x < 30; x++) {
                if (x == p1_x && y == p1_y) cout << "1";
                else if (x == p2_x && y == p2_y) cout << "2";
                else cout << ".";
            }
            cout << "\n";
        }

        cout << "\n";
        cout << "Player 1 (Tank 1) - HP: " << p1_hp << "/100\n";
        cout << "Player 2 (Tank 2) - HP: " << p2_hp << "/100\n";
        cout << "\n";
        cout << "Controls: W=Up  S=Down  A=Left  D=Right  E=Shoot  H=Heal  Q=Quit\n";
        cout << "\n";

        if (game_over) {
            cout << "*** " << winner << " ***\n";
        }
    }

    void process_input(char input, int player) {
        if (game_over) return;

        int& x = (player == 1) ? p1_x : p2_x;
        int& y = (player == 1) ? p1_y : p2_y;
        int& hp = (player == 1) ? p1_hp : p2_hp;
        int& opp_hp = (player == 1) ? p2_hp : p1_hp;
        int opp_x = (player == 1) ? p2_x : p1_x;
        int opp_y = (player == 1) ? p2_y : p1_y;

        if (input == 'w' && y > 0) {
            y--;
            cout << "Player " << player << " moved UP\n";
        }
        else if (input == 's' && y < 19) {
            y++;
            cout << "Player " << player << " moved DOWN\n";
        }
        else if (input == 'a' && x > 0) {
            x--;
            cout << "Player " << player << " moved LEFT\n";
        }
        else if (input == 'd' && x < 29) {
            x++;
            cout << "Player " << player << " moved RIGHT\n";
        }
        else if (input == 'e') {
            int dist = abs(x - opp_x) + abs(y - opp_y);
            if (dist <= 10) {
                int damage = 15 + rand() % 15;
                opp_hp -= damage;
                cout << "Player " << player << " SHOT! Damage: " << damage << "\n";
                if (opp_hp <= 0) {
                    opp_hp = 0;
                    game_over = true;
                    winner = "Player " + to_string(player) + " WINS!";
                }
            } else {
                cout << "Player " << player << " missed - target too far!\n";
            }
        }
        else if (input == 'h') {
            int heal = 20;
            hp = min(hp + heal, 100);
            cout << "Player " << player << " healed +20 HP\n";
        }
    }

    bool is_game_over() {
        return game_over;
    }

    void play() {
        srand(time(0));

        while (!game_over) {
            // Player 1 turn
            display();
            cout << "\nPlayer 1 turn - Enter move (w/a/s/d/e/h/q): ";
            char input = tolower(_getch());
            cout << input << "\n";

            if (input == 'q') {
                cout << "Game ended by Player 1\n";
                return;
            }
            process_input(input, 1);
            
            if (game_over) break;

            Sleep(500);

            // Player 2 turn
            display();
            cout << "\nPlayer 2 turn - Enter move (w/a/s/d/e/h/q): ";
            input = tolower(_getch());
            cout << input << "\n";

            if (input == 'q') {
                cout << "Game ended by Player 2\n";
                return;
            }
            process_input(input, 2);

            round_num++;
            Sleep(500);
        }

        display();
        cout << "\n" << winner << "\n";
        cout << "\nPress any key to return to menu...\n";
        _getch();
    }
};

int main() {
    SimpleTankGame game;
    game.play();
    return 0;
}
