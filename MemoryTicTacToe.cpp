
#include "MemoryTicTacToe.h"
#include <iostream>
#include <algorithm>

using namespace std;
using namespace bgf;


// ================= Memory Board =================

MemoryBoard::MemoryBoard() : Board<char>(3, 3, ' ') {
}


// Update board
bool MemoryBoard::update_board(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != ' ')
        return false;

    if (move.get_symbol() != 'X' && move.get_symbol() != 'O')
        return false;

    board[x][y] = move.get_symbol();
    n_moves++;

    return true;
}


// Undo move
bool MemoryBoard::undo_move(const Move<char>& move) {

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


// Check if any winning line exists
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


// Check winner
bool MemoryBoard::is_win(const Player<char>& player) const {

    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {

        if (board[i][0] == s &&
            board[i][1] == s &&
            board[i][2] == s)
            return true;

        if (board[0][i] == s &&
            board[1][i] == s &&
            board[2][i] == s)
            return true;
    }

    if (board[0][0] == s &&
        board[1][1] == s &&
        board[2][2] == s)
        return true;

    if (board[0][2] == s &&
        board[1][1] == s &&
        board[2][0] == s)
        return true;

    return false;
}


// Check draw
bool MemoryBoard::is_draw(const Player<char>& player) const {

    return n_moves == 9 && !has_winning_line();
}


// Clone board
unique_ptr<Board<char>> MemoryBoard::clone() const {

    return make_unique<MemoryBoard>(*this);
}


// Get valid moves
vector<Move<char>> MemoryBoard::get_valid_moves(char symbol) const {

    vector<Move<char>> moves;

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            if (board[i][j] == ' ') {
                moves.push_back(Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}


// Display hidden symbols as #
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



// ================= Memory Console UI =================

MemoryConsoleUI::MemoryConsoleUI() : ConsoleUI<char>(3) {
}


// Create player
shared_ptr<Player<char>> MemoryConsoleUI::make_player(
    string name,
    char symbol,
    PlayerType type
) {

    if (type == PlayerType::RANDOM) {

        return make_shared<RandomPlayer<char>>(name, symbol);
    }

    if (type == PlayerType::AI) {

        return make_shared<MemoryMinimaxPlayer>(name, symbol);
    }

    return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
}


// Setup players
array<shared_ptr<Player<char>>, 2> MemoryConsoleUI::setup_players() {

    string name1, name2;

    cout << "Enter Player 1 name: ";
    cin >> name1;

    PlayerType type1 = prompt_player_type("Player 1");

    cout << "Enter Player 2 name: ";
    cin >> name2;

    PlayerType type2 = prompt_player_type("Player 2");

    return {
        make_player(name1, 'X', type1),
        make_player(name2, 'O', type2)
    };
}


// Display board
void MemoryConsoleUI::display_board_matrix(
    const vector<vector<char>>& matrix
) {

    cout << "\n";

    for (int i = 0; i < 3; i++) {

        cout << " ";

        for (int j = 0; j < 3; j++) {

            cout << matrix[i][j];

            if (j < 2)
                cout << " | ";
        }

        cout << "\n";

        if (i < 2)
            cout << "-----------\n";
    }

    cout << "\n";
}


// Get human move
optional<Move<char>> MemoryConsoleUI::get_human_move(
    const Player<char>& player
) {

    int row, col;

    cout << "\n" << player.get_name()
         << " (" << player.get_symbol() << ") turn\n";

    cout << "Remember the previous positions!\n";

    cout << "Enter row and column (0-2): ";

    cin >> row >> col;

    return Move<char>(row, col, player.get_symbol());
}



// ================= Memory Minimax Player =================

MemoryMinimaxPlayer::MemoryMinimaxPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {
}


// Get opponent symbol
char MemoryMinimaxPlayer::opponent_symbol() const {

    return (symbol == 'X') ? 'O' : 'X';
}


// Minimax algorithm
int MemoryMinimaxPlayer::minimax(MemoryBoard& board, char turn) {

    Player<char> ai("AI", symbol, PlayerType::AI);

    Player<char> opponent(
        "Opponent",
        opponent_symbol(),
        PlayerType::HUMAN
    );

    if (board.is_win(ai))
        return 100;

    if (board.is_win(opponent))
        return -100;

    if (board.is_draw(ai))
        return 0;


    vector<Move<char>> moves = board.get_valid_moves(turn);


    // AI tries to get the highest score
    if (turn == symbol) {

        int best_value = -1000;

        for (const auto& move : moves) {

            board.update_board(move);

            int value = minimax(board, opponent_symbol());

            board.undo_move(move);

            best_value = max(best_value, value);
        }

        return best_value;
    }


    // Opponent tries to get the lowest score
    else {

        int best_value = 1000;

        for (const auto& move : moves) {

            board.update_board(move);

            int value = minimax(board, symbol);

            board.undo_move(move);

            best_value = min(best_value, value);
        }

        return best_value;
    }
}


// Choose best move
optional<Move<char>> MemoryMinimaxPlayer::choose_move() {

    const Board<char>* base = get_board_ptr();

    if (!base)
        return nullopt;

    const MemoryBoard* real_board =
        dynamic_cast<const MemoryBoard*>(base);

    if (!real_board)
        return nullopt;


    MemoryBoard copy = *real_board;

    vector<Move<char>> moves = copy.get_valid_moves(symbol);

    if (moves.empty())
        return nullopt;


    int best_value = -1000;

    optional<Move<char>> best_move = nullopt;


    for (const auto& move : moves) {

        copy.update_board(move);

        int value = minimax(copy, opponent_symbol());

        copy.undo_move(move);


        if (value > best_value) {

            best_value = value;
            best_move = move;
        }
    }

    return best_move;
}
