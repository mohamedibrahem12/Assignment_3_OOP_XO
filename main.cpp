#include <iostream>
#include <memory>

#include "BoardGame_Framework.h"
#include "NumericalTicTacToe.h"
#include "MemoryTicTacToe.h"

using namespace std;

int main() {

    int choice;

    cout << "===== TIC TAC TOE GAMES =====\n";

    cout << "9. Numerical Tic-Tac-Toe\n";
    cout << "13. Memory Tic-Tac-Toe\n";

    cout << "Choose a game: ";
    cin >> choice;

    if (choice == 9) {

        auto board = make_shared<NumericalBoard>();

        auto ui = make_shared<NumericalConsoleUI>();

        auto players = ui->setup_players();

        bgf::GameEngine<int> game(board, players, ui);

        game.run();
    }

    else if (choice == 13) {

        auto board = make_shared<MemoryBoard>();

        auto ui = make_shared<MemoryConsoleUI>();

        auto players = ui->setup_players();

        bgf::GameEngine<char> game(board, players, ui);

        game.run();
    }

    else {
        cout << "Invalid choice!\n";
    }

    return 0;
}