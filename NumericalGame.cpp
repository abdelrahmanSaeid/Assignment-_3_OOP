#include "NumericalGame.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include "BoardGame_Framework.h"




// ==================== NumericalGameBoard ====================

NumericalGameBoard::NumericalGameBoard()
    : bgf::Board<int>(3, 3, BLANK) {} // bngahiz el board




bool NumericalGameBoard::update_board(const bgf::Move<int>& move) //bna5od el e7dathyat bta3t el 7araka
{
    int x = move.get_x(); // رقم الصف
    int y = move.get_y(); // رقم العمود
    int sym = move.get_symbol(); // الرمز اللي هيتكتب


    if (!in_bounds(x, y) || board[x][y] != BLANK || usedNumbers.count(sym)>0) { // bnt2kd en elmoraba3 mwgod w en el sym msh mmost5dm 2bl kda
        return false;
    }

    board[x][y] = sym; // bn3ml el 7raka
    usedNumbers.insert(sym); // bnsagl mo7twa el morb3 hna
    ++n_moves; // bn3d el 7rkat 3lshan "is_draw" t3rf lw el board etmalet
    return true;
}



//hansta5demo ba3den for AI player:

// byms7 el 7raka elle t5ylha 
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

// bya5od nos5a mn el board
std::unique_ptr<bgf::Board<int>> NumericalGameBoard::clone() const {
    return std::make_unique<NumericalGameBoard>(*this);
} */




// da el random computer:

// by7gz 3dd 7rkat mo7dda 3lshan msh kol mra hy3d ba2y km 7rka
std::vector<bgf::Move<int>> NumericalGameBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;


 //by3d el morb3at el fadia = 3dd el 7rkat el momkena:
    for (int i = 0; i < rows; ++i) 
    {
        for (int j = 0; j < columns; ++j) 
        {
            if (board[i][j] == BLANK) // lw el morab3 fadi
            {
                // izn de el 7lol em momkena llmorab3
                for (int number = symbol; number <= 9; number +=2) 
                {
                   if (usedNumbers.count(number) == 0) { moves.emplace_back(i, j, number); } // el t7kok mn el even w el odd mwgod fe el for loop
                }
            }
        }
    }
    return moves; // 7fz el 7rtak el momkena lkol morab3 fadi
}


// halat el maksb:
bool NumericalGameBoard::is_win(const bgf::Player<int>& player) const
{
    
    for (int i = 0; i < 3; ++i) 
    {   // el rows & columns
        if ((board[i][0] + board[i][1] + board[i][2] == 15) && (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0) ||
            (board[0][i] + board[1][i] + board[2][i] == 15) && (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0)) 
        {
            return true;
        }
    }
        // el diameters
        return (board[0][0] + board[1][1] + board[2][2] == 15) && (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0) ||
        (board[0][2] + board[1][1] + board[2][0] == 15) && (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0);
}


// ll ta7akok mn el t3adol lw el board etmalet:
bool NumericalGameBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}



// ==================== NumericalGameConsoleUI ====================

NumericalGameConsoleUI::NumericalGameConsoleUI()
    : bgf::ConsoleUI<int>(3) {} // da el width bta3 el morab3



std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalGameConsoleUI::setup_players() // set players array

{

    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> // creat a var mn type...(auto) by5zn el player info 
        {
            std::string name = prompt_player_name(label); // bttlob el ism,da el name var
            bgf::PlayerType type = prompt_player_type(label); // bttlob mn el user y5tar no3 el player mn el enum bta3t eldoctor


            switch (type) {

            case bgf::PlayerType::RANDOM:  // lw el player random
                return std::make_shared<bgf::RandomPlayer<int>>(name, symbol); // bt3ml object ll random player

                /*case bgf::PlayerType::AI: // lw el player AI
                    return std::make_shared<NumericalGameMinimaxPlayer>(name, symbol); // bt3ml object ll AI player */

            case bgf::PlayerType::HUMAN: //lw el player human
            default:
                return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN); // bt3ml object ll human player w tdeh ism w symbol w no3
            }

        };

    return // btreturn el array elle fiha el 2 players
    {
    create_player("Player 1", 1),
    create_player("Player 2", 2)
    };
}

//====================================================================================

std::optional<bgf::Move<int>> NumericalGameConsoleUI::get_human_move(const bgf::Player<int>& player)  // el player elle 3leh el dor by5tar el 7raka

{
    int row, col, number;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ") "; // bts2al el user 3n el ism w el morab3 bta3 el 7araka

    if (player.get_symbol() == 1)
    {
        std::cout << "\n enter an odd number (from 1 to 9): ";

        while (!(std::cin >> number) || number < 1 || number > 9 || number % 2 == 0 )
        {
            std::cin.clear(); // btsa77a7 el 5ta2 3lsham my7slsh error
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //btms7 el kalam el 5ta2 el mwgod fe el input
            std::cout << "Invalid input.\nPlease enter an odd number between 1 and 9: ";
        }

    }


    if (player.get_symbol() == 2)
    {
        std::cout << "\n enter an even number (from 2 to 8): ";

        while (!(std::cin >> number) || number < 1 || number >9  || number % 2 != 0)
        {
            std::cin.clear(); // btsa77a7 el 5ta2 3lsham my7slsh error
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //btms7 el kalam el 5ta2 el mwgod fe el input
            std::cout << "Invalid input. Please enter an even number between 2 and 8: ";
        }
    }

    // lw fe 5ta2 fe i5tyar el morab3
    std::cout << "enter row and col(0 to 2) :";
    while (!(std::cin >> row >> col) || row < 0   || row > 2 || col < 0 || col > 2)
    {
        std::cin.clear(); // btsa77a7 el 5ta2 3lsham my7slsh error
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //btms7 el kalam el 5ta2 el mwgod fe el input
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<int>(row, col, number); // bt3ml el 7araka
}
