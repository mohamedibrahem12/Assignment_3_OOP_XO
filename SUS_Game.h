#pragma once

#include "BoardGame_Framework.h"

using namespace bgf;

// ============================================================
//  SUSBoard : the rules of the game
//  Player 1 always places 'S', Player 2 always places 'U'.
//  Each move scores a point for every S-U-S it creates.
//  Game ends when the board is full; most points wins.
// ============================================================
class SUSBoard : public Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_s = 0;   // points of the player who plays 'S'
    int score_u = 0;   // points of the player who plays 'U'

    int  count_sus_at(int x, int y) const;  // how many S-U-S contain cell (x,y)
    int& score_of(char symbol);             // score_s or score_u

public:
    SUSBoard();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;

    int  get_score(char symbol) const;
    bool is_full() const;
};

// ============================================================
//  SUSConsoleUI : console input / output
// ============================================================
class SUSConsoleUI : public ConsoleUI<char> {
private:
    std::shared_ptr<Player<char>> make_player(const std::string& name,
                                              char symbol, PlayerType type);

public:
    SUSConsoleUI();

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;   // <-- ضيف السطر ده

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};

// ============================================================
//  SUSMinimaxPlayer : smart AI (tries every move, picks the best score difference)
// ============================================================
class SUSMinimaxPlayer : public Player<char> {
private:
    char opponent_symbol() const;
    int  minimax(SUSBoard& board, char turn);

public:
    SUSMinimaxPlayer(std::string name, char symbol);

    std::optional<Move<char>> choose_move() override;
};
