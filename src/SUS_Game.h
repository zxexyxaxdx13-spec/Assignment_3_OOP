#pragma once
#include"BoardGame_Framework.h"
#include<array>
#include<memory>
#include<optional>
#include<string>
#include<vector>

using namespace std ;

class SUSboard : public bgf :: Board<char> {
    private:
    static constexpr char BLANK = ' ' ;
    int score_s = 0 ;
    int score_u = 0 ;
    int count_total_sus() const ;

    public :
    SUSboard () ;
    bool update_board(const bgf :: Move<char>&move ) override ; 
    bool undo_move(const bgf :: Move<char>&move ) override ; 
    bool is_win (const bgf :: Player<char>& player ) const override ;
    bool is_lose (const bgf :: Player<char>& player ) const override ;
    bool is_draw (const bgf :: Player<char>& player ) const override ;

unique_ptr<bgf ::Board<char>> clone() const override ;
vector <bgf :: Move<char>> get_valid_moves(char symbol) const override ;
int get_score_s() const {return score_s ;}
int get_score_u() const {return score_u ;}

};

class SUSMinimaxPlayer : public bgf :: Player<char> {
    private : 
     char opponent_symbol() const ;
     int minimax(SUSboard& sim_board , int depth , bool is_maximizing_player , int alpha , int beta) const ;

    public :
    SUSMinimaxPlayer( string name , char symbol ) ;
    optional <bgf :: Move<char>> choose_move() override ; 
};

class SUSConsoleUI :public bgf :: ConsoleUI<char>{
    public:
    SUSConsoleUI() ;
    array<std::shared_ptr<bgf :: Player<char>> , 2> setup_players() override ;
    optional <bgf :: Move<char>> get_human_move(const bgf :: Player<char>& player) override ; 
};