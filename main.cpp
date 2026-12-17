#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "NumericalGame.h"
#include "Memory_TicTacToe.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "MisereGame.h"
#include "SUS_Game.h"
#include "Pyramid_Game.h"
#include "FourBy4_Game.h"
#include "FourInARow_Game.h"
#include "DiamondGame.h"
#include "Infinity_Game.h"
#include <iostream>
#include <limits>

using namespace std;

// ==================== Classic XO ====================

void play_xo() {
    auto ui = make_shared<XOConsoleUI>();
    auto board = make_shared<XOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Numerical XO ====================

void play_numerical_game() {
    auto ui = make_shared<NumericalGameConsoleUI>();
    auto board = make_shared<NumericalGameBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

// ==================== Memory Tic-Tac-Toe ====================

void play_memory_tic_tac_toe() {
    auto ui = make_shared<MemoryTicTacToeConsoleUI>();
    auto board = make_shared<MemoryTicTacToeBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== FiveByFive_Game ====================

void play_five_by_five() {
    auto ui = make_shared<FiveByFiveConsoleUI>();
    auto board = make_shared<FiveByFiveBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    int score1 = board->count_three_in_a_row(players[0]->get_symbol());
    int score2 = board->count_three_in_a_row(players[1]->get_symbol());

    cout << "\n--- Final Score ---\n";
    cout << players[0]->get_name() << " (" << players[0]->get_symbol() << "): " << score1 << " points\n";
    cout << players[1]->get_name() << " (" << players[1]->get_symbol() << "): " << score2 << " points\n";
    cout << "-------------------\n";
}

// ==================== word_game ====================

void play_word_game() {
    auto ui = make_shared<WordConsoleUI>();
    auto board = make_shared<WordBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Misere Game ====================

void play_misere_game() {
    auto ui = make_shared<MisereGameConsoleUI>();
    auto board = make_shared<MisereGameBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== SUS GAME ====================

void play_sus() {
    auto ui = std::make_shared<SUSConsoleUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Pyramid_Game ====================

void play_Pyramid_Game() {
    auto ui = make_shared<PyramidConsoleUI>();
    auto board = make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

//=====================FourBy4_Game =====================

void play_FourBy4_Game()
{
    auto ui = make_shared<FourBy4ConsoleUI>();
    auto board = make_shared<FourBy4Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board,players,ui);
    game.run();
}

// ==================== Four in a Row ====================
void playFourInARow() {
    auto ui = make_shared<FourInARowConsoleUI>();
    auto board = make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ==================== Diamond Game ====================

void play_diamond_game() {
    auto ui = make_shared<DiamondGameConsoleUI>();
    auto board = make_shared<DiamondGameBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

//=====================Infinity_Game================

void play_Infinity_Game()
{
    auto ui = make_shared<InfinityConsoleUI>();
    auto board = make_shared<InfinityBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board,players,ui);
    game.run();
}

// ==================== Main Menu ====================

int main() {

    while (true) {

        cout << "\n==============================\n"
             << "       FCAI Board Games Menu\n"
             << "==============================\n"
             << "1. Classic X-O (3x3)\n"
             << "2. Numerical X-O (3x3)\n"
             << "3. Memory Tic-Tac-Toe (3x3)\n"
             << "4. Five-by-Five X-O (5x5)\n"
             << "5. Word Game (3x3)\n"
             << "6. Misere X-O (3x3)\n"
             << "7. SUS-Game(3x3)\n"
             << "8. Pyramid Game (3x5)\n"
             << "9. Four by Four-Game(4x4)\n"
             << "10. Four in a Row-Game(6x7)\n"
             << "11. Diamond Game (7x7)\n"
             << "12. Infinity Game(3*3)"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0)
            break;

        switch (choice) {

        case 1:
            play_xo();
            break;

        case 2:
            play_numerical_game();
            break;

        case 3:
            play_memory_tic_tac_toe();
            break;

        case 4:
            play_five_by_five();
            break;
            
        case 5:
            play_word_game();
            break;   

        case 6:
            play_misere_game();
            break;

        case 7:
            play_sus();
            break; 
            
        case 8:
            play_Pyramid_Game();
            break;
            
        case 9:
           play_FourBy4_Game();
            break;
            
        case 10:
            playFourInARow();   
            break;  
            
        case 11:
            play_diamond_game();
            break;    

        case 12:
            play_Infinity_Game();
            break;

        default:
            cout << "Invalid choice. Try again.\n"; 
            break;
        }
    }

    return 0;
}
