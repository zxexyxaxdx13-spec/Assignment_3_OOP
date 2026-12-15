#pragma once
#include "BoardGame_Framework.h"

class Numerical_Tic_Tac_ToeBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::array<bool, 10> used{};

public:
    Numerical_Tic_Tac_ToeBoard();

    bool update_board(const bgf::Move<char> &move) override;

    bool undo_move(const bgf::Move<char> &move) override;

    bool is_win(const bgf::Player<char> &player) const override;

    bool is_draw(const bgf::Player<char> &player) const override;

    std::unique_ptr<bgf::Board<char> > clone() const override;

    std::vector<bgf::Move<char> > get_valid_moves(char symbol) const override;
};

class Numerical_Tic_Tac_ToeConsoleUI : public bgf::ConsoleUI<char> {
public:
    Numerical_Tic_Tac_ToeConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char> >, 2> setup_players() override;

    std::optional<bgf::Move<char> > get_human_move(const bgf::Player<char> &player) override;
};
