#include "NumericalGame.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include "BoardGame_Framework.h"




// ==================== NumericalGameBoard ====================

NumericalGameBoard::NumericalGameBoard()
    : bgf::Board<int>(3, 3, BLANK) {} // بنجهز البورد




bool NumericalGameBoard::update_board(const bgf::Move<int>& move) // بناخد إحداثيات الحركة
{
    int x = move.get_x(); // رقم الصف
    int y = move.get_y(); // رقم العمود
    int sym = move.get_symbol(); // الرقم اللي هيتكتب


    if (!in_bounds(x, y) || board[x][y] != BLANK || usedNumbers.count(sym)>0) { // بنتأكد إن المربع موجود وإن الرقم ما اتلعبش قبل كده
        return false;
    }

    board[x][y] = sym; // بننفذ الحركة
    usedNumbers.insert(sym); // بنسجل الرقم في الأرقام المستخدمة
    ++n_moves; // بنعد الحركات عشان نعرف لو البورد اتملى
    return true;
}



// هنستخدمهم بعدين للـ AI:

// بيمسح الحركة اللي تخيلها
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

// بياخد نسخة من البورد
std::unique_ptr<bgf::Board<int>> NumericalGameBoard::clone() const {
    return std::make_unique<NumericalGameBoard>(*this);
} */




// ده الكمبيوتر العشوائي (Random):

// بيجهز كل الحركات المتاحة عشان الكمبيوتر يختار منها
std::vector<bgf::Move<int>> NumericalGameBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;


 // بيلف على المربعات الفاضية عشان يجمع الحركات الممكنة:
    for (int i = 0; i < rows; ++i) 
    {
        for (int j = 0; j < columns; ++j) 
        {
            if (board[i][j] == BLANK) // لو المربع فاضي
            {
                // يجرب الأرقام الفردية أو الزوجية المتاحة للمربع ده
                for (int number = symbol; number <= 9; number +=2) 
                {
                   if (usedNumbers.count(number) == 0) { moves.emplace_back(i, j, number); } // بيتأكد إن الرقم ما استخدمش قبل كده
                }
            }
        }
    }
    return moves; // بيرجع كل الحركات الممكنة
}


// حالات المكسب:
bool NumericalGameBoard::is_win(const bgf::Player<int>& player) const
{
    
    for (int i = 0; i < 3; ++i) 
    {   // فحص الصفوف والأعمدة
        if ((board[i][0] + board[i][1] + board[i][2] == 15) && (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0) ||
            (board[0][i] + board[1][i] + board[2][i] == 15) && (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0)) 
        {
            return true;
        }
    }
        // فحص الأقطار
        return (board[0][0] + board[1][1] + board[2][2] == 15) && (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0) ||
        (board[0][2] + board[1][1] + board[2][0] == 15) && (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0);
}


// للتأكد من التعادل لو البورد اتملى ومحدش كسب:
bool NumericalGameBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}



// ==================== NumericalGameConsoleUI ====================

NumericalGameConsoleUI::NumericalGameConsoleUI()
    : bgf::ConsoleUI<int>(3) {} // ده عرض المربع في الطباعة



std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalGameConsoleUI::setup_players() // تجهيز مصفوفة اللاعبين

{

    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> // دالة بتجهز بيانات كل لاعب
        {
            std::string name = prompt_player_name(label); // بتطلب اسم اللاعب
            bgf::PlayerType type = prompt_player_type(label); // بتطلب نوع اللاعب (إنسان ولا كمبيوتر)


            switch (type) {

            case bgf::PlayerType::RANDOM:  // لو اللاعب كمبيوتر عشوائي
                return std::make_shared<bgf::RandomPlayer<int>>(name, symbol); // بتعمل أوبجكت للكمبيوتر العشوائي

                /*case bgf::PlayerType::AI: // لو اللاعب AI
                    return std::make_shared<NumericalGameMinimaxPlayer>(name, symbol); // بتعمل أوبجكت للـ AI */

            case bgf::PlayerType::HUMAN: // لو اللاعب إنسان
            default:
                return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN); // بتعمل أوبجكت للاعب وتديله الاسم والرمز والنوع
            }

        };

    return // بترجع المصفوفة اللي فيها اللاعبين الاتنين
    {
    create_player("Player 1", 1),
    create_player("Player 2", 2)
    };
}

//====================================================================================

std::optional<bgf::Move<int>> NumericalGameConsoleUI::get_human_move(const bgf::Player<int>& player)  // اللاعب اللي عليه الدور بيختار حركته

{
    int row, col, number;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ") "; // بتعرض اسم اللاعب اللي عليه الدور

    if (player.get_symbol() == 1)
    {
        std::cout << "\n enter an odd number (from 1 to 9): ";

        while (!(std::cin >> number) || number < 1 || number > 9 || number % 2 == 0 )
        {
            std::cin.clear(); // بتصلح حالة الإدخال عشان ميحصلش إيرور
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // بتمسح الكلام الغلط اللي في الإدخال
            std::cout << "Invalid input.\nPlease enter an odd number between 1 and 9: ";
        }

    }


    if (player.get_symbol() == 2)
    {
        std::cout << "\n enter an even number (from 2 to 8): ";

        while (!(std::cin >> number) || number < 1 || number >9  || number % 2 != 0)
        {
            std::cin.clear(); // بتصلح حالة الإدخال عشان ميحصلش إيرور
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // بتمسح الكلام الغلط اللي في الإدخال
            std::cout << "Invalid input. Please enter an even number between 2 and 8: ";
        }
    }

    // لو فيه غلط في اختيار الصف والعمود
    std::cout << "enter row and col(0 to 2) :";
    while (!(std::cin >> row >> col) || row < 0   || row > 2 || col < 0 || col > 2)
    {
        std::cin.clear(); // بتصلح حالة الإدخال عشان ميحصلش إيرور
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // بتمسح الكلام الغلط اللي في الإدخال
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<int>(row, col, number); // بترجع الحركة اللي اللاعب اختارها
}
