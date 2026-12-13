#include "Infinity_Tic_Tac_Toe.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <string>

// ==================== XOBoard ====================

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    moves.push(move);
    ++n_moves;
    if (n_moves==6) {
        auto oldMove = moves.front();
        board[oldMove.get_x()][oldMove.get_y()] = (oldMove.get_symbol()=='X'?REMOVED_X:REMOVED_O);
    }
    if (n_moves>6) {
        auto oldMove = moves.front();
        board[oldMove.get_x()][oldMove.get_y()] = BLANK;
        moves.pop();
        oldMove = moves.front();
        board[oldMove.get_x()][oldMove.get_y()] = (oldMove.get_symbol()=='X'?REMOVED_X:REMOVED_O);
    }
    return true;
}

bool InfinityBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - (n_moves>=6?6:n_moves));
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

InfinityMinimaxPlayer::InfinityMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char InfinityMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}
void InfinityMinimaxPlayer::eval_line(char a, char b_cell, char c,int& score)const {
    const char me = this->symbol;
    const char opp = opponent_symbol();
    int my_cnt = (a == me) + (b_cell == me) + (c == me);
    int opp_cnt = (a == opp) + (b_cell == opp) + (c == opp);
    if (my_cnt > 0 && opp_cnt == 0) {
        score += (my_cnt == 2) ? 10 : 2;
    } else if (opp_cnt > 0 && my_cnt == 0) {
        score -= (opp_cnt == 2) ? 10 : 2;
    }
}

int InfinityMinimaxPlayer::score_leaf(const bgf::Board<char>& b)const{
    int score = 0;
    const auto& g = b.get_board_matrix();

    for (int i = 0; i < 3; ++i) {
        eval_line(g[i][0], g[i][1], g[i][2],score);
        eval_line(g[0][i], g[1][i], g[2][i],score);
    }
    eval_line(g[0][0], g[1][1], g[2][2],score);
    eval_line(g[0][2], g[1][1], g[2][0],score);
    return score;
};

 int InfinityMinimaxPlayer::search(const bgf::Board<char>& board,int cur_depth,int cur_alpha,int cur_beta,bool maximizing,std::unordered_set<std::string>& visited_states,const int max_depth)const{
        bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
        bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

        if (board.is_win(self_probe)) return 100 - cur_depth;
        if (board.is_win(opp_probe)) return cur_depth - 100;
        if (cur_depth >= max_depth) return score_leaf(board);

        const auto& grid = board.get_board_matrix();
        std::string state_key;
        state_key.reserve(static_cast<size_t>(board.get_rows() * board.get_columns()) + 8);
        for (int r = 0; r < board.get_rows(); ++r) {
            for (int c = 0; c < board.get_columns(); ++c) {
                state_key.push_back(grid[r][c]);
            }
        }
        state_key.push_back('|');
        state_key += std::to_string(board.get_n_moves());
        state_key.push_back('|');
        state_key.push_back(maximizing ? this->symbol : opponent_symbol());

        if (visited_states.count(state_key)) {
            return 0;
        }
        visited_states.insert(state_key);

        int best_score = 0;

        if (maximizing) {
            best_score = std::numeric_limits<int>::min();
            auto moves = board.get_valid_moves(this->symbol);
            if (moves.empty()) {
                visited_states.erase(state_key);
                return 0;
            }

            for (const auto& move : moves) {
                std::unique_ptr<bgf::Board<char>> next_board = board.clone();
                if (!next_board || !next_board->update_board(move)) continue;

                int score = search( *next_board, cur_depth + 1, cur_alpha, cur_beta, false,visited_states,max_depth);
                best_score = std::max(best_score, score);
                cur_alpha = std::max(cur_alpha, best_score);
                if (cur_beta <= cur_alpha) break;
            }
        } else {
            best_score = std::numeric_limits<int>::max();
            auto moves = board.get_valid_moves(opponent_symbol());
            if (moves.empty()) {
                visited_states.erase(state_key);
                return 0;
            }

            for (const auto& move : moves) {
                std::unique_ptr<bgf::Board<char>> next_board = board.clone();
                if (!next_board || !next_board->update_board(move)) continue;

                int score = search(*next_board, cur_depth + 1, cur_alpha, cur_beta, true,visited_states,max_depth);
                best_score = std::min(best_score, score);
                cur_beta = std::min(cur_beta, best_score);
                if (cur_beta <= cur_alpha) break;
            }
        }

        visited_states.erase(state_key);
        return best_score;
    }

int InfinityMinimaxPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool is_maximizing) const {
     int n_moves = sim_board.get_n_moves();
    const int max_depth = (n_moves%3 == 0?1:3);
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();
    std::unordered_set<std::string> visited_states;
    return search(sim_board, depth, alpha, beta, is_maximizing,visited_states,max_depth);
}
std::optional<bgf::Move<char>> InfinityMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();

    if (!board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        std::unique_ptr<bgf::Board<char>> next_board = board->clone();
        if (!next_board || !next_board->update_board(move)) continue;

        int score = minimax(*next_board, 1, false);

        if (score > best_score || !best_move.has_value()) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
// ==================== XOConsoleUI ====================

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<InfinityMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}