#include "Diamond_Game.h"
#include <iostream>
#include <limits>

using namespace std;
using namespace bgf;

// ==================== DiamondBoard ====================

DiamondBoard::DiamondBoard() : Board<char>(5, 5, BLANK) {
}

// Check if this cell belongs to the diamond.

bool DiamondBoard::is_valid_cell(int row, int col) const {

    if (row == 0 || row == 4) {
        return col == 2;
    }

    if (row == 1 || row == 3) {
        return col >= 1 && col <= 3;
    }

    if (row == 2) {
        return col >= 0 && col <= 4;
    }

    return false;
}

bool DiamondBoard::is_full() const {
    return n_moves == 13;
}

// Add a move to the board.

bool DiamondBoard::update_board(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }

    if (!is_valid_cell(x, y)) {
        return false;
    }

    if (board[x][y] != BLANK) {
        return false;
    }

    if (symbol != 'X' && symbol != 'O') {
        return false;
    }

    board[x][y] = symbol;
    n_moves++;

    return true;
}

// Remove a move from the board.

bool DiamondBoard::undo_move(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }

    if (!is_valid_cell(x, y)) {
        return false;
    }

    if (board[x][y] != symbol) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;

    return true;
}

// Check if there is a line of 3 or 4 marks.

bool DiamondBoard::has_line(
    char symbol, int length, int dx, int dy) const {

    for (int i = 0; i < 5; i++) {

        for (int j = 0; j < 5; j++) {

            bool complete = true;

            for (int k = 0; k < length; k++) {

                int x = i + k * dx;
                int y = j + k * dy;

                if (!in_bounds(x, y)) {
                    complete = false;
                    break;
                }

                if (!is_valid_cell(x, y)) {
                    complete = false;
                    break;
                }

                if (board[x][y] != symbol) {
                    complete = false;
                    break;
                }
            }

            if (complete) {
                return true;
            }
        }
    }

    return false;
}

// Check the winning condition.

