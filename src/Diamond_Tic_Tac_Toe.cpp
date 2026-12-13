#include "Diamond_Tic_Tac_Toe.h"


// ==================== Diamond_Tic_Tac_ToeBoard ====================

Diamond_Tic_Tac_ToeBoard::Diamond_Tic_Tac_ToeBoard() : bgf::Board<char>(7, 7, BLANK) {
}

bool Diamond_Tic_Tac_ToeBoard::update_board(const bgf::Move<char> &move) {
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

bool Diamond_Tic_Tac_ToeBoard::undo_move(const bgf::Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Diamond_Tic_Tac_ToeBoard::in_bounds(int x, int y) const {
    bool x_in_bounds = (x >= 0 && x < 7);
    bool y_in_bounds = (y >= 0 && y < 7);
    bool distance = abs(x - 3) + abs(y - 3) <= 3;
    return x_in_bounds && y_in_bounds && distance;
};

bool Diamond_Tic_Tac_ToeBoard::is_win(const bgf::Player<char> &player) const {
    char sym = player.get_symbol();

    // 4  directions:           horizontal, vertical, main diagonal, anti-diagonal
    constexpr int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    bool has_three[4] = {false, false, false, false};
    bool has_four[4] = {false, false, false, false};

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!in_bounds(r, c) || board[r][c] != sym) {
                continue;
            }

            for (int d = 0; d < 4; ++d) {
                int dr = dirs[d][0];
                int dc = dirs[d][1];
                int count = 0;

                int nr = r;
                int nc = c;
                while (in_bounds(nr, nc) && board[nr][nc] == sym) {
                    ++count;
                    nr += dr;
                    nc += dc;
                }

                if (count >= 3) has_three[d] = true;
                if (count >= 4) has_four[d] = true;
            }
        }
    }

    for (int d3 = 0; d3 < 4; ++d3) {
        for (int d4 = 0; d4 < 4; ++d4) {
            if (d3 != d4 && has_three[d3] && has_four[d4]) {
                return true;
            }
        }
    }

    return false;
}

bool Diamond_Tic_Tac_ToeBoard::is_draw(const bgf::Player<char> &player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char> > Diamond_Tic_Tac_ToeBoard::clone() const {
    return std::make_unique<Diamond_Tic_Tac_ToeBoard>(*this);
}

std::vector<bgf::Move<char> > Diamond_Tic_Tac_ToeBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char> > moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK && in_bounds(i, j)) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char> > Diamond_Tic_Tac_ToeBoard::get_display_matrix() const {
    std::vector<std::vector<char> > display_matrix(7, std::vector<char>(7, BLANK));
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (!in_bounds(i, j)) {
                display_matrix[i][j] = '#';
            }
        }
    }
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != BLANK) {
                display_matrix[i][j] = board[i][j];
            }
        }
    }
    return display_matrix;
}

// ==================== Diamond_Tic_Tac_ToeMinimaxPlayer ====================
Diamond_Tic_Tac_ToeMinimaxPlayer::Diamond_Tic_Tac_ToeMinimaxPlayer(std::string name, char symbol) : bgf::Player<char>(
    std::move(name), symbol, bgf::PlayerType::AI) {
}

char Diamond_Tic_Tac_ToeMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int Diamond_Tic_Tac_ToeMinimaxPlayer::minimax(bgf::Board<char> &sim_board, int depth, bool is_maximizing,
                                              int alpha, int beta) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 25 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 25;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= 3) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto &move: sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false, alpha, beta));
            sim_board.undo_move(move);

            alpha = std::max(alpha, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    } else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto &move: sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true, alpha, beta));
            sim_board.undo_move(move);

            beta = std::min(beta, best_score);
            if (beta <= alpha) break;
        }
        return best_score;
    }
}

std::optional<bgf::Move<char> > Diamond_Tic_Tac_ToeMinimaxPlayer::choose_move() {
    const bgf::Board<char> *board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char> > sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char> > candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    std::optional<bgf::Move<char> > best_move = std::nullopt;

    for (const auto &move: candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false, alpha, beta);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
            alpha = std::max(alpha, best_score);
        }
    }

    return best_move;
}

// ==================== Diamond_Tic_Tac_ToeConsoleUI ====================
Diamond_Tic_Tac_ToeConsoleUI::Diamond_Tic_Tac_ToeConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char> >, 2> Diamond_Tic_Tac_ToeConsoleUI::setup_players() {
    auto create_player = [this](const std::string &label, char symbol) -> std::shared_ptr<bgf::Player<char> > {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char> >(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<Diamond_Tic_Tac_ToeMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char> > Diamond_Tic_Tac_ToeConsoleUI::get_human_move(const bgf::Player<char> &player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
            << "), enter x and y (0 to 6): "
            << " '#' means the cell is out of bounds.";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
