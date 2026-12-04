#include "NumericalTicTacToe.h"
#include <iostream>
#include <limits>

using namespace std;

NumericalBoard::NumericalBoard()
    : Board<int>(3, 3, 0) {
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != 0)
        return false;

    if (number < 1 || number > 9)
        return false;

    if (odd_turn && number % 2 == 0)
        return false;

    if (!odd_turn && number % 2 != 0)
        return false;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == number)
                return false;
        }
    }

    board[x][y] = number;
    n_moves++;

    odd_turn = !odd_turn;

    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = 0;
    n_moves--;

    odd_turn = (move.get_symbol() % 2 == 0);

    return true;
}

bool NumericalBoard::has_winning_line() const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 &&
            board[i][1] != 0 &&
            board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15)
            return true;

        if (board[0][i] != 0 &&
            board[1][i] != 0 &&
            board[2][i] != 0 &&
            board[0][i] + board[1][i] + board[2][i] == 15)
            return true;
    }

    if (board[0][0] != 0 &&
        board[1][1] != 0 &&
        board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15)
        return true;

    if (board[0][2] != 0 &&
        board[1][1] != 0 &&
        board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15)
        return true;

    return false;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    return has_winning_line();
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !has_winning_line();
}

unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return make_unique<NumericalBoard>(*this);
}

vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    vector<bgf::Move<int>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] != 0)
                continue;

            for (int number = 1; number <= 9; number++) {
                if (symbol == 1 && number % 2 == 1)
                    moves.emplace_back(i, j, number);

                if (symbol == 2 && number % 2 == 0)
                    moves.emplace_back(i, j, number);
            }
        }
    }

    return moves;
}

NumericalConsoleUI::NumericalConsoleUI()
    : ConsoleUI<int>(3) {
}

array<shared_ptr<bgf::Player<int>>, 2>
NumericalConsoleUI::setup_players() {
    string name1, name2;

    cout << "Enter Player 1 name (Odd numbers): ";
    getline(cin >> ws, name1);

    cout << "Enter Player 2 name (Even numbers): ";
    getline(cin >> ws, name2);

    auto p1 = make_shared<bgf::Player<int>>(
        name1, 1, bgf::PlayerType::HUMAN);

    auto p2 = make_shared<bgf::Player<int>>(
        name2, 2, bgf::PlayerType::HUMAN);

    return { p1, p2 };
}

optional<bgf::Move<int>>
NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int row, col, number;

    cout << "\n" << player.get_name();

    if (player.get_symbol() == 1)
        cout << " (Odd numbers: 1, 3, 5, 7, 9)\n";
    else
        cout << " (Even numbers: 2, 4, 6, 8)\n";

    cout << "Enter row: ";
    cin >> row;

    cout << "Enter column: ";
    cin >> col;

    cout << "Enter your number: ";
    cin >> number;

    return bgf::Move<int>(row, col, number);
}
