#include "SUS_Game.h"
#include<iostream>
#include<limits>

using namespace std ;

SUSboard :: SUSboard() : bgf :: Board<char>(3 , 3 , BLANK){}

int SUSboard :: count_total_sus() const {
    int count = 0 ;
    for (int i = 0 ; i < 3 ; ++i){    //Search for "SUS" in rows and columns
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') ++count ;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') ++count ;
    }
if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') ++count ; //Diagonal reader
if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') ++count ; // AntiDiagonal reader
    return count ;
}

bool SUSboard :: update_board(const bgf :: Move<char>&move){
int x = move.get_x() ;
int y = move.get_y() ;
char sym = move.get_symbol();

if (!in_bounds(x , y) || board[x][y] != BLANK ) {return false ;} //Check if the move is valid

int before = count_total_sus();
board[x][y] = sym ;
++n_moves ;
int after = count_total_sus() ;

int points = after - before ;
if (sym == 'S') score_s += points ;
else if (sym == 'U') score_u += points ; 

return true ;
}

bool SUSboard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    int before = count_total_sus();
    board[x][y] = BLANK;
    --n_moves;
    int after = count_total_sus();

    int points = before - after;
    if (sym == 'S') score_s -= points;
    else if (sym == 'U') score_u -= points;

    return true;
}

bool SUSboard ::is_win (const bgf :: Player<char>& player ) const {
    if ( n_moves < 9 ) return false ; //Game is not finished yet
    return (player.get_symbol() == 'S' ) ? (score_s > score_u ) : (score_u > score_s) ; //Check if the player has more points than the other player
}

bool SUSboard ::is_lose (const bgf :: Player<char>& player ) const {
    if ( n_moves < 9 ) return false ; //Game is not finished yet
    return (player.get_symbol()=='S' )? (score_u > score_s) : (score_s > score_u) ; //Check if the plaer has less points than the other player
}

bool SUSboard ::is_draw (const bgf :: Player<char>& player ) const {
    return n_moves == 9 && score_s == score_u ; //Check if the game is finished and both players have the same points
}

unique_ptr <bgf ::Board<char>> SUSboard ::clone() const {
  return make_unique<SUSboard>(*this) ; //Return a copy of the current board
}

vector<bgf :: Move<char>> SUSboard :: get_valid_moves(char symbol) const {
    vector < bgf :: Move<char>> moves ;
    moves.reserve( 9 - n_moves );
    for (int i = 0 ; i < rows ; ++i ){
    for( int j = 0 ; j < columns ; ++j) {
        if ( board[i][j] == BLANK ){ moves.emplace_back ( i , j , symbol);
    }}}
    return moves ;
}

SUSConsoleUI :: SUSConsoleUI() : bgf :: ConsoleUI<char>(3) {}

array<shared_ptr<bgf :: Player<char>> , 2> SUSConsoleUI :: setup_players() {
auto create_player = [this](const string& label , char symbol) -> shared_ptr<bgf:: Player<char>>{
    string name = prompt_player_name(label) ;
    bgf :: PlayerType type = prompt_player_type(label) ;

    if( type == bgf :: PlayerType :: RANDOM || type == bgf :: PlayerType ::AI ) {
        return make_shared<bgf :: RandomPlayer<char>> (name , symbol);}
        return make_shared<bgf :: Player<char>> (name , symbol , bgf :: PlayerType :: HUMAN);};
        return{
            create_player("player 1 (S)" , 'S' ) , create_player ("player 2 (U)" , 'U' )};
}

optional < bgf :: Move<char>> SUSConsoleUI :: get_human_move(const bgf :: Player<char>&player ){
    int x , y ;
    cout << endl << player.get_name() << "(" << player.get_symbol() << ") enter x and y ( 0 to 2 ) : " ;
  
   while(!(cin >> x >> y ) || x < 0 || x > 2 || y < 0 || y > 2 ) {
        cin.clear() ;
        cin.ignore(numeric_limits<streamsize> :: max() , '\n' );
        cout << "Invalid input. Please enter x and y (0 to 2): ";
   } 
 
 return bgf :: Move <char> ( x , y , player.get_symbol());
} 
    