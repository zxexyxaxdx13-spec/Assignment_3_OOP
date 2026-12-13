#include "5x5_Tic-Tac-Toe.h"
#include <iostream>
#include <limits>
using namespace bgf;
using namespace std;
//=============== FivebyFiveBoard ==============
 FivebyFiveBoard::FivebyFiveBoard() : Board<char>(5,5,' ') {}
 
 bool FivebyFiveBoard::update_board(const Move<char>&move){
    int x= move.get_x();
    int y= move.get_y();
// Reject move if out of bounds, cell is already occupied, or 24 moves have been played
    if(!in_bounds(x,y) || board[x][y] != ' ' || n_moves>=24){
return false; 
}
// Place the player's symbol and increment the move counter
board[x][y]=move.get_symbol();
n_moves++;
return true; 
 }

 int  FivebyFiveBoard::cnt_three_in_a_row(char symbol) const{
 int cnt=0;
// 1. Check horizontal sequences (5 rows x 3 possible starting columns: 0, 1, 2)
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == symbol &&
                board[r][c + 1] == symbol &&
                board[r][c + 2] == symbol) {
                cnt++;
            }
        }
 }
 // 2. Check vertical sequences (3 possible starting rows: 0, 1, 2 x 5 columns)
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] == symbol &&
                board[r + 1][c] == symbol &&
                board[r + 2][c] == symbol) {
                cnt++;
            }
        }
    }
// 3. Check main diagonal sequences (top-left to bottom-right)
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == symbol &&
                board[r + 1][c + 1] == symbol &&
                board[r + 2][c + 2] == symbol) {
                cnt++;
            }
        }
    }
// 4. Check anti-diagonal sequences (top-right to bottom-left)
    for (int r = 0; r <= 2; ++r) {
        for (int c = 2; c < 5; ++c) {
            if (board[r][c] == symbol &&
                board[r + 1][c - 1] == symbol &&
                board[r + 2][c - 2] == symbol) {
                cnt++;
            }
        }
    }

    return cnt;
}


// Check if the given player won (evaluated only after all 24 moves are completed)
bool FivebyFiveBoard::is_win(const Player<char>& player) const {
    // Game cannot end before 24 moves (leaving 1 empty cell on the 5x5 grid)
    if (n_moves < 24) return false;

    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';

    // Player wins if they formed strictly more 3-in-a-row sequences than the opponent
    return cnt_three_in_a_row(sym) > cnt_three_in_a_row(opp);
}
// Check if the given player lost (needed because Player 2 always makes the 24th move)
bool FivebyFiveBoard::is_lose(const Player<char>& player) const {
    if (n_moves < 24) return false;

    char sym = player.get_symbol();
    char opp = (sym == 'X') ? 'O' : 'X';

    // If the active player at move 24 has fewer sequences, the opponent wins
    return cnt_three_in_a_row(sym) < cnt_three_in_a_row(opp);
}
// Check if the game ended in a draw after 24 moves
bool FivebyFiveBoard::is_draw(const Player<char>& player) const {
    if (n_moves < 24) return false;

    // Draw occurs when both players have the exact same number of 3-in-a-row sequences
    return cnt_three_in_a_row('X') == cnt_three_in_a_row('O');
}

// Generate all valid moves (empty cells) for RandomPlayer or AI agents
vector<Move<char>> FivebyFiveBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    // No valid moves remain once 24 moves have been played
    if (n_moves >= 24) return moves;

    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] == ' ') {
                moves.push_back(Move<char>(r, c, symbol));
            }
        }
    }
    return moves;
}

// ============================================================================
// FivebyFiveUI Implementation
// ============================================================================

// Construct the Console UI with cell width = 3
FivebyFiveUI::FivebyFiveUI() : ConsoleUI<char>(3) {}

// Prompt for player names and types, and instantiate the two players ('X' and 'O')
array<shared_ptr<Player<char>>, 2> FivebyFiveUI::setup_players() {
    string name1 = prompt_player_name("Player 1 (X)");
    PlayerType type1 = prompt_player_type("Player 1 (X)");

    string name2 = prompt_player_name("Player 2 (O)");
    PlayerType type2 = prompt_player_type("Player 2 (O)");

    // Create Player 1 ('X') as either Human or Random Computer
    shared_ptr<Player<char>> p1 = (type1 == PlayerType::HUMAN)
        ? make_shared<Player<char>>(name1, 'X', PlayerType::HUMAN)
        : make_shared<RandomPlayer<char>>(name1, 'X');

    // Create Player 2 ('O') as either Human or Random Computer
    shared_ptr<Player<char>> p2 = (type2 == PlayerType::HUMAN)
        ? make_shared<Player<char>>(name2, 'O', PlayerType::HUMAN)
        : make_shared<RandomPlayer<char>>(name2, 'O');

    return {p1, p2};
}

// Read row and column coordinates from a human player via standard input
optional<Move<char>> FivebyFiveUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0 to 4): ";

    // Handle non-numeric input gracefully to prevent infinite input loops
    if (!(cin >> x >> y)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    return Move<char>(x, y, player.get_symbol());
}