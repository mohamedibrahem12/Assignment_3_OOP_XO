
#ifndef GAMES_5_6_DIAMOND_GAME_H
#define GAMES_5_6_DIAMOND_GAME_H


#pragma once

#include "BoardGame_Framework.h"

using namespace bgf;
using namespace std ;

// ==================== DiamondBoard ====================

class DiamondBoard : public Board<char> {

private:
    static constexpr char BLANK = ' ';

    bool is_valid_cell(int row, int col) const;

    bool has_line(char symbol, int length, int dx, int dy) const;

    bool has_winning_pattern(char symbol) const;

public:
    DiamondBoard();

    bool is_full() const;

    bool update_board(const Move<char>& move) override;

    bool undo_move(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;

    bool is_lose(const Player<char>& player) const override;

    bool is_draw(const Player<char>& player) const override;

    unique_ptr<Board<char>> clone() const override;

    vector<Move<char>> get_valid_moves(char symbol) const override;

    vector<vector<char>> get_display_matrix() const override;
};


// ==================== DiamondConsoleUI ====================

class DiamondConsoleUI : public ConsoleUI<char> {

private:
    shared_ptr<Player<char>> make_player(
        const string& name,
        char symbol,
        PlayerType type
    );

public:
    DiamondConsoleUI();

    void display_board_matrix(
        const vector<vector<char>>& matrix
    ) const override;

    array<shared_ptr<Player<char>>, 2> setup_players() override;

    optional<Move<char>> get_human_move(
        const Player<char>& player
    ) override;
};


// ==================== DiamondSmartPlayer ====================

class DiamondSmartPlayer : public Player<char> {

private:
    char opponent_symbol() const;

public:
    DiamondSmartPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};


#endif //GAMES_5_6_DIAMOND_GAME_H