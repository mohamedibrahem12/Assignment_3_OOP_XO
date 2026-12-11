#pragma once

#include "BoardGame_Framework.h"

using namespace bgf;

class FourInRowBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    FourInRowBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;

    bool has_four(char symbol) const;
};

class FourInRowConsoleUI : public ConsoleUI<char> {
private:
    std::shared_ptr<Player<char>> make_player(const std::string& name,
                                              char symbol, PlayerType type);

public:
    FourInRowConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};

class FourInRowMinimaxPlayer : public Player<char> {
private:
    static constexpr int DEPTH = 4;

    char opponent_symbol() const;
    int  minimax(FourInRowBoard& board, char turn, int depth);

public:
    FourInRowMinimaxPlayer(std::string name, char symbol);

    std::optional<Move<char>> choose_move() override;
};
