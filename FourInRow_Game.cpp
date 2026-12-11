#include "FourInRow_Game.h"
#include <algorithm>
#include <cstdlib>

FourInRowBoard::FourInRowBoard() : Board<char>(6, 7, BLANK) {}

bool FourInRowBoard::update_board(const Move<char>& move) {
    int col = move.get_y();
    char s = move.get_symbol();

    if (col < 0 || col >= columns) return false;
    if (s != 'X' && s != 'O') return false;

    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) {
            board[r][col] = s;
            ++n_moves;
            return true;
        }
    }
    return false;
}

bool FourInRowBoard::undo_move(const Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

    for (int r = 0; r < rows; ++r) {
        if (board[r][col] != BLANK) {
            if (board[r][col] != move.get_symbol()) return false;
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }
    return false;
}

bool FourInRowBoard::has_four(char symbol) const {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (const auto& d : dirs) {
                bool four = true;
                for (int k = 0; k < 4; ++k) {
                    int rr = r + k * d[0];
                    int cc = c + k * d[1];
                    if (!in_bounds(rr, cc) || board[rr][cc] != symbol) {
                        four = false;
                        break;
                    }
                }
                if (four) return true;
            }
        }
    }
    return false;
}

bool FourInRowBoard::is_win(const Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool FourInRowBoard::is_draw(const Player<char>& player) const {
    return n_moves == rows * columns && !has_four(player.get_symbol());
}

std::unique_ptr<Board<char>> FourInRowBoard::clone() const {
    return std::make_unique<FourInRowBoard>(*this);
}

std::vector<Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int c = 0; c < columns; ++c)
        if (board[0][c] == BLANK)
            moves.push_back(Move<char>(0, c, symbol));
    return moves;
}

FourInRowConsoleUI::FourInRowConsoleUI() : ConsoleUI<char>(3) {}

void FourInRowConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());
    std::string line = "   " + std::string((cell_width + 2) * cols + 1, '-');

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width) << j << "  ";
    std::cout << "\n" << line << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j)
            std::cout << std::setw(cell_width) << matrix[i][j] << " |";
        std::cout << "\n" << line << "\n";
    }
    std::cout << std::endl;
}

std::shared_ptr<Player<char>> FourInRowConsoleUI::make_player(const std::string& name,
                                                              char symbol, PlayerType type) {
    if (type == PlayerType::RANDOM)
        return std::make_shared<RandomPlayer<char>>(name, symbol);
    if (type == PlayerType::AI)
        return std::make_shared<FourInRowMinimaxPlayer>(name, symbol);
    return std::make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
}

std::array<std::shared_ptr<Player<char>>, 2> FourInRowConsoleUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };   // X plays first

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        players[i] = make_player(name, symbols[i], type);
    }
    return players;
}

std::optional<Move<char>> FourInRowConsoleUI::get_human_move(const Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter column (0-6): ";

    int col;
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return Move<char>(0, col, player.get_symbol());   // row is ignored, the piece falls
}

FourInRowMinimaxPlayer::FourInRowMinimaxPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

char FourInRowMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FourInRowMinimaxPlayer::minimax(FourInRowBoard& board, char turn, int depth) {
    if (board.has_four(symbol))            return 100 + depth;
    if (board.has_four(opponent_symbol())) return -100 - depth;
    if (depth == 0 || board.get_n_moves() == board.get_rows() * board.get_columns())
        return 0;

    char next = (turn == 'X') ? 'O' : 'X';
    bool my_turn = (turn == symbol);
    int best = my_turn ? -1000 : 1000;

    for (const Move<char>& m : board.get_valid_moves(turn)) {
        board.update_board(m);
        int value = minimax(board, next, depth - 1);
        board.undo_move(m);

        best = my_turn ? std::max(best, value) : std::min(best, value);
    }
    return best;
}

std::optional<Move<char>> FourInRowMinimaxPlayer::choose_move() {
    const FourInRowBoard* real = dynamic_cast<const FourInRowBoard*>(get_board_ptr());
    if (!real) return std::nullopt;

    FourInRowBoard copy(*real);

    std::optional<Move<char>> best_move = std::nullopt;
    int best_value = -1000;

    for (const Move<char>& m : copy.get_valid_moves(symbol)) {
        copy.update_board(m);
        int value = minimax(copy, opponent_symbol(), DEPTH - 1);
        copy.undo_move(m);

        bool better = value > best_value;
        bool same_but_central = best_move && value == best_value &&
                                std::abs(m.get_y() - 3) < std::abs(best_move->get_y() - 3);
        if (better || same_but_central) {
            best_value = value;
            best_move = m;
        }
    }
    return best_move;
}
