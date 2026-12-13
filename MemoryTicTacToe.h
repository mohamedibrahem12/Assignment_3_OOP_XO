
#ifndef CODE_MEMORYTICTACTOE_H
#define CODE_MEMORYTICTACTOE_H

#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
#include <string>

using namespace std;


// ================= Memory Board =================

class MemoryBoard : public bgf::Board<char> {
private:
    bool has_winning_line() const;

public:
    MemoryBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    unique_ptr<bgf::Board<char>> clone() const override;

    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    vector<vector<char>> get_display_matrix() const override;
};


// ================= Memory Console UI =================

class MemoryConsoleUI : public bgf::ConsoleUI<char> {
private:
    shared_ptr<bgf::Player<char>> make_player(
        string name,
        char symbol,
        bgf::PlayerType type
    );

public:
    MemoryConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;

    void display_board_matrix(
        const vector<vector<char>>& matrix
    );
};


// ================= Memory Minimax Player =================

class MemoryMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;

    int minimax(MemoryBoard& board, char turn);

public:
    MemoryMinimaxPlayer(string name, char symbol);

    optional<bgf::Move<char>> choose_move() override;
};

#endif
