#include "MisereGame.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== MisereGameBoard ====================

MisereGameBoard::MisereGameBoard()
    : bgf::Board<char>(3, 3, BLANK) {} // بنجهز البورد



bool MisereGameBoard::update_board(const bgf::Move<char>& move) // بناخد إحداثيات الحركة
{
    int x = move.get_x(); // رقم الصف
    int y = move.get_y(); // رقم العمود
    char sym = move.get_symbol(); // ramz el player



    if (!in_bounds(x, y) || board[x][y] != BLANK) // بنتأكد إن المربع موجود و إن الرمز ما اتلعبش قبل كده 
    {
        return false;
    }



    board[x][y] = sym; // بننفذ الحركة
    ++n_moves;// بنعد الحركات عشان نعرف لو البورد اتملى
    return true;
}



// هنستخدمهم  للـ AI:
bool MisereGameBoard::undo_move(const bgf::Move<char>& move) // بيمسح الحركة اللي تخيلها
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;

}

// بياخد نسخة من البورد
std::unique_ptr<bgf::Board<char>> MisereGameBoard::clone() const
{
    return std::make_unique<MisereGameBoard>(*this);
}

//======================================


bool MisereGameBoard::is_win(const bgf::Player<char>& player) const  
{
    return false; // 3lshan hina mfish mksab hina fi 5sara bs
}



bool MisereGameBoard::is_lose(const bgf::Player<char>& player) const // llt7akok mn el 5osara
{
    char s = player.get_symbol(); //ramz el player

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) 
        {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
        (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}



// للتأكد من التعادل لو البورد اتملى ومحدش كسب:
bool MisereGameBoard::is_draw(const bgf::Player<char>& player) const 
{
    return n_moves == 9 && !is_lose(player);
}



// ده الكمبيوتر العشوائي (Random):

// بيجهز كل الحركات المتاحة عشان الكمبيوتر يختار منها
std::vector<bgf::Move<char>> MisereGameBoard::get_valid_moves(char symbol) const 
{   
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    // بيلف على المربعات الفاضية عشان يجمع الحركات الممكنة:
    for (int i = 0; i < rows; ++i) 
    {  for (int j = 0; j < columns; ++j) 
        {
            if (board[i][j] == BLANK) // لو المربع فاضي
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves; // بيرجع كل الحركات الممكنة
}



// ==================== MisereGameMinimaxPlayer ====================

MisereGameMinimaxPlayer::MisereGameMinimaxPlayer(std::string name, char symbol) //بيجهز لاعب الـ AI باسمه ورمزه
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {} // بينادي constructor الأب ويديله الاسم والرمز ونوع AI، وstd::move بتنقل الاسم من غير نسخ

char MisereGameMinimaxPlayer::opponent_symbol() const // بترجع رمز الخصم
{
    return (this->symbol == 'X') ? 'O' : 'X'; // لو رمزي X يبقى الخصم O، ولو غير كده يبقى X
}

int MisereGameMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const  // بتحسب قيمة الوضع الحالي؛ depth = العمق، is_maximizing = هل الدور على الـ AI
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI); // لاعب وهمي بنفس رمزي عشان أسأل اللوحة عنه
   
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN); // لاعب وهمي بنفس رمز الخصم

    
    if (sim_board.is_lose(self_probe)) return depth - 10; // لو الـ AI كمّل 3 يبقى خسر، فنرجّع قيمة سالبة (وكل ما الخسارة أقرب كانت أسوأ)
    
    if (sim_board.is_lose(opp_probe)) return 10 - depth; // لو الخصم كمّل 3 يبقى هو اللي خسر، فنرجّع قيمة موجبة (وكل ما أقرب كانت أحسن)
    
    if (sim_board.is_draw(self_probe)) return 0; // اللوحة مليانة ومحدش خسر يبقى تعادل بصفر

    if (is_maximizing) { // دور الـ AI: عايز أكبر نتيجة
       
        int best_score = std::numeric_limits<int>::min(); // نبدأ بأصغر رقم عشان أي نتيجة تكسبه
        
        
        for (const auto& move : sim_board.get_valid_moves(this->symbol))  // نلف على كل حركات الـ AI الممكنة
        {
            sim_board.update_board(move); // ننفذ الحركة على النسخة الوهمية
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false)); // نشوف رد الخصم (دوره)، ونحتفظ بأكبر نتيجة
            sim_board.undo_move(move); // نمسح الحركة عشان نجرب اللي بعدها على لوحة نضيفة
        }
        return best_score; // نرجّع أحسن نتيجة للـ AI
    }


    else { // دور الخصم: عايز أقل نتيجة (أسوأ حاجة للـ AI)
        int best_score = std::numeric_limits<int>::max(); // نبدأ بأكبر رقم عشان أي نتيجة تصغّره
        
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol()))  // نلف على كل حركات الخصم الممكنة
        {
            sim_board.update_board(move); // ننفذ حركة الخصم على النسخة الوهمية
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true)); // نشوف رد الـ AI (دوره)، ونحتفظ بأقل نتيجة
            sim_board.undo_move(move); // نمسح الحركة ونرجّع اللوحة زي ما كانت
        }
        return best_score; // نرجّع أسوأ نتيجة للـ AI (أحسن اختيار للخصم)
    }
}


