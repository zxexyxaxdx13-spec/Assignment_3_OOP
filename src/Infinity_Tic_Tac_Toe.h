#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <queue>
#include <unordered_set>

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char REMOVED_X = 'x';
    static constexpr char REMOVED_O = 'o';
    std::queue<bgf::Move<char>> moves;
public:
    InfinityBoard();
    int getNMoves() const{return n_moves;}
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class InfinityMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;
    int search(const bgf::Board<char>& board,int cur_depth,int cur_alpha,int cur_beta,bool maximizing,std::unordered_set<std::string>& visited_states,int max_depth)const;
    void eval_line(char a, char b_cell, char c,int& score)const;
    int score_leaf(const bgf::Board<char>& b)const;

public:
    InfinityMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class InfinityConsoleUI : public bgf::ConsoleUI<char> {
public:
    InfinityConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};