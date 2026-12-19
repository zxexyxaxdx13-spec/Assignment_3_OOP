#include"Four_In_A_Row.h"
#include<iostream>
#include<limits>
#include<algorithm>
 
using namespace std ;

//----------------------------------------------------------------------------------------------------------------------------- constructor: builds a 6x7 blank board
FourInARowBoard :: FourInARowBoard() : bgf :: Board<char>( 6 , 7 , BLANK ) {}

//----------------------------------------------------------------------------------------------------------------------------- drops a piece to the lowest empty row in the chosen column
bool FourInARowBoard :: update_board( const bgf :: Move<char>& move ){
     int col = move.get_y() ;
     if ( col < 0 || col >= columns ) return false ;
     for ( int r = rows - 1 ; r>= 0 ; r-- ){
        if(board[r][col] == BLANK ){ 
            board[r][col] = move.get_symbol() ;
            n_moves ++ ;
            return true ;}
     }
    return false ;}

    
//----------------------------------------------------------------------------------------------------------------------------- removes the top piece from a column (for AI search)
bool FourInARowBoard :: undo_move( const bgf :: Move<char>& move ){
     int col = move.get_y() ;
     if ( col < 0 || col >= columns ) return false ;
     for ( int r = 0 ; r < rows ; r++ ){
        if(board[r][col] != BLANK ){ 
            board[r][col] =  BLANK;
            n_moves -- ;
            return true ;}
     }
    return false ;}

//----------------------------------------------------------------------------------------------------------------------------- checks 4-in-a-row in 4 directions (horizontal, vertical, 2 diagonals) & draw at 42 moves
bool FourInARowBoard :: is_win(const bgf :: Player<char>& player ) const {
    char s = player.get_symbol () ;
    int dr[4] = { 0 , 1 , 1 , 1 } ;
    int dc[4] = { 1 , 0 , 1 , -1 } ;

    for(int r = 0 ; r< rows ; r++){
        for( int c = 0 ; c < columns ; c++ ){
          if(board[r][c] != s ) continue ;
           for( int d = 0 ; d< 4 ; d++ ){
              int r3 = r + 3 * dr[d] , c3 = c + 3 * dc[d] ;
                 if (in_bounds(r3 , c3) &&
                  board [r + dr[d]][c + dc[d]] == s && board [r + 2 * dr[d]][ c + 2 * dc[d]] == s && board [r3][c3] == s ) 
                  return true ; }}}
    return false ; }     

bool FourInARowBoard :: is_draw(const bgf :: Player<char>& player ) const {
    return n_moves == 42 && !is_win(player) ;}

//----------------------------------------------------------------------------------------------------------------------------- clones the board and lists every non-full column (0..6)
unique_ptr < bgf :: Board<char>> FourInARowBoard :: clone () const {
    return make_unique<FourInARowBoard> (*this) ;
}

vector < bgf :: Move <char>> FourInARowBoard :: get_valid_moves(char symbol ) const{
  vector < bgf :: Move<char>> moves ;
   for ( int c = 0 ; c < columns ; c++ )
    if ( board[0][c] == BLANK ) moves.emplace_back( 0 , c , symbol ) ;
     return moves ;}

//----------------------------------------------------------------------------------------------------------------------------- console UI: sets up players (Human / Random / Smart AI) and reads column input
     FourInARowConsoleUI::FourInARowConsoleUI() : bgf::ConsoleUI<char>(3) {}

array<shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() {
    auto create = [this](const string& label, char sym) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        if (type == bgf::PlayerType::RANDOM)
            return make_shared<bgf::RandomPlayer<char>>(name, sym);
        if (type == bgf::PlayerType::AI)
            return make_shared<FourInARowMinimaxPlayer>(name, sym);
        return make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return { create("Player 1 (X)", 'X'), create("Player 2 (O)", 'O') };
}

optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter column (0 to 6): ";
    while (!(cin >> col) || col < 0 || col > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter a column (0 to 6): ";
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}

//----------------------------------------------------------------------------------------------------------------------------- Smart AI constructor & opponent symbol helper
FourInARowMinimaxPlayer::FourInARowMinimaxPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {}

char FourInARowMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

//----------------------------------------------------------------------------------------------------------------------------- Smart AI recursive Minimax with Alpha-Beta pruning (depth-limited to 5)
int FourInARowMinimaxPlayer::minimax(FourInARowBoard& sim_board, int depth, bool is_maximizing, int alpha, int beta) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 1000 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 1000;
    if (sim_board.is_draw(self_probe) || depth == 5) return 0;

    if (is_maximizing) {
        int best = -1000;
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best = max(best, minimax(sim_board, depth + 1, false, alpha, beta));
            sim_board.undo_move(move);
            alpha = max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    } else {
        int best = 1000;
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best = min(best, minimax(sim_board, depth + 1, true, alpha, beta));
            sim_board.undo_move(move);
            beta = min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

//----------------------------------------------------------------------------------------------------------------------------- Smart AI entry point: clones board, tests every valid column, picks best
optional<bgf::Move<char>> FourInARowMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return nullopt;

    unique_ptr<bgf::Board<char>> cloned = board->clone();
    auto* sim_board = dynamic_cast<FourInARowBoard*>(cloned.get());
    if (!sim_board) return nullopt;

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return nullopt;

    int best_score = -1000;
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false, -1000, 1000);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}