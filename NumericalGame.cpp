#include "NumericalGame.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include "BoardGame_Framework.h"




// ==================== NumericalGameBoard ====================

NumericalGameBoard::NumericalGameBoard()
    : bgf::Board<int>(3, 3, BLANK) {} 




bool NumericalGameBoard::update_board(const bgf::Move<int>& move) 
{
    int x = move.get_x();  
    int y = move.get_y();   
    int sym = move.get_symbol(); 


    if (!in_bounds(x, y) || board[x][y] != BLANK || usedNumbers.count(sym)>0) { 
        return false;
    }

    board[x][y] = sym; 
    usedNumbers.insert(sym); 
    ++n_moves; 
    return true;
}



//code for AI player:

 
/* bool NumericalGameBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y)  board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}


std::unique_ptr<bgf::Board<int>> NumericalGameBoard::clone() const {
    return std::make_unique<NumericalGameBoard>(*this);
} */




// random computer:
std::vector<bgf::Move<int>> NumericalGameBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;



    for (int i = 0; i < rows; ++i) 
    {
        for (int j = 0; j < columns; ++j) 
        {
            if (board[i][j] == BLANK) 
            {
                
                for (int number = symbol; number <= 9; number +=2) 
                {
                   if (usedNumbers.count(number) == 0) { moves.emplace_back(i, j, number); } 
                }
            }
        }
    }
    return moves; 
}



bool NumericalGameBoard::is_win(const bgf::Player<int>& player) const
{
    
    for (int i = 0; i < 3; ++i) 
    {   
        if ((board[i][0] + board[i][1] + board[i][2] == 15) && (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0) ||
            (board[0][i] + board[1][i] + board[2][i] == 15) && (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0)) 
        {
            return true;
        }
    }
       
        return (board[0][0] + board[1][1] + board[2][2] == 15) && (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0) ||
        (board[0][2] + board[1][1] + board[2][0] == 15) && (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0);
}

bool NumericalGameBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}



// ==================== NumericalGameConsoleUI ====================

NumericalGameConsoleUI::NumericalGameConsoleUI()
    : bgf::ConsoleUI<int>(3) {} 



std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalGameConsoleUI::setup_players() 
{

    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> 
        {
            std::string name = prompt_player_name(label);
            bgf::PlayerType type = prompt_player_type(label); 


            switch (type) {

            case bgf::PlayerType::RANDOM: 
                return std::make_shared<bgf::RandomPlayer<int>>(name, symbol); 

                /*case bgf::PlayerType::AI: 
                    return std::make_shared<NumericalGameMinimaxPlayer>(name, symbol);  */

            case bgf::PlayerType::HUMAN: 
            default:
                return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN); 
            }

        };

    return 
    {
    create_player("Player 1", 1),
    create_player("Player 2", 2)
    };
}

//====================================================================================

std::optional<bgf::Move<int>> NumericalGameConsoleUI::get_human_move(const bgf::Player<int>& player)  

{
    int row, col, number;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ") "; 

    if (player.get_symbol() == 1)
    {
        std::cout << "\n enter an odd number (from 1 to 9): ";

        while (!(std::cin >> number) || number < 1 || number > 9 || number % 2 == 0 )
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input.\nPlease enter an odd number between 1 and 9: ";
        }

    }


    if (player.get_symbol() == 2)
    {
        std::cout << "\n enter an even number (from 2 to 8): ";

        while (!(std::cin >> number) || number < 1 || number >9  || number % 2 != 0)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
            std::cout << "Invalid input. Please enter an even number between 2 and 8: ";
        }
    }

    
    std::cout << "enter row and col(0 to 2) :";
    while (!(std::cin >> row >> col) || row < 0   || row > 2 || col < 0 || col > 2)
    {
        std::cin.clear(); 
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); 
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<int>(row, col, number);
}
