
#include "MemoryTicTacToe.h"
#include <iostream>

using namespace std;

MemoryBoard::MemoryBoard()
    : Board<char>(3, 3, ' ') {
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    board[x][y] = symbol;
    n_moves++;

    return true;
}

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = ' ';
    n_moves--;

    return true;
}

bool MemoryBoard::has_winning_line() const {

    for (int i = 0; i < 3; i++) {

        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return true;

        if (board[0][i] != ' ' &&
            board[0][i] == board[1][i] &&
            board[1][i] == board[2][i])
            return true;
    }

    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return true;

    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return true;

    return false;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {

    char symbol = player.get_symbol();

    for (int i = 0; i < 3; i++) {

        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol)
            return true;

        if (board[0][i] == symbol &&
            board[1][i] == symbol &&
            board[2][i] == symbol)
            return true;
    }

    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol)
        return true;

    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol)
        return true;

    return false;
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !has_winning_line();
}

unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return make_unique<MemoryBoard>(*this);
}

vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {

    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] == ' ')
                moves.emplace_back(i, j, symbol);
        }
    }

    return moves;
}

// Display # instead of X and O
vector<vector<char>> MemoryBoard::get_display_matrix() const {

    vector<vector<char>> display(3, vector<char>(3, ' '));

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] != ' ')
                display[i][j] = '#';
        }
    }

    return display;
}

MemoryConsoleUI::MemoryConsoleUI()
    : ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2>
MemoryConsoleUI::setup_players() {

    string name1, name2;

    cout << "Enter Player 1 name: ";
    getline(cin >> ws, name1);

    cout << "Enter Player 2 name: ";
    getline(cin >> ws, name2);

    auto p1 = make_shared<bgf::Player<char>>(
        name1, 'X', bgf::PlayerType::HUMAN);

    auto p2 = make_shared<bgf::Player<char>>(
        name2, 'O', bgf::PlayerType::HUMAN);

    return { p1, p2 };
}

optional<bgf::Move<char>>
MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int row, col;

    cout << "\n" << player.get_name()
         << " (" << player.get_symbol() << ")\n";

    cout << "Remember the previous positions!\n";

    cout << "Enter row (0-2): ";
    cin >> row;

    cout << "Enter column (0-2): ";
    cin >> col;

    return bgf::Move<char>(row, col, player.get_symbol());
}
