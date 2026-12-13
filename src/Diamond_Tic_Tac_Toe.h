#pragma once
#include "BoardGame_Framework.h"


class Diamond_Tic_Tac_Toe: public bgf::Board<char> {
    static constexpr char BLANK = ' ';
    Diamond_Tic_Tac_Toe();
    bool in_bounds(int x, int y) const;
    bool update_board(const bgf::Move<char> &move);
    bool undo_move(const bgf::Move<char> &move);
    bool is_win(const bgf::Player<char> &player) const;
    bool is_draw(const bgf::Player<char> &player) const;
    std::unique_ptr<bgf::Board<char> > clone() const;
    std::vector<bgf::Move<char> > get_valid_moves(char symbol) const;

};
