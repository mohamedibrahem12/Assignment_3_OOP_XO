
#include "NumericalTicTacToe.h"
#include <iostream>
#include <algorithm>

using namespace std;
using namespace bgf;


// ================= Numerical Board =================

NumericalBoard::NumericalBoard()
    : Board<int>(3, 3, 0) {
}


// Update board
bool NumericalBoard::update_board(const Move<int>& move) {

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


// Undo move
bool NumericalBoard::undo_move(const Move<int>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y))
        return false;

    if (board[x][y] != move.get_symbol())
        return false;

    board[x][y] = 0;
    n_moves--;

    // Restore the correct turn
    odd_turn = (n_moves % 2 == 0);

    return true;
}


// Check winning line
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


// Check winner
bool NumericalBoard::is_win(const Player<int>& player) const {

    return has_winning_line();
}


// Check draw
bool NumericalBoard::is_draw(const Player<int>& player) const {

    return n_moves == 9 && !has_winning_line();
}


// Clone board
unique_ptr<Board<int>> NumericalBoard::clone() const {

    return make_unique<NumericalBoard>(*this);
}


// Get valid moves
vector<Move<int>> NumericalBoard::get_valid_moves(int symbol) const {

    vector<Move<int>> moves;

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



// ================= Numerical Console UI =================

NumericalConsoleUI::NumericalConsoleUI()
    : ConsoleUI<int>(3) {
}


// Create player
shared_ptr<Player<int>> NumericalConsoleUI::make_player(
    string name,
    int symbol,
    PlayerType type
) {

    if (type == PlayerType::RANDOM) {

        return make_shared<RandomPlayer<int>>(name, symbol);
    }

    if (type == PlayerType::AI) {

        return make_shared<NumericalMinimaxPlayer>(name, symbol);
    }

    return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
}


// Setup players
array<shared_ptr<Player<int>>, 2>
NumericalConsoleUI::setup_players() {

    string name1, name2;

    cout << "Enter Player 1 name (Odd numbers): ";
    getline(cin >> ws, name1);

    PlayerType type1 = prompt_player_type("Player 1");

    cout << "Enter Player 2 name (Even numbers): ";
    getline(cin >> ws, name2);

    PlayerType type2 = prompt_player_type("Player 2");

    return {
        make_player(name1, 1, type1),
        make_player(name2, 2, type2)
    };
}


// Get human move
optional<Move<int>> NumericalConsoleUI::get_human_move(
    const Player<int>& player
) {

    int row, col, number;

    cout << "\n" << player.get_name();

    if (player.get_symbol() == 1)
        cout << " (Odd numbers: 1, 3, 5, 7, 9)\n";
    else
        cout << " (Even numbers: 2, 4, 6, 8)\n";

    cout << "Enter row, column and number: ";

    cin >> row >> col >> number;

    return Move<int>(row, col, number);
}



// ================= Numerical Minimax Player =================

NumericalMinimaxPlayer::NumericalMinimaxPlayer(
    string name,
    int symbol
) : Player<int>(name, symbol, PlayerType::AI) {
}


// Get opponent symbol
int NumericalMinimaxPlayer::opponent_symbol() const {

    return (symbol == 1) ? 2 : 1;
}


// Minimax with Alpha-Beta Pruning
int NumericalMinimaxPlayer::minimax(
    NumericalBoard& board,
    int turn,
    int depth,
    int alpha,
    int beta
) {

    Player<int> ai("AI", symbol, PlayerType::AI);

    Player<int> opponent(
        "Opponent",
        opponent_symbol(),
        PlayerType::HUMAN
    );


    // Check if previous player won
    if (board.is_win(ai)) {

        int last_player = (turn == 1) ? 2 : 1;

        if (last_player == symbol)
            return 100 - depth;

        return -100 + depth;
    }


    // Check draw
    if (board.is_draw(ai))
        return 0;


    vector<Move<int>> moves = board.get_valid_moves(turn);


    // AI tries to maximize score
    if (turn == symbol) {

        int best_value = -1000;

        for (const auto& move : moves) {

            board.update_board(move);

            int value = minimax(
                board,
                opponent_symbol(),
                depth + 1,
                alpha,
                beta
            );

            board.undo_move(move);

            best_value = max(best_value, value);

            alpha = max(alpha, best_value);

            if (beta <= alpha)
                break;
        }

        return best_value;
    }


    // Opponent tries to minimize score
    else {

        int best_value = 1000;

        for (const auto& move : moves) {

            board.update_board(move);

            int value = minimax(
                board,
                symbol,
                depth + 1,
                alpha,
                beta
            );

            board.undo_move(move);

            best_value = min(best_value, value);

            beta = min(beta, best_value);

            if (beta <= alpha)
                break;
        }

        return best_value;
    }
}


// Choose best move
optional<Move<int>> NumericalMinimaxPlayer::choose_move() {

    const Board<int>* base = get_board_ptr();

    if (!base)
        return nullopt;

    const NumericalBoard* real_board =
        dynamic_cast<const NumericalBoard*>(base);

    if (!real_board)
        return nullopt;


    NumericalBoard copy = *real_board;

    vector<Move<int>> moves = copy.get_valid_moves(symbol);

    if (moves.empty())
        return nullopt;


    int best_value = -1000;

    optional<Move<int>> best_move = nullopt;


    for (const auto& move : moves) {

        copy.update_board(move);

        int value = minimax(
            copy,
            opponent_symbol(),
            1,
            -1000,
            1000
        );

        copy.undo_move(move);


        if (value > best_value) {

            best_value = value;
            best_move = move;
        }
    }

    return best_move;
}
