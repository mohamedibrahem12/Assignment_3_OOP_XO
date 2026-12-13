#include "WordXO_Game.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>

WordXOBoard::WordXOBoard(const std::string& dict_file) : bgf::Board<char>(3, 3, ' ') {
    std::ifstream in(dict_file);
    std::string w;
    while (in >> w) {
        if (w.size() == 3) {
            for (char& c : w) c = std::toupper(c);
            words.insert(w);
        }
    }
}

bool WordXOBoard::check_word(std::string s) const {
    if (s.find(' ') != std::string::npos) return false;
    if (words.count(s)) return true;
    std::reverse(s.begin(), s.end());
    return words.count(s) > 0;
}

bool WordXOBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char ch = std::toupper(move.get_symbol());
    if (!in_bounds(r, c) || board[r][c] != ' ' || !std::isalpha(ch)) return false;
    board[r][c] = ch;
    ++n_moves;
    return true;
}

bool WordXOBoard::undo_move(const bgf::Move<char>& move) {
    int r = move.get_x(), c = move.get_y();
    char ch = std::toupper(move.get_symbol());
    if (!in_bounds(r, c) || board[r][c] == ' ') return false;
    if (std::isalpha(ch) && board[r][c] != ch) return false;
    board[r][c] = ' ';
    --n_moves;
    return true;
}

bool WordXOBoard::is_win(const bgf::Player<char>&) const {
    std::vector<std::string> lines = {
        {board[0][0], board[0][1], board[0][2]},
        {board[1][0], board[1][1], board[1][2]},
        {board[2][0], board[2][1], board[2][2]},
        {board[0][0], board[1][0], board[2][0]},
        {board[0][1], board[1][1], board[2][1]},
        {board[0][2], board[1][2], board[2][2]},
        {board[0][0], board[1][1], board[2][2]},
        {board[0][2], board[1][1], board[2][0]}
    };
    for (const auto& line : lines)
        if (check_word(line)) return true;
    return false;
}

bool WordXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordXOBoard::clone() const {
    return std::make_unique<WordXOBoard>(*this);
}

std::vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char sym) const {
    std::vector<bgf::Move<char>> moves;
    char ch = std::isalpha(sym) ? std::toupper(sym) : 'A';
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == ' ') moves.emplace_back(r, c, ch);
    return moves;
}

WordMinimaxPlayer::WordMinimaxPlayer(std::string name, char sym)
    : bgf::Player<char>(std::move(name), sym, bgf::PlayerType::AI) {}

char WordMinimaxPlayer::opponent_symbol() const {
    return (symbol == 'A') ? 'B' : 'A';
}

int WordMinimaxPlayer::minimax(bgf::Board<char>& board, int depth, bool is_max) {
    if (board.is_win(*this)) return is_max ? (10 + depth) : (-10 - depth);
    if (board.is_draw(*this) || depth == 0) return 0;

    auto moves = board.get_valid_moves('A');
    if (moves.empty()) return 0;

    int best = is_max ? -1000 : 1000;
    for (const auto& m : moves) {
        for (char ch : {'E', 'A', 'R', 'O', 'T', 'I'}) {
            bgf::Move<char> test(m.get_x(), m.get_y(), ch);
            if (!board.update_board(test)) continue;
            int score = minimax(board, depth - 1, !is_max);
            board.undo_move(test);
            best = is_max ? std::max(best, score) : std::min(best, score);
        }
    }
    return best;
}

std::optional<bgf::Move<char>> WordMinimaxPlayer::choose_move() {
    auto copy = boardPtr->clone();
    auto moves = copy->get_valid_moves('A');
    if (moves.empty()) return std::nullopt;

    int best_score = -10000;
    bgf::Move<char> best_move(moves[0].get_x(), moves[0].get_y(), 'E');

    for (const auto& m : moves) {
        for (char ch : {'E', 'A', 'R', 'O', 'T', 'I', 'S', 'N'}) {
            bgf::Move<char> test(m.get_x(), m.get_y(), ch);
            if (!copy->update_board(test)) continue;
            int score = minimax(*copy, 2, false);
            copy->undo_move(test);
            if (score > best_score) {
                best_score = score;
                best_move = test;
            }
        }
    }
    return best_move;
}

WordXOConsoleUI::WordXOConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordXOConsoleUI::setup_players() {
    auto make_p = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        auto type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        if (type == bgf::PlayerType::AI)     return std::make_shared<WordMinimaxPlayer>(name, sym);
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return {make_p("Player 1", 'A'), make_p("Player 2", 'B')};
}

std::optional<bgf::Move<char>> WordXOConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    char ch;
    std::cout << "\n" << player.get_name() << " row col letter: ";
    std::cin >> r >> c >> ch;
    return bgf::Move<char>(r, c, std::toupper(ch));
}
