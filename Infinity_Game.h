#pragma once

#include <deque>
#include "BoardGame_Framework.h"

using namespace bgf;

class InfinityBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int MAX_MARKS = 6;


    std::deque<std::pair<int, int>> history;

public:
    InfinityBoard();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;

    std::vector<std::vector<char>> get_display_matrix() const override;

    bool has_three(char symbol) const;
};


class InfinityConsoleUI : public ConsoleUI<char> {
private:
    std::shared_ptr<Player<char>> make_player(const std::string& name,
                                              char symbol, PlayerType type);

public:
    InfinityConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};


class InfinityMinimaxPlayer : public Player<char> {
private:
    static constexpr int DEPTH = 6;

    char opponent_symbol() const;
    int  minimax(const InfinityBoard& board, char turn, int depth);

public:
    InfinityMinimaxPlayer(std::string name, char symbol);

    std::optional<Move<char>> choose_move() override;
};
