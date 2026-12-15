#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include <iostream>
#include <memory>
#include <limits>

#include "Diamond_Tic_Tac_Toe.h"
#include "Infinity_Tic_Tac_Toe.h"
#include "Memory_Tic_Tac_Toe.h"
#include "Misere_Tic_Tac_Toe.h"
#include "SUS_Game.h"
#include "Pyramid_Tic_Tac_Toe.h"
#include "Tic_tac_toe_4x4.h"
#include"5x5_Tic-Tac-Toe.h"
#include"Word_Tic_Tac_Toe.h"
#include "Four_In_A_Row.h"
#include "Numerical_Tic_Tac_Toe.h"

void play_xo() {
    auto ui = std::make_shared<XOConsoleUI>();
    auto board = std::make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Infinity() {
    auto ui = std::make_shared<InfinityConsoleUI>();
    auto board = std::make_shared<InfinityBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory_tic_tac_toe() {
    auto ui = std::make_shared<Memory_Tic_Tac_ToeConsoleUI>();
    auto board = std::make_shared<Memory_Tic_Tac_ToeBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere_tic_tac_toe() {
    auto ui = std::make_shared<Misere_Tic_Tac_ToeConsoleUI>();
    auto board = std::make_shared<Misere_Tic_Tac_ToeBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond_tic_tac_toe() {
    auto ui = std::make_shared<Diamond_Tic_Tac_ToeConsoleUI>();
    auto board = std::make_shared<Diamond_Tic_Tac_ToeBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSboard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void Play_4x4() {
    auto ui = std::make_shared<T4ConsoleUI>();
    auto board = std::make_shared<T4Board>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void Play_5x5() {
    auto ui = std::make_shared<FivebyFiveUI>();
    auto board = std::make_shared<FivebyFiveBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_Tic_Tac_Toe() {
    auto ui = std::make_shared<WordUI>();
    auto board = std::make_shared<WordBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowConsoleUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_Numerical_tic_tac_toe() {
    auto ui = std::make_shared<Numerical_Tic_Tac_ToeConsoleUI>();
    auto board = std::make_shared<Numerical_Tic_Tac_ToeBoard>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                << "   FCAI Board Games Menu\n"
                << "==============================\n"
                << "0. Exit\n"
                << "1. Classic X-O (3x3)\n"
                << "2. Infinity Tic-Tac-Toe\n"
                << "3. Memory Tic-Tac-Toe (3x3)\n"
                << "4. Misere Tic-Tac-Toe (3x3)\n"
                << "5. SUS Game (3x3)\n"
                << "6. Pyramid Infinity (3x5)\n"
                << "7. 4 x 4 Tic-Tac-Toe (4x4)\n"
                << "8. Diamond Tic-Tac-Toe (7x7)\n"
                << "9. 5 x 5 Tic-Tac-Toe (5x5)\n"
                << "10. Word_Tic_Tac_Toe\n"
                << "11. Four-in-a-row (6x7)\n"
                << "12. Numerical Tic-Tac-Toe (3x3)\n"
                << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1:
                play_xo();
                break;
            case 2:
                play_Infinity();
                break;
            case 3:
                play_memory_tic_tac_toe();
                break;
            case 4:
                play_misere_tic_tac_toe();
                break;
            case 5:
                play_sus();
                break;
            case 6:
                play_pyramid();
                break;
            case 7:
                Play_4x4();
                break;
            case 8:
                play_diamond_tic_tac_toe();
                break;
            case 9:
                Play_5x5();
                break;
            case 10:
                play_word_Tic_Tac_Toe();
                break;
            case 11:
                play_four_in_a_row();
                break;
            case 12:
                play_Numerical_tic_tac_toe();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}
