#include "FiveByFive_Game.h"
#include <algorithm>
#include <iostream>

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, ' ') {}

int FiveByFiveBoard::count_three(char sym) const {
    int count = 0;
    int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            for (auto& d : dirs) {
                int r1 = r + d[0], c1 = c + d[1];
                int r2 = r + 2 * d[0], c2 = c + 2 * d[1];
                if (in_bounds(r1, c1) && in_bounds(r2, c2) &&
                    board[r][c] == sym && board[r1][c1] == sym && board[r2][c2] == sym)
                    ++count;
            }
    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] != ' ' || n_moves >= 24) return false;
    board[r][c] = move.get_symbol();
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    if (!in_bounds(r, c) || board[r][c] == ' ') return false;
    board[r][c] = ' ';
    --n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char other = (player.get_symbol() == 'X') ? 'O' : 'X';
    return count_three(player.get_symbol()) > count_three(other);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char other = (player.get_symbol() == 'X') ? 'O' : 'X';
    return count_three(player.get_symbol()) < count_three(other);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char other = (player.get_symbol() == 'X') ? 'O' : 'X';
    return count_three(player.get_symbol()) == count_three(other);
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char sym) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c < 5; ++c)
            if (board[r][c] == ' ') moves.emplace_back(r, c, sym);
    return moves;
}

FiveByFiveMinimaxPlayer::FiveByFiveMinimaxPlayer(std::string name, char sym)
    : bgf::Player<char>(std::move(name), sym, bgf::PlayerType::AI) {}

char FiveByFiveMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveMinimaxPlayer::minimax(bgf::Board<char>& board, int depth, bool is_max) {
    auto* b = dynamic_cast<FiveByFiveBoard*>(&board);
    if (!b) return 0;
    if (depth == 0 || b->get_valid_moves(symbol).empty()) {
        return b->count_three(symbol) - b->count_three(opponent_symbol());
    }

    char turn_sym = is_max ? symbol : opponent_symbol();
    auto moves = b->get_valid_moves(turn_sym);
    int best = is_max ? -100000 : 100000;

    for (const auto& m : moves) {
        if (!b->update_board(m)) continue;
        int score = minimax(*b, depth - 1, !is_max);
        b->undo_move(m);
        best = is_max ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> FiveByFiveMinimaxPlayer::choose_move() {
    auto copy = boardPtr->clone();
    auto moves = copy->get_valid_moves(symbol);
    if (moves.empty()) return std::nullopt;

    int best_score = -100000;
    auto best_move = moves[0];

    for (const auto& m : moves) {
        if (!copy->update_board(m)) continue;
        int score = minimax(*copy, 2, false);
        copy->undo_move(m);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto make_p = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        auto type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        if (type == bgf::PlayerType::AI)     return std::make_shared<FiveByFiveMinimaxPlayer>(name, sym);
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return {make_p("Player X", 'X'), make_p("Player O", 'O')};
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ") row col: ";
    std::cin >> r >> c;
    return bgf::Move<char>(r, c, player.get_symbol());
}
