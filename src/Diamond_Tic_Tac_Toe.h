#pragma once
#include "BoardGame_Framework.h"


class Diamond_Tic_Tac_ToeBoard : public bgf::Board<char> {
protected:
    static constexpr char BLANK = ' ';

public:
    Diamond_Tic_Tac_ToeBoard();

    bool update_board(const bgf::Move<char> &move) override;

    bool undo_move(const bgf::Move<char> &move) override;

    bool in_bounds(int x, int y) const;

    bool is_win(const bgf::Player<char> &player) const override;

    bool is_draw(const bgf::Player<char> &player) const override;

    std::vector<std::vector<char> > get_display_matrix() const override;

    std::unique_ptr<bgf::Board<char> > clone() const override;

    std::vector<bgf::Move<char> > get_valid_moves(char symbol) const override;
};

class Diamond_Tic_Tac_ToeConsoleUI : public bgf::ConsoleUI<char> {
public:
    Diamond_Tic_Tac_ToeConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char> >, 2> setup_players() override;

    std::optional<bgf::Move<char> > get_human_move(const bgf::Player<char> &player) override;
};
