#include "Numerical_Tic_Tac_Toe.h"

Numerical_Tic_Tac_ToeBoard::Numerical_Tic_Tac_ToeBoard() : bgf::Board<char>(3, 3, BLANK) {
}

bool Numerical_Tic_Tac_ToeBoard::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != BLANK || sym < '1' || sym > '9') {
        return false;
    }
    int val = sym - '0';
    if (used[val] || (val % 2 == 1) != (n_moves % 2 == 0)) {
        return false;
    }
    board[x][y] = sym;
    used[val] = true;
    ++n_moves;
    return true;
}

bool Numerical_Tic_Tac_ToeBoard::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    used[board[x][y] - '0'] = false;
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Numerical_Tic_Tac_ToeBoard::is_win(const bgf::Player<char> &player) const {
    auto line_is_15 = [](char a, char b, char c) {
        return a != BLANK && b != BLANK && c != BLANK &&
               ((a - '0') + (b - '0') + (c - '0') == 15);
    };
    for (int i = 0; i < 3; ++i) {
        if (line_is_15(board[i][0], board[i][1], board[i][2]) ||
            line_is_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }
    return line_is_15(board[0][0], board[1][1], board[2][2]) ||
           line_is_15(board[0][2], board[1][1], board[2][0]);
}

bool Numerical_Tic_Tac_ToeBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char> > Numerical_Tic_Tac_ToeBoard::clone() const {
    return std::make_unique<Numerical_Tic_Tac_ToeBoard>(*this);
}

std::vector<bgf::Move<char> > Numerical_Tic_Tac_ToeBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;
    moves.reserve((9 - n_moves) * 5);
    int start = ((symbol - '0') % 2 == 1) ? 1 : 2;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (int num = start; num <= 9; num += 2) {
                    if (!used[num]) {
                        moves.emplace_back(i, j, static_cast<char>('0' + num));
                    }
                }
            }
        }
    }
    return moves;
}

Numerical_Tic_Tac_ToeConsoleUI::Numerical_Tic_Tac_ToeConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> Numerical_Tic_Tac_ToeConsoleUI::setup_players() {
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char> > {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::AI) {
            std::cout << "Smart AI is not available for this game; using Random Computer instead.\n";
            return std::make_shared<bgf::RandomPlayer<char> >(name, symbol);
        }
        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char> >(name, symbol);
        }
        return std::make_shared<bgf::Player<char> >(name, symbol, bgf::PlayerType::HUMAN);
    };
    return {
        create_player("Player 1 (Odds)", '1'),
        create_player("Player 2 (Evens)", '2')
    };
}

std::optional<bgf::Move<char> > Numerical_Tic_Tac_ToeConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int x, y, num;
    bool want_even = ((player.get_symbol() - '0') % 2 == 0);

    std::cout << "\n" << player.get_name()
            << ", enter x y (0 to 2) and "
            << (want_even ? "an even number {2,4,6,8}: " : "an odd number {1,3,5,7,9}: ");

    while (true) {
        if (!(std::cin >> x >> y >> num)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Enter x y num: ";
            continue;
        }
        if (x < 0 || x > 2 || y < 0 || y > 2) {
            std::cout << "x and y must be 0 to 2. Enter x y num: ";
            continue;
        }
        if (num < 1 || num > 9 || ((num % 2 == 0) != want_even)) {
            std::cout << (want_even
                              ? "Need an even number {2,4,6,8}. "
                              : "Need an odd number {1,3,5,7,9}. ")
                    << "Enter x y num: ";
            continue;
        }
        break;
    }

    return bgf::Move<char>(x, y, static_cast<char>('0' + num));
}
