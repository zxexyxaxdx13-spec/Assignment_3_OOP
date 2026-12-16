#include "Word_Tic_Tac_Toe.h"
#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>

using namespace bgf;
using namespace std;

// ============================================================================
// WordBoard Implementation
// ============================================================================

WordBoard::WordBoard() : Board<char>(3, 3, ' ') {
    load_dictionary();
}

void WordBoard::load_dictionary() {
    const vector<string> paths = {"dic.txt", "../dic.txt", "src/dic.txt", "../src/dic.txt"};
    ifstream file;

    for (const auto& path : paths) {
        file.open(path);
        if (file.is_open()) break;
    }

    if (!file.is_open()) {
        cerr << "Warning: Could not open dic.txt!\n";
        return;
    }

    string word;
    while (file >> word) {
        for (char& c : word) {
            c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
        }
        if (word.size() == 3) {
            dict.insert(word);
        }
    }
    file.close();
}

bool WordBoard::is_valid_word(const string& word) const {
    if (word.find(' ') != string::npos) return false;
    return dict.find(word) != dict.end();
}

bool WordBoard::has_any_valid_word() const {
    for (int r = 0; r < 3; ++r) {
        if (is_valid_word({board[r][0], board[r][1], board[r][2]})) return true;
    }
    for (int c = 0; c < 3; ++c) {
        if (is_valid_word({board[0][c], board[1][c], board[2][c]})) return true;
    }
    if (is_valid_word({board[0][0], board[1][1], board[2][2]})) return true;
    if (is_valid_word({board[0][2], board[1][1], board[2][0]})) return true;

    return false;
}

bool WordBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ' || !isalpha(static_cast<unsigned char>(letter))) {
        return false;
    }

    board[x][y] = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    n_moves++;
    return true;
}

bool WordBoard::is_win(const Player<char>& player) const {
    return has_any_valid_word();
}

bool WordBoard::is_draw(const Player<char>& player) const {
    return (n_moves == 9) && !has_any_valid_word();
}

vector<Move<char>> WordBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    if (n_moves >= 9) return moves;

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] == ' ') {
                for (char ch = 'A'; ch <= 'Z'; ++ch) {
                    moves.push_back(Move<char>(r, c, ch));
                }
            }
        }
    }
    return moves;
}

bool WordBoard::would_win(int x, int y, char letter) const {
    if (!in_bounds(x, y) || board[x][y] != ' ') return false;
    WordBoard temp = *this;
    temp.board[x][y] = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    return temp.has_any_valid_word();
}

// ============================================================================
// WordUI Implementation
// ============================================================================

WordUI::WordUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> WordUI::setup_players() {
    string name1 = prompt_player_name("Player 1");
    PlayerType type1 = prompt_player_type("Player 1");

    string name2 = prompt_player_name("Player 2");
    PlayerType type2 = prompt_player_type("Player 2");

    shared_ptr<Player<char>> p1;
    if (type1 == PlayerType::HUMAN)
        p1 = make_shared<Player<char>>(name1, '1', PlayerType::HUMAN);
    else if (type1 == PlayerType::RANDOM)
        p1 = make_shared<RandomPlayer<char>>(name1, '1');
    else
        p1 = make_shared<WordSmartPlayer>(name1, '1');

    shared_ptr<Player<char>> p2;
    if (type2 == PlayerType::HUMAN)
        p2 = make_shared<Player<char>>(name2, '2', PlayerType::HUMAN);
    else if (type2 == PlayerType::RANDOM)
        p2 = make_shared<RandomPlayer<char>>(name2, '2');
    else
        p2 = make_shared<WordSmartPlayer>(name2, '2');

    return {p1, p2};
}

optional<Move<char>> WordUI::get_human_move(const Player<char>& player) {
    int x, y;
    char letter;
    cout << player.get_name() << ", enter row (0-2), column (0-2), and a letter (A-Z): ";

    if (!(cin >> x >> y >> letter)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(x, y, letter);
}

// ============================================================================
// WordSmartPlayer Implementation
// ============================================================================

WordSmartPlayer::WordSmartPlayer(const string& name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

optional<Move<char>> WordSmartPlayer::choose_move() {
    const auto* wb = dynamic_cast<const WordBoard*>(this->get_board_ptr());
    if (!wb) return nullopt;

    auto moves = wb->get_valid_moves(symbol);
    if (moves.empty()) return nullopt;

    for (const auto& m : moves) {
        if (wb->would_win(m.get_x(), m.get_y(), m.get_symbol())) {
            return m;
        }
    }

    return moves[rand() % moves.size()];
}