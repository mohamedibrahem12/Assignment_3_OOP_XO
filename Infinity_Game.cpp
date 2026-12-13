#include "Infinity_Game.h"
#include <algorithm>
#include <cctype>
#include <cstdlib>

InfinityBoard::InfinityBoard() : Board<char>(3, 3, BLANK) {}

bool InfinityBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (s != 'X' && s != 'O') return false;

    // Board is full of marks (6): the oldest mark disappears first
    if (static_cast<int>(history.size()) == MAX_MARKS) {
        std::pair<int, int> oldest = history.front();
        history.pop_front();
        board[oldest.first][oldest.second] = BLANK;
    }

    board[x][y] = s;
    history.push_back({ x, y });
    ++n_moves;
    return true;
}


bool InfinityBoard::has_three(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    return false;
}

bool InfinityBoard::is_win(const Player<char>& player) const {
    return has_three(player.get_symbol());
}


bool InfinityBoard::is_draw(const Player<char>& player) const {
    return false;
}

std::unique_ptr<Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.push_back(Move<char>(i, j, symbol));
    return moves;
}


std::vector<std::vector<char>> InfinityBoard::get_display_matrix() const {
    std::vector<std::vector<char>> matrix = board;

    if (static_cast<int>(history.size()) == MAX_MARKS) {
        int x = history.front().first;
        int y = history.front().second;
        matrix[x][y] = static_cast<char>(std::tolower(matrix[x][y]));
    }
    return matrix;
}


InfinityConsoleUI::InfinityConsoleUI() : ConsoleUI<char>(3) {}

void InfinityConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());
    std::string line = "   " + std::string((cell_width + 2) * cols + 1, '-');

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width) << j << "  ";   // number above the cell
    std::cout << "\n" << line << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j)
            std::cout << std::setw(cell_width) << matrix[i][j] << " |";
        std::cout << "\n" << line << "\n";
    }
    std::cout << std::endl;
}

std::shared_ptr<Player<char>> InfinityConsoleUI::make_player(const std::string& name,
                                                             char symbol, PlayerType type) {
    if (type == PlayerType::RANDOM)
        return std::make_shared<RandomPlayer<char>>(name, symbol);
    if (type == PlayerType::AI)
        return std::make_shared<InfinityMinimaxPlayer>(name, symbol);
    return std::make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
}

std::array<std::shared_ptr<Player<char>>, 2> InfinityConsoleUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };   // X plays first

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        players[i] = make_player(name, symbols[i], type);
    }

    display_message("Note: a mark shown in lowercase (x / o) will disappear on the next move.");
    return players;
}

std::optional<Move<char>> InfinityConsoleUI::get_human_move(const Player<char>& player) {
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row and column (0-2): ";

    int x, y;
    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;   // engine will say "Invalid move"
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');   // throw away anything extra typed on the line
    return Move<char>(x, y, player.get_symbol());
}



InfinityMinimaxPlayer::InfinityMinimaxPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

char InfinityMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int InfinityMinimaxPlayer::minimax(const InfinityBoard& board, char turn, int depth) {
    if (board.has_three(symbol))            return 100 + depth;
    if (board.has_three(opponent_symbol())) return -100 - depth;
    if (depth == 0) return 0;

    char next = (turn == 'X') ? 'O' : 'X';
    bool my_turn = (turn == symbol);
    int best = my_turn ? -1000 : 1000;

    for (const Move<char>& m : board.get_valid_moves(turn)) {
        InfinityBoard copy = board;
        copy.update_board(m);
        int value = minimax(copy, next, depth - 1);

        best = my_turn ? std::max(best, value) : std::min(best, value);
    }
    return best;
}

std::optional<Move<char>> InfinityMinimaxPlayer::choose_move() {
    const InfinityBoard* real = dynamic_cast<const InfinityBoard*>(get_board_ptr());
    if (!real) return std::nullopt;

    std::optional<Move<char>> best_move = std::nullopt;
    int best_value = -1000;

    for (const Move<char>& m : real->get_valid_moves(symbol)) {
        InfinityBoard copy = *real;
        copy.update_board(m);
        int value = minimax(copy, opponent_symbol(), DEPTH - 1);

        bool better = value > best_value;
        bool same_but_central = best_move && value == best_value &&
            (std::abs(m.get_x() - 1) + std::abs(m.get_y() - 1)) <
            (std::abs(best_move->get_x() - 1) + std::abs(best_move->get_y() - 1));

        if (better || same_but_central) {
            best_value = value;
            best_move = m;
        }
    }
    return best_move;
}
