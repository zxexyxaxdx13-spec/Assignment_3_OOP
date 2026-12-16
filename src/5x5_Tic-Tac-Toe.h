#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class FivebyFiveBoard : public bgf::Board<char> {
private:
    int cnt_three_in_a_row(char symbol) const;

public:
    FivebyFiveBoard();
int evaluate_cell(int x, int y, char sym) const;
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class FivebyFiveSmartPlayer : public bgf::Player<char> {
public:
    FivebyFiveSmartPlayer(const std::string& name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FivebyFiveUI : public bgf::ConsoleUI<char> {
public:
    FivebyFiveUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};