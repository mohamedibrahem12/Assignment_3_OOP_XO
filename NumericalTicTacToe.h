#ifndef CODE_NUMERICALTICTACTOE_H
#define CODE_NUMERICALTICTACTOE_H


#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std ;

class NumericalBoard : public bgf::Board<int> {
private:
    bool odd_turn = true;

    bool has_winning_line() const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;

    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    unique_ptr<bgf::Board<int>> clone() const override;

    vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    array<shared_ptr<bgf::Player<int>>, 2> setup_players() override;

    optional<bgf::Move<int>> get_human_move(
        const bgf::Player<int>& player) override;
};




#endif //CODE_NUMERICALTICTACTOE_H