#include "Pyramid_Tic_Tac_Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

PyramidBoard::PyramidBoard() : bgf::Board<char>(3, 5, BLANK) {
   board[0][0] = OUT;
    board[0][1] = OUT;
    board[0][3] = OUT;
    board[0][4] = OUT;
    board[1][0] = OUT;
    board[1][4] = OUT;
}

bool PyramidBoard::update_board(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool PyramidBoard::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char> &player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[2][0+i] == s && board[2][1+i] == s && board[2][2+i] == s) ) {
            return true;
        }
    }
    if ((board[1][1] == board[1][2] == board[1][3] == s) ||
        (board[0][2] == s && board[1][2] == s && board[2][2] == s) ) {
        return true;
    }

    return (board[0][2] == s && board[1][3] == s && board[2][4] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool PyramidBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char> > PyramidBoard::clone() const {
    return std::make_unique<PyramidBoard>(*this);
}

std::vector<bgf::Move<char> > PyramidBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==================== XOMinimaxPlayer ====================

PyramidMinimaxPlayer::PyramidMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char PyramidMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int PyramidMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto &move: sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto &move: sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char> > PyramidMinimaxPlayer::choose_move() {
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char> > sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char> > candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char> > best_move = std::nullopt;

    for (const auto &move: candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== XOConsoleUI ====================

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> PyramidConsoleUI::setup_players() {
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char> > {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type_(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char> >(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<PyramidMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char> >(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

bgf::PlayerType PyramidConsoleUI::prompt_player_type_(const std::string &label) {
    std::cout << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random Computer\n";
    int choice = 1;
    while (!(std::cin >> choice) || choice < 1 || choice > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1, 2, or 3: ";
    }
    if (choice == 2) return bgf::PlayerType::RANDOM;
    return bgf::PlayerType::HUMAN;
}

std::optional<bgf::Move<char> > PyramidConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter x  (0 to 2) and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (y<0 || y>4) {
            std::cout << "Invalid Y input. Please enter number between 0 and 4: ";
        }else
        std::cout << "Invalid X input. Please enter number between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
