
#pragma once

#include "BoardGame_Framework.h"

using namespace bgf;
using namespace std;

// ==================== MisereBoard ====================

class MisereBoard : public Board<char> {

private:
    static constexpr char BLANK = ' ';

    bool has_line(char symbol) const;

public:
    MisereBoard();

    bool has_line_for(char symbol) const;

    bool is_full() const;

    bool update_board(const Move<char>& move) override;

    bool undo_move(const Move<char>& move) override;

    bool is_win(const Player<char>& player) const override;

    bool is_lose(const Player<char>& player) const override;

    bool is_draw(const Player<char>& player) const override;

    unique_ptr<Board<char>> clone() const override;

    vector<Move<char>> get_valid_moves(char symbol) const override;
};


// ==================== MisereConsoleUI ====================

class MisereConsoleUI : public ConsoleUI<char> {

private:
    shared_ptr<Player<char>> make_player(
        const string& name,
        char symbol,
        PlayerType type
    );

public:
    MisereConsoleUI();

    void display_board_matrix(
        const vector<vector<char>>& matrix
    ) const override;

    array<shared_ptr<Player<char>>, 2> setup_players() override;

    optional<Move<char>> get_human_move(
        const Player<char>& player
    ) override;
};


// ==================== MisereMinimaxPlayer ====================

class MisereMinimaxPlayer : public Player<char> {

private:
    char opponent_symbol() const;

    int minimax(MisereBoard& board, char turn);

public:
    MisereMinimaxPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};