std::optional<bgf::Move<char>> MisereGameMinimaxPlayer::choose_move() // الدالة اللي الـ engine بينادي عليها عشان الـ AI يختار حركته
{
    const bgf::Board<char>* board = this->get_board_ptr(); // نجيب مؤشر اللوحة الحقيقية
    
    if (!board) return std::nullopt; // لو مفيش لوحة يبقى مفيش حركة

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone(); // نعمل نسخة من اللوحة عشان نجرب عليها من غير ما نبوّظ اللعبة الحقيقية
    if (!sim_board) return std::nullopt; // لو النسخ فشل نوقف

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol); // كل الحركات المتاحة للـ AI
    if (candidates.empty()) return std::nullopt; // لو مفيش حركات متاحة نوقف

    int best_score = std::numeric_limits<int>::min(); // أحسن نتيجة لحد دلوقتي (بتبدأ أصغر رقم)
    std::optional<bgf::Move<char>> best_move = std::nullopt; // أحسن حركة لسه ماتحددتش



    for (const auto& move : candidates)  // نجرب كل حركة متاحة
    {
     sim_board->update_board(move); // ننفذها على النسخة الوهمية
        int score = minimax(*sim_board, 0, false); // نحسب قيمتها، والدور بعدها على الخصم (false) والعمق يبدأ من 0
        sim_board->undo_move(move); // نرجّع النسخة زي ما كانت


        if (score > best_score)  // لو الحركة دي أحسن من أحسن حركة قبلها
        { 
            best_score = score; // نحفظ نتيجتها
            best_move = move; // ونحفظ الحركة نفسها
        }
    }

    return best_move; // نرجّع أحسن حركة، والـ engine هينفذها
}


// ==================== MisereGameConsoleUI ====================

MisereGameConsoleUI::MisereGameConsoleUI()
    : bgf::ConsoleUI<char>(3) {} // ده عرض المربع في الطباعة



std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereGameConsoleUI::setup_players() // تجهيز مصفوفة اللاعبين
{

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>>  // دالة بتجهز بيانات كل لاعب
        {

        std::string name = prompt_player_name(label);// بتطلب اسم اللاعب
        bgf::PlayerType type = prompt_player_type(label);// (بتطلب نوع اللاعب (إنسان ولا كمبيوتر


        switch (type) 
        {

        case bgf::PlayerType::RANDOM: // لو اللاعب كمبيوتر عشوائي
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol); // بتعمل أوبجكت للكمبيوتر العشوائي


        case bgf::PlayerType::AI: // لو اللاعب AI
            return std::make_shared<MisereGameMinimaxPlayer>(name, symbol); // بتعمل أوبجكت لل AI

        case bgf::PlayerType::HUMAN:// لو اللاعب إنسان
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN); // بتعمل أوبجكت للاعب وتديله الاسم والرمز والنوع
        }

        };


    return // بترجع المصفوفة اللي فيها اللاعبين الاتنين
    {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };

}

//====================================================================================


std::optional<bgf::Move<char>> MisereGameConsoleUI::get_human_move(const bgf::Player<char>& player) // اللاعب اللي عليه الدور بيختار حركته
{
    int x, y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()  // بتعرض اسم اللاعب اللي عليه الدور
        << "), enter x and y (0 to 2): ";


    // لو فيه غلط في اختيار الصف والعمود
    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) 
    {
        std::cin.clear(); // بتصلح حالة الإدخال عشان ميحصلش إيرور
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // بتمسح الكلام الغلط اللي في الإدخال
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }


    return bgf::Move<char>(x, y, player.get_symbol());// بترجع الحركة اللي اللاعب اختارها
}


