#include "FourByFour.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <utility>

FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {

    board[0] = {'O', 'X', 'O', 'X'};
    board[3] = {'X', 'O', 'X', 'O'};
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    const int to_x = move.get_x();
    const int to_y = move.get_y();
    const char symbol = move.get_symbol();


    if (!move.has_origin() || !in_bounds(to_x, to_y)) return false;
    if (symbol != 'X' && symbol != 'O') return false;
    if (board[to_x][to_y] != BLANK) return false;

    const auto origin = move.get_origin();
    const int from_x = origin->first;
    const int from_y = origin->second;

    if (!in_bounds(from_x, from_y) || board[from_x][from_y] != symbol)
        return false;


    const int distance = std::abs(to_x - from_x) + std::abs(to_y - from_y);
    if (distance != 1) return false;

    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = symbol;
    ++n_moves;
    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    const int to_x = move.get_x();
    const int to_y = move.get_y();
    const auto origin = move.get_origin();
    const int from_x = origin->first;
    const int from_y = origin->second;
    const char symbol = move.get_symbol();

    if (!in_bounds(to_x, to_y) || !in_bounds(from_x, from_y)) return false;
    if (board[to_x][to_y] != symbol || board[from_x][from_y] != BLANK)
        return false;

    board[to_x][to_y] = BLANK;
    board[from_x][from_y] = symbol;
    if (n_moves > 0) --n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    const char s = player.get_symbol();
    const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};

    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] != s) continue;

            for (const auto& direction : directions) {
                const int dx = direction[0];
                const int dy = direction[1];
                const int x2 = x + 2 * dx;
                const int y2 = y + 2 * dy;

                if (in_bounds(x2, y2) &&
                    board[x + dx][y + dy] == s &&
                    board[x2][y2] == s) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool FourByFourBoard::has_legal_move(char symbol) const {
    return !get_valid_moves(symbol).empty();
}

bool FourByFourBoard::is_draw(const bgf::Player<char>&) const {
    return !has_legal_move('X') || !has_legal_move('O');
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'X' && symbol != 'O') return moves;

    const int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] != symbol) continue;

            for (const auto& direction : directions) {
                const int next_x = x + direction[0];
                const int next_y = y + direction[1];
                if (in_bounds(next_x, next_y) && board[next_x][next_y] == BLANK) {

                    moves.emplace_back(next_x, next_y, symbol, x, y);
                }
            }
        }
    }
    return moves;
}
FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        if (type == bgf::PlayerType::AI)
            return std::make_shared<FourByFourAIPlayer>(name, symbol);

        return std::make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int from_x = -1, from_y = -1, to_x = -1, to_y = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter from (x y) and to (x y): ";
    while (!(std::cin >> from_x >> from_y >> to_x >> to_y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter from (x y) and to (x y): ";
    }
    return bgf::Move<char>(to_x, to_y, player.get_symbol(), from_x, from_y);
}
FourByFourAIPlayer::FourByFourAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char FourByFourAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FourByFourAIPlayer::evaluate(const FourByFourBoard& board) const {
    bgf::Player<char> me("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol(), bgf::PlayerType::AI);

    if (board.is_win(me))
        return 10000;

    if (board.is_win(opponent))
        return -10000;

    const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    int score = 0;

    for (int x = 0; x < 4; x++) {
        for (int y = 0; y < 4; y++) {
            for (const auto& d : directions) {
                int x2 = x + 2 * d[0];
                int y2 = y + 2 * d[1];

                if (x2 < 0 || x2 >= 4 || y2 < 0 || y2 >= 4)
                    continue;

                int mine = 0;
                int theirs = 0;

                for (int k = 0; k < 3; k++) {
                    char c = board.get_cell(x + k * d[0], y + k * d[1]);
                    if (c == symbol)
                        mine++;
                    else if (c == opponent_symbol())
                        theirs++;
                }

                if (theirs == 0) {
                    if (mine == 2) score += 12;
                    else if (mine == 1) score += 2;
                }

                if (mine == 0) {
                    if (theirs == 2) score -= 14;
                    else if (theirs == 1) score -= 2;
                }
            }
        }
    }

    return score;
}

int FourByFourAIPlayer::minimax(
    FourByFourBoard& board,
    char turn,
    int depth,
    int alpha,
    int beta) const {
    bgf::Player<char> me("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol(), bgf::PlayerType::AI);

    if (board.is_win(me))
        return 10000 + depth;

    if (board.is_win(opponent))
        return -10000 - depth;

    if (board.is_draw(me))
        return 0;

    if (depth == 0)
        return evaluate(board);

    auto moves = board.get_valid_moves(turn);

    if (moves.empty())
        return evaluate(board);

    bool maximizing = (turn == symbol);
    int best = maximizing ? -100000 : 100000;
    char next = (turn == 'X') ? 'O' : 'X';

    for (const auto& move : moves) {
        board.update_board(move);
        int value = minimax(board, next, depth - 1, alpha, beta);
        board.undo_move(move);

        if (maximizing) {
            best = std::max(best, value);
            alpha = std::max(alpha, best);
        }
        else {
            best = std::min(best, value);
            beta = std::min(beta, best);
        }

        if (beta <= alpha)
            break;
    }

    return best;
}

std::optional<bgf::Move<char>> FourByFourAIPlayer::choose_move() {
    const FourByFourBoard* real =
        dynamic_cast<const FourByFourBoard*>(get_board_ptr());

    if (!real)
        return std::nullopt;

    FourByFourBoard copy(*real);
    std::optional<bgf::Move<char>> best_move = std::nullopt;
    int best_value = -100000;

    for (const auto& move : copy.get_valid_moves(symbol)) {
        copy.update_board(move);
        int value = minimax(copy, opponent_symbol(), 5, -100000, 100000);
        copy.undo_move(move);

        if (value > best_value) {
            best_value = value;
            best_move = move;
        }
    }

    return best_move;
}
