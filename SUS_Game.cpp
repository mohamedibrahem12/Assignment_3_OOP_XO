#include "SUS_Game.h"
#include <algorithm>

// ============================================================
//  SUSBoard
// ============================================================

SUSBoard::SUSBoard() : Board<char>(3, 3, BLANK) {}

int& SUSBoard::score_of(char symbol) {
    return (symbol == 'S') ? score_s : score_u;
}

int SUSBoard::get_score(char symbol) const {
    return (symbol == 'S') ? score_s : score_u;
}

bool SUSBoard::is_full() const {
    return n_moves == rows * columns;
}

// Counts the S-U-S lines that pass through (x, y).
// In a 3x3 board there are only 8 lines: 3 rows, 3 columns, 2 diagonals.
int SUSBoard::count_sus_at(int x, int y) const {
    const int lines[8][6] = {
        {0,0, 0,1, 0,2}, {1,0, 1,1, 1,2}, {2,0, 2,1, 2,2},   // rows
        {0,0, 1,0, 2,0}, {0,1, 1,1, 2,1}, {0,2, 1,2, 2,2},   // columns
        {0,0, 1,1, 2,2}, {0,2, 1,1, 2,0}                     // diagonals
    };

    int count = 0;
    for (const auto& l : lines) {
        // is the cell (x,y) one of the 3 cells of this line?
        bool has_cell = (l[0] == x && l[1] == y) ||
                        (l[2] == x && l[3] == y) ||
                        (l[4] == x && l[5] == y);

        // is the line S-U-S ?
        if (has_cell &&
            board[l[0]][l[1]] == 'S' &&
            board[l[2]][l[3]] == 'U' &&
            board[l[4]][l[5]] == 'S')
            ++count;
    }
    return count;
}

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (s != 'S' && s != 'U') return false;

    board[x][y] = s;
    ++n_moves;
    score_of(s) += count_sus_at(x, y);   // points for the sequences just created
    return true;
}

bool SUSBoard::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != s) return false;

    score_of(s) -= count_sus_at(x, y);   // remove the points this move gave
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// The game ends only when the board is full, then we compare scores.
bool SUSBoard::is_win(const Player<char>& player) const {
    if (!is_full()) return false;
    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return get_score(me) > get_score(other);
}

// Engine calls this after each move: if the player who just moved has
// fewer points at the end, the opponent wins.
bool SUSBoard::is_lose(const Player<char>& player) const {
    if (!is_full()) return false;
    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return get_score(me) < get_score(other);
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    if (!is_full()) return false;
    return get_score('S') == get_score('U');
}

std::unique_ptr<Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < columns; ++j)
            if (board[i][j] == BLANK)
                moves.push_back(Move<char>(i, j, symbol));
    return moves;
}

// ============================================================
//  SUSConsoleUI
// ============================================================

SUSConsoleUI::SUSConsoleUI() : ConsoleUI<char>(3) {}

// Same as the framework's display, but the column numbers are aligned
// exactly above the cells (the framework header drifts to the left).
void SUSConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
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

std::shared_ptr<Player<char>> SUSConsoleUI::make_player(const std::string& name,
                                                        char symbol, PlayerType type) {
    if (type == PlayerType::RANDOM)
        return std::make_shared<RandomPlayer<char>>(name, symbol);
    if (type == PlayerType::AI)
        return std::make_shared<SUSMinimaxPlayer>(name, symbol);
    return std::make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
}

std::array<std::shared_ptr<Player<char>>, 2> SUSConsoleUI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'S', 'U' };   // each player keeps one letter

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        players[i] = make_player(name, symbols[i], type);
    }
    return players;
}

std::optional<Move<char>> SUSConsoleUI::get_human_move(const Player<char>& player) {
    // show current scores (read from the board the player points to)
    const SUSBoard* b = dynamic_cast<const SUSBoard*>(player.get_board_ptr());
    if (b)
        std::cout << "Score -> S: " << b->get_score('S')
                  << " | U: " << b->get_score('U') << "\n";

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

// ============================================================
//  SUSMinimaxPlayer
// ============================================================

SUSMinimaxPlayer::SUSMinimaxPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

char SUSMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'S') ? 'U' : 'S';
}

// Returns (my score - opponent score) assuming both play perfectly.
// 'turn' is the letter of the player who moves now.
int SUSMinimaxPlayer::minimax(SUSBoard& board, char turn) {
    if (board.is_full())
        return board.get_score(symbol) - board.get_score(opponent_symbol());

    char next = (turn == 'S') ? 'U' : 'S';
    bool my_turn = (turn == symbol);
    int best = my_turn ? -100 : 100;

    for (const Move<char>& m : board.get_valid_moves(turn)) {
        board.update_board(m);
        int value = minimax(board, next);
        board.undo_move(m);

        best = my_turn ? std::max(best, value) : std::min(best, value);
    }
    return best;
}

std::optional<Move<char>> SUSMinimaxPlayer::choose_move() {
    const SUSBoard* real = dynamic_cast<const SUSBoard*>(get_board_ptr());
    if (!real) return std::nullopt;

    SUSBoard copy(*real);   // play on a copy, never touch the real board

    std::optional<Move<char>> best_move = std::nullopt;
    int best_value = -100;

    for (const Move<char>& m : copy.get_valid_moves(symbol)) {
        copy.update_board(m);
        int value = minimax(copy, opponent_symbol());
        copy.undo_move(m);

        if (value > best_value) {
            best_value = value;
            best_move = m;
        }
    }
    return best_move;
}