bool DiamondBoard::has_winning_pattern(char symbol) const {

    int dx[4] = { 0, 1, 1, 1 };
    int dy[4] = { 1, 0, 1, -1 };

    // Check every possible line of 3 marks.

    for (int d3 = 0; d3 < 4; d3++) {

        for (int i = 0; i < 5; i++) {

            for (int j = 0; j < 5; j++) {

                bool three_complete = true;

                for (int k = 0; k < 3; k++) {

                    int x = i + k * dx[d3];
                    int y = j + k * dy[d3];

                    if (!in_bounds(x, y) ||
                        !is_valid_cell(x, y) ||
                        board[x][y] != symbol) {

                        three_complete = false;
                        break;
                    }
                }

                if (!three_complete) {
                    continue;
                }

                // Check every possible line of 4
                // in a different direction.

                for (int d4 = 0; d4 < 4; d4++) {

                    if (d3 == d4) {
                        continue;
                    }

                    for (int a = 0; a < 5; a++) {

                        for (int b = 0; b < 5; b++) {

                            bool four_complete = true;
                            bool shared_cell = false;

                            for (int k = 0; k < 4; k++) {

                                int x = a + k * dx[d4];
                                int y = b + k * dy[d4];

                                if (!in_bounds(x, y) ||
                                    !is_valid_cell(x, y) ||
                                    board[x][y] != symbol) {

                                    four_complete = false;
                                    break;
                                }

                                // Check if the two lines
                                // share at least one cell.

                                for (int m = 0; m < 3; m++) {

                                    int x3 = i + m * dx[d3];
                                    int y3 = j + m * dy[d3];

                                    if (x == x3 && y == y3) {
                                        shared_cell = true;
                                    }
                                }
                            }

                            if (four_complete && shared_cell) {
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }

    return false;
}

bool DiamondBoard::is_win(const Player<char>& player) const {

    return has_winning_pattern(player.get_symbol());
}

bool DiamondBoard::is_lose(const Player<char>& player) const {

    return false;
}

bool DiamondBoard::is_draw(const Player<char>& player) const {

    if (!is_full()) {
        return false;
    }

    if (has_winning_pattern('X')) {
        return false;
    }

    if (has_winning_pattern('O')) {
        return false;
    }

    return true;
}

// Create a copy of the board.

unique_ptr<Board<char>> DiamondBoard::clone() const {

    return make_unique<DiamondBoard>(*this);
}

// Get all empty cells inside the diamond.

vector<Move<char>> DiamondBoard::get_valid_moves(char symbol) const {

    vector<Move<char>> moves;

    for (int i = 0; i < 5; i++) {

        for (int j = 0; j < 5; j++) {

            if (is_valid_cell(i, j) && board[i][j] == BLANK) {

                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

// Display the diamond board.

vector<vector<char>> DiamondBoard::get_display_matrix() const {

    vector<vector<char>> display(5, vector<char>(5, '.'));

    for (int i = 0; i < 5; i++) {

        for (int j = 0; j < 5; j++) {

            if (is_valid_cell(i, j)) {
                display[i][j] = board[i][j];
            }
        }
    }

    return display;
}

// ==================== DiamondConsoleUI ====================

DiamondConsoleUI::DiamondConsoleUI() : ConsoleUI<char>(3) {
}

// Display the board.

void DiamondConsoleUI::display_board_matrix(
    const vector<vector<char>>& matrix) const {

    if (matrix.empty()) {
        return;
    }

    cout << "\n";

    cout << "       ";

    for (int j = 0; j < 5; j++) {
        cout << j << "   ";
    }

    cout << "\n";

    for (int i = 0; i < 5; i++) {

        cout << i << "      ";

        for (int j = 0; j < 5; j++) {

            if (matrix[i][j] == '.') {
                cout << "    ";
            }
            else {
                cout << matrix[i][j] << "   ";
            }
        }

        cout << "\n";
    }

    cout << endl;
}

// Create the player.

shared_ptr<Player<char>> DiamondConsoleUI::make_player(
    const string& name, char symbol, PlayerType type) {

    if (type == PlayerType::RANDOM) {

        return make_shared<RandomPlayer<char>>(name, symbol);
    }

    if (type == PlayerType::AI) {

        return make_shared<DiamondSmartPlayer>(name, symbol);
    }

    return make_shared<Player<char>>(
        name, symbol, PlayerType::HUMAN);
}

// Choose the players.

array<shared_ptr<Player<char>>, 2>
DiamondConsoleUI::setup_players() {

    array<shared_ptr<Player<char>>, 2> players;

    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; i++) {

        string label = "Player " + to_string(i + 1);

        string name = prompt_player_name(label);

        PlayerType type = prompt_player_type(label);

        players[i] = make_player(name, symbols[i], type);
    }

    return players;
}

// Get the human player's move.

optional<Move<char>>
DiamondConsoleUI::get_human_move(const Player<char>& player) {

    int row, col;

    cout << player.get_name() << " ("
         << player.get_symbol() << ")";

    cout << " Enter row and column (0-4): ";

    if (!(cin >> row >> col)) {

        cin.clear();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return nullopt;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return Move<char>(row, col, player.get_symbol());
}

// ==================== DiamondSmartPlayer ====================

DiamondSmartPlayer::DiamondSmartPlayer(
    string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

char DiamondSmartPlayer::opponent_symbol() const {

    if (symbol == 'X') {
        return 'O';
    }

    return 'X';
}

// Choose a good move for the AI.

optional<Move<char>> DiamondSmartPlayer::choose_move() {

    const DiamondBoard* real_board =
        dynamic_cast<const DiamondBoard*>(get_board_ptr());

    if (real_board == nullptr) {
        return nullopt;
    }

    DiamondBoard copy = *real_board;

    Player<char> my_player("AI", symbol, PlayerType::AI);

    Player<char> opponent(
        "Opponent", opponent_symbol(), PlayerType::HUMAN);

    vector<Move<char>> moves = copy.get_valid_moves(symbol);

    if (moves.empty()) {
        return nullopt;
    }

    // First: check if AI can win immediately.

    for (int i = 0; i < moves.size(); i++) {

        copy.update_board(moves[i]);

        if (copy.is_win(my_player)) {

            copy.undo_move(moves[i]);

            return moves[i];
        }

        copy.undo_move(moves[i]);
    }

    // Second: stop the opponent from winning immediately.

    for (int i = 0; i < moves.size(); i++) {

        copy.update_board(moves[i]);

        bool opponent_can_win = false;

        vector<Move<char>> opponent_moves =
            copy.get_valid_moves(opponent_symbol());

        for (int j = 0; j < opponent_moves.size(); j++) {

            copy.update_board(opponent_moves[j]);

            if (copy.is_win(opponent)) {
                opponent_can_win = true;
            }

            copy.undo_move(opponent_moves[j]);

            if (opponent_can_win) {
                break;
            }
        }

        copy.undo_move(moves[i]);

        if (opponent_can_win == false) {
            return moves[i];
        }
    }

    // If there is no safe move, choose the first empty cell.

    return moves[0];
}
