#include "Tic_tac_toe_4x4.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== XOBoard ====================

T4Board::T4Board() : bgf::Board<char>(4, 4, BLANK) {
   for (int i = 0; i < 4; i+=3) {
       for (int j = 0; j < 4; j++) {
           board[i][j] = ((i+j)%2==0)? O : X;
           if (board[i][j] == X) {
               x_Parts.emplace_back(i,j);
           }else o_Parts.emplace_back(i,j);
       }
   }
}

bool T4Board::update_board(const bgf::Move<char> &move) {
    std::optional<int> x1o = move.get_from_x();
    std::optional<int> y1o = move.get_from_y();
    int x1 = x1o.value();
    int y1 = y1o.value();
    int x2 = move.get_x();
    int y2 = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x1, y1) || board[x1][y1] != sym) {
        return false;
    }
    if (!in_bounds(x2, y2) || board[x2][y2] != BLANK) {
        return false;
    }
    if (((x1+1 == x2) && (y1 == y2)) ||
        ((x1-1 == x2) && (y1 == y2)) ||
        ((x1 == x2) && (y1+1 == y2)) ||
        ((x1 == x2) && (y1-1 == y2))) {
        board[x2][y2] = sym;
        board[x1][y1] = BLANK;
        ++n_moves;
        return true;
    }
    return false;

}

bool T4Board::undo_move(const bgf::Move<char> &move) {
    std::optional<int> x1o = move.get_from_x();
    std::optional<int> y1o = move.get_from_y();
    if (!x1o || !y1o) return false;
    int x1 = x1o.value();
    int y1 = y1o.value();
    int x2 = move.get_x();
    int y2 = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x2, y2) || board[x2][y2] == sym) {
        return false;
    }
    if (!in_bounds(x1, y1) || board[x1][y1] != BLANK) {

    }

    board[x1][y1] = sym;
    board[x2][y2] = BLANK;
    --n_moves;
    return true;
}

bool T4Board::is_win(const bgf::Player<char> &player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 2; ++j) {
            if ((board[i][0+j] == s && board[i][1+j] == s && board[i][2+j] == s) ||
                (board[0+j][i] == s && board[1+j][i] == s && board[2+j][i] == s)) {
                return true;
            }
        }
    }
    for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < 2; ++j) {
            if ((board[0+i][0+j] == s && board[1+i][1+j] == s && board[2+i][2+j] == s) ||
                (board[0+i][2+j] == s && board[1+i][1+j] == s && board[2+i][0+j] == s)) {
                    return true;
                }
        }
    }
    return false;
}

bool T4Board::is_draw(const bgf::Player<char> &player) const {
    std::vector<bgf::Move<char> > moves;
    return !moves.empty();
}

std::unique_ptr<bgf::Board<char> > T4Board::clone() const {
    return std::make_unique<T4Board>(*this);
}

std::vector<bgf::Move<char> > T4Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == symbol) {
                for (int k = -1; k < 2; k+=2) {

                    if (in_bounds(i+k,j) && board[i+k][j] == BLANK) {
                        moves.emplace_back(i+k, j, symbol,i,j);
                    }
                    if (in_bounds(i,j+k) && board[i][j+k] == BLANK) {
                        moves.emplace_back(i, j+k, symbol,i,j);
                    }
                }
            }
        }
    }
    return moves;
}

// ==================== XOMinimaxPlayer ====================

T4MinimaxPlayer::T4MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char T4MinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int T4MinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing) const {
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

std::optional<bgf::Move<char> > T4MinimaxPlayer::choose_move() {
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

T4ConsoleUI::T4ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> T4ConsoleUI::setup_players() {
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char> > {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type_(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char> >(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<T4MinimaxPlayer>(name, symbol);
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

bgf::PlayerType T4ConsoleUI::prompt_player_type_(const std::string &label) {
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

std::optional<bgf::Move<char> > T4ConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int x1, y1, x2, y2;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter x and y (0 to 4) for the origin place: ";

    while (!(std::cin >> x1 >> y1) || x1 < 0 || x1 > 4 || y1 < 0 || y1 > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }
    std::cout << "\n" <<" enter x and y (0 to 4) for the play place: ";

    while (!(std::cin >> x2 >> y2) || x2 < 0 || x2 > 4 || y2 < 0 || y2 > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x2, y2, player.get_symbol(),x1,y1);
}
