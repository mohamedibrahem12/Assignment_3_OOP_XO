#include "Pyramid.h"
#include <algorithm>
#include <iostream>
#include <limits>

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK) {}

bool PyramidBoard::is_valid_cell(int x, int y) const {
    if (!in_bounds(x, y)) return false;
    if (x == 0) return y == 2;
    if (x == 1) return y >= 1 && y <= 3;
    return x == 2;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    const char symbol = move.get_symbol();

    if (!is_valid_cell(x, y) || board[x][y] != BLANK) return false;
    if (symbol != 'X' && symbol != 'O') return false;

    board[x][y] = symbol;
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char>& move) {
    const int x = move.get_x();
    const int y = move.get_y();
    if (!is_valid_cell(x, y) || board[x][y] != move.get_symbol()) return false;

    board[x][y] = BLANK;
    if (n_moves > 0) --n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const {
    const char s = player.get_symbol();
    const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};


    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (!is_valid_cell(x, y) || board[x][y] != s) continue;

            for (const auto& direction : directions) {
                const int dx = direction[0];
                const int dy = direction[1];
                const int x2 = x + 2 * dx;
                const int y2 = y + 2 * dy;

                if (is_valid_cell(x + dx, y + dy) && is_valid_cell(x2, y2) &&
                    board[x + dx][y + dy] == s && board[x2][y2] == s) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (symbol != 'X' && symbol != 'O') return moves;

    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (is_valid_cell(x, y) && board[x][y] == BLANK)
                moves.emplace_back(x, y, symbol);
        }
    }
    return moves;
}

std::vector<std::vector<char>> PyramidBoard::get_display_matrix() const {

    std::vector<std::vector<char>> shown = board;
    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (!is_valid_cell(x, y)) shown[x][y] = '\0';
        }
    }
    return shown;
}

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)
        -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

        if (type == bgf::PlayerType::AI)
            return std::make_shared<PyramidAIPlayer>(name, symbol);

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
PyramidConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x = -1, y = -1;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (x y): ";
    while (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row and column (x y): ";
    }
    return bgf::Move<char>(x, y, player.get_symbol());
}

void PyramidConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {
    std::cout << "\n";
    for (int i = 0; i < static_cast<int>(matrix.size()); ++i) {
        int pad = (2 - i) * 2;
        std::cout << std::string(pad, ' ');
        for (int j = 0; j < static_cast<int>(matrix[i].size()); ++j) {
            if (matrix[i][j] != '\0') {
                char c = (matrix[i][j] == ' ') ? '.' : matrix[i][j];
                std::cout << "[" << c << "] ";
            }
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}


PyramidAIPlayer::PyramidAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char PyramidAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int PyramidAIPlayer::minimax(PyramidBoard& board, char turn) {
    bgf::Player<char> me("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol(), bgf::PlayerType::AI);

    if (board.is_win(me))
        return 10;

    if (board.is_win(opponent))
        return -10;

    if (board.is_draw(me))
        return 0;

    bool my_turn = (turn == symbol);
    int best = my_turn ? -100 : 100;
    char next = (turn == 'X') ? 'O' : 'X';

    for (const auto& move : board.get_valid_moves(turn)) {
        board.update_board(move);
        int value = minimax(board, next);
        board.undo_move(move);

        best = my_turn
            ? std::max(best, value)
            : std::min(best, value);
    }

    return best;
}

std::optional<bgf::Move<char>> PyramidAIPlayer::choose_move() {
    const PyramidBoard* real =
        dynamic_cast<const PyramidBoard*>(get_board_ptr());

    if (!real)
        return std::nullopt;

    PyramidBoard copy(*real);
    std::optional<bgf::Move<char>> best_move = std::nullopt;
    int best_value = -100;

    for (const auto& move : copy.get_valid_moves(symbol)) {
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
