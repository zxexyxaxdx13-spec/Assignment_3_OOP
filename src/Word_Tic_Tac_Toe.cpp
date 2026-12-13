#include "Word_Tic_Tac_Toe.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

using namespace bgf;
using namespace std;

// ============================================================================
// WordBoard Implementation
// ============================================================================

// Initialize a 3x3 board with blank spaces and load valid 3-letter words
WordBoard::WordBoard() : Board<char>(3, 3, ' ') {
    load_dictionary();
}

// Load dictionary words from dic.txt into an unordered_set for O(1) lookup
void WordBoard::load_dictionary() {
    // Check common relative paths depending on where the executable runs (root vs build/)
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
        // Normalize all characters to uppercase
        for (char& c : word) {
            c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
        }
        if (word.size() == 3) {
            dict.insert(word);
        }
    }
    file.close();
}

// Check if a 3-character string is complete (no spaces) and exists in the dictionary
bool WordBoard::is_valid_word(const string& word) const {
    if (word.find(' ') != string::npos) return false;
    return dict.find(word) != dict.end();
}

// Scan all 3 rows, 3 columns, and 2 diagonals for any valid 3-letter word
bool WordBoard::has_any_valid_word() const {
    // 1. Check horizontal rows (left-to-right)
    for (int r = 0; r < 3; ++r) {
        string row_word = {board[r][0], board[r][1], board[r][2]};
        if (is_valid_word(row_word)) return true;
    }

    // 2. Check vertical columns (top-to-bottom)
    for (int c = 0; c < 3; ++c) {
        string col_word = {board[0][c], board[1][c], board[2][c]};
        if (is_valid_word(col_word)) return true;
    }

    // 3. Check main diagonal (top-left to bottom-right)
    string diag1 = {board[0][0], board[1][1], board[2][2]};
    if (is_valid_word(diag1)) return true;

    // 4. Check anti-diagonal (top-right to bottom-left)
    string diag2 = {board[0][2], board[1][1], board[2][0]};
    if (is_valid_word(diag2)) return true;

    return false;
}

// Validate coordinates, cell availability, and alphabetic character before placing
bool WordBoard::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = move.get_symbol();

    // Reject move if out of bounds, occupied, or symbol is not an English letter
    if (!in_bounds(x, y) || board[x][y] != ' ' || !isalpha(static_cast<unsigned char>(letter))) {
        return false;
    }

    board[x][y] = static_cast<char>(toupper(static_cast<unsigned char>(letter)));
    n_moves++;
    return true;
}

// Active player wins immediately if their move forms a valid dictionary word
bool WordBoard::is_win(const Player<char>& player) const {
    return has_any_valid_word();
}

// Draw occurs if all 9 cells are filled without forming any valid word
bool WordBoard::is_draw(const Player<char>& player) const {
    return (n_moves == 9) && !has_any_valid_word();
}

// Generate all (row, col, letter) combinations so RandomPlayer picks random letters too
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

// ============================================================================
// WordUI Implementation
// ============================================================================

// Construct the Console UI with cell width = 3
WordUI::WordUI() : ConsoleUI<char>(3) {}

// Setup two players (symbols '1' and '2' are placeholders since letters vary each turn)
array<shared_ptr<Player<char>>, 2> WordUI::setup_players() {
    string name1 = prompt_player_name("Player 1");
    PlayerType type1 = prompt_player_type("Player 1");

    string name2 = prompt_player_name("Player 2");
    PlayerType type2 = prompt_player_type("Player 2");

    shared_ptr<Player<char>> p1 = (type1 == PlayerType::HUMAN)
        ? make_shared<Player<char>>(name1, '1', PlayerType::HUMAN)
        : make_shared<RandomPlayer<char>>(name1, '1');

    shared_ptr<Player<char>> p2 = (type2 == PlayerType::HUMAN)
        ? make_shared<Player<char>>(name2, '2', PlayerType::HUMAN)
        : make_shared<RandomPlayer<char>>(name2, '2');

    return {p1, p2};
}

// Read row, column, and letter from a human player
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