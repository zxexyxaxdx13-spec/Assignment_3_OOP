#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include <iostream>
#include <memory>
#include <limits>

#include "Diamond_Tic_Tac_Toe.h"
#include "Infinity_Tic_Tac_Toe.h"
#include "Memory_Tic_Tac_Toe.h"
#include "Misere_Tic_Tac_Toe.h"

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

int main() {
    while (true) {
        std::cout << "\n==============================\n"
                << "   FCAI Board Games Menu\n"
                << "==============================\n"
                << "1. Classic X-O (3x3)\n"
                << "2. Infinity Tic-Tac-Toe\n"
                << "3. Memory Tic-Tac-Toe (3x3)\n"
                << "5. Misere Tic-Tac-Toe (3x3)\n"
                << "6. Diamond Tic-Tac-Toe (7x7)\n"
                << "0. Exit\n"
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
            case 5:
                play_misere_tic_tac_toe();
                break;
            case 6:
                play_diamond_tic_tac_toe();
                break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
        }
    }
    return 0;
}
