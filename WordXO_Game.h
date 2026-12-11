#pragma once
#include "BoardGame_Framework.h"
#include <string>
#include <unordered_set>
#include <vector>

class WordXOBoard : public bgf::Board<char> {
private:
    std::unordered_set<std::string> words;
    bool check_word(std::string s) const;

public:
    explicit WordXOBoard(const std::string& dict_file = "dic.txt");
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char sym) const override;
};

class WordMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& board, int depth, bool is_max);

public:
    WordMinimaxPlayer(std::string name, char sym);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordXOConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordXOConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
