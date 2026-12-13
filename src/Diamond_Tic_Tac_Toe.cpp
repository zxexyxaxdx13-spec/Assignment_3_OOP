#include "Diamond_Tic_Tac_Toe.h"

#include "Infinity_Tic_Tac_Toe.h"

Diamond_Tic_Tac_Toe::Diamond_Tic_Tac_Toe() : bgf::Board<char>(7, 7, BLANK) {
}

bool Diamond_Tic_Tac_Toe::in_bounds(int x, int y) const {
    bool x_in_bounds = (x >= 0 && x < 7);
    bool y_in_bounds = (y >= 0 && y < 7);
    bool middle_x = (y <= -abs(2 * x - 6) + 7);
    bool middle_y = (x <= abs(2 * y - 6) + 7);
    return x_in_bounds && y_in_bounds && middle_x && middle_y;
};

bool Diamond_Tic_Tac_Toe::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
};

bool Diamond_Tic_Tac_Toe::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Diamond_Tic_Tac_Toe::is_win(const bgf::Player<char> &player) const {
}

bool Diamond_Tic_Tac_Toe::is_draw(const bgf::Player<char> &player) const {
    return n_moves == 32 && !is_win(player);
}

std::unique_ptr<bgf::Board<char> > Diamond_Tic_Tac_Toe::clone() const {
}
