
#include "Misere_Game.h"
#include <iostream>
#include <iomanip>
#include <limits>

using namespace std;
using namespace bgf;

// ==================== MisereBoard ====================

MisereBoard::MisereBoard() : Board<char>(3, 3, BLANK) {
}

// Check if a player made three marks in a line.

bool MisereBoard::has_line(char symbol) const {

    // Check rows
    for (int i = 0; i < 3; i++) {

        if (board[i][0] == symbol &&
            board[i][1] == symbol &&
            board[i][2] == symbol) {

            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {

        if (board[0][j] == symbol &&
            board[1][j] == symbol &&
            board[2][j] == symbol) {

            return true;
        }
    }

    // Check first diagonal
    if (board[0][0] == symbol &&
        board[1][1] == symbol &&
        board[2][2] == symbol) {

        return true;
    }

    // Check second diagonal
    if (board[0][2] == symbol &&
        board[1][1] == symbol &&
        board[2][0] == symbol) {

        return true;
    }

    return false;
}

bool MisereBoard::has_line_for(char symbol) const {
    return has_line(symbol);
}

bool MisereBoard::is_full() const {
    return n_moves == 9;
}

// Add a move to the board.

bool MisereBoard::update_board(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) {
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

bool MisereBoard::undo_move(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y)) {
        return false;
    }

    if (board[x][y] != symbol) {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;

    return true;
}

// In Misere, the player who makes a line loses.

bool MisereBoard::is_win(const Player<char>& player) const {

    char opponent;

    if (player.get_symbol() == 'X') {
        opponent = 'O';
    }
    else {
        opponent = 'X';
    }

    return has_line(opponent);
}

bool MisereBoard::is_lose(const Player<char>& player) const {
    return has_line(player.get_symbol());
}

bool MisereBoard::is_draw(const Player<char>& player) const {

    if (is_full() == false) {
        return false;
    }

    if (has_line('X') || has_line('O')) {
        return false;
    }

    return true;
}

// Create a copy of the board.

unique_ptr<Board<char>> MisereBoard::clone() const {
    return make_unique<MisereBoard>(*this);
}

// Return all empty cells.

vector<Move<char>> MisereBoard::get_valid_moves(char symbol) const {

    vector<Move<char>> moves;

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            if (board[i][j] == BLANK) {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}


// ==================== MisereConsoleUI ====================

MisereConsoleUI::MisereConsoleUI() : ConsoleUI<char>(3) {
}

// Display the board.

void MisereConsoleUI::display_board_matrix(
    const vector<vector<char>>& matrix) const {

    if (matrix.empty()) {
        return;
    }

    cout << "\n    ";

    for (int j = 0; j < 3; j++) {
        cout << setw(cell_width) << j << "  ";
    }

    cout << "\n";

    for (int i = 0; i < 3; i++) {

        cout << i << " | ";

        for (int j = 0; j < 3; j++) {
            cout << matrix[i][j] << " | ";
        }

        cout << "\n";
    }

    cout << endl;
}

// Create the player depending on player type.

shared_ptr<Player<char>> MisereConsoleUI::make_player(
    const string& name, char symbol, PlayerType type) {

    if (type == PlayerType::RANDOM) {

        return make_shared<RandomPlayer<char>>(name, symbol);
    }

    if (type == PlayerType::AI) {

        return make_shared<MisereMinimaxPlayer>(name, symbol);
    }

    return make_shared<Player<char>>(
        name, symbol, PlayerType::HUMAN);
}

// Ask the user to choose the players.

array<shared_ptr<Player<char>>, 2>
MisereConsoleUI::setup_players() {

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
MisereConsoleUI::get_human_move(const Player<char>& player) {

    int row, col;

    cout << player.get_name() << " ("
         << player.get_symbol() << ")";

    cout << " Enter row and column (0-2): ";

    if (!(cin >> row >> col)) {

        cin.clear();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        return nullopt;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return Move<char>(row, col, player.get_symbol());
}


// ==================== MisereMinimaxPlayer ====================

MisereMinimaxPlayer::MisereMinimaxPlayer(
    string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}

char MisereMinimaxPlayer::opponent_symbol() const {

    if (symbol == 'X') {
        return 'O';
    }

    return 'X';
}

// Minimax checks all possible moves.

int MisereMinimaxPlayer::minimax(MisereBoard& board, char turn) {

    char previous_player;

    if (turn == 'X') {
        previous_player = 'O';
    }
    else {
        previous_player = 'X';
    }

    // Check if the previous player made a line.
    // That player loses in Misere.

    if (board.has_line_for(previous_player)) {

        if (previous_player == symbol) {
            return -100;
        }

        return 100;
    }

    if (board.is_full()) {
        return 0;
    }

    char next_turn;

    if (turn == 'X') {
        next_turn = 'O';
    }
    else {
        next_turn = 'X';
    }

    int best_value;

    if (turn == symbol) {
        best_value = -1000;
    }
    else {
        best_value = 1000;
    }

    vector<Move<char>> moves = board.get_valid_moves(turn);

    for (int i = 0; i < moves.size(); i++) {

        board.update_board(moves[i]);

        int value = minimax(board, next_turn);

        board.undo_move(moves[i]);

        if (turn == symbol) {

            if (value > best_value) {
                best_value = value;
            }
        }
        else {

            if (value < best_value) {
                best_value = value;
            }
        }
    }

    return best_value;
}

// Choose the best move for the AI.

optional<Move<char>> MisereMinimaxPlayer::choose_move() {

    const MisereBoard* real_board =
        dynamic_cast<const MisereBoard*>(get_board_ptr());

    if (real_board == nullptr) {
        return nullopt;
    }

    MisereBoard copy = *real_board;

    vector<Move<char>> moves = copy.get_valid_moves(symbol);

    optional<Move<char>> best_move = nullopt;

    int best_value = -1000;

    for (int i = 0; i < moves.size(); i++) {

        copy.update_board(moves[i]);

        char next_turn = opponent_symbol();

        int value = minimax(copy, next_turn);

        copy.undo_move(moves[i]);

        if (value > best_value) {

            best_value = value;

            best_move = moves[i];
        }
    }

    return best_move;
}
