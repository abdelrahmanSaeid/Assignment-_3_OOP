#include "DiamondGame.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== DiamondGameBoard ====================


bool DiamondGameBoard::is_valid_cell(int x, int y) const // دي شروط الـ valid cells
{
    if (x == 3 || (x == 2 && (y <= 5 && y >= 1)) || (x == 4 && (y <= 5 && y >= 1)) || (x == 1 && (y <= 4 && y >= 2)) || (x == 0 && y == 3)
        || (x == 5 && (y <= 4 && y >= 2)) || (x == 6 && y == 3))
    {
        return true;
    }

    return false;
}


DiamondGameBoard::DiamondGameBoard()
    : bgf::Board<char>(7, 7, BLANK) // بنجهز البورد

{
    for (int i = 0; i < 7; ++i) // هنا بعمل شكل الدايموند
    {
        for (int j = 0; j < 7; ++j)
        {
            if (is_valid_cell(i, j) == 0)
            {
                board[i][j] = ' '; // الـ cell اللي مش في الدايموند هتكون فاضية
            }
        }
    }
}



bool DiamondGameBoard::update_board(const bgf::Move<char>& move) // بناخد إحداثيات الحركة
{
    int x = move.get_x(); // رقم الصف
    int y = move.get_y(); // رقم العمود
    char sym = move.get_symbol();  // رمز الـ player



    if (!in_bounds(x, y) || board[x][y] != BLANK || !is_valid_cell(x, y)) //& valid cell بنتأكد إن المربع موجود و إن الرمز ما اتلعبش قبل كده 
    {
        return false;
    }


    board[x][y] = sym; // بننفذ الحركة
    ++n_moves;// بنعد الحركات عشان نعرف لو البورد اتملى
    return true;
}


//==========================================================================
// هنستخدمهم  للـ AI:
bool DiamondGameBoard::undo_move(const bgf::Move<char>& move)  // بيمسح الحركة اللي تخيلها
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || !is_valid_cell(x, y))
    {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
// for AI:
// بياخد نسخة من البورد
std::unique_ptr<bgf::Board<char>> DiamondGameBoard::clone() const
{
    return std::make_unique<DiamondGameBoard>(*this);
}

//=======================================================

int DiamondGameBoard::count_line(int x, int y, int dx, int dy, char s) const // ده طول الرمز اللي اتكرر ورا بعض في الـ line
{
    int counter = 0;
    while (in_bounds(x, y) && board[x][y] == s)
    {
        counter++;
        x += dx;
        y += dy;
    }
    return counter;
}



bool DiamondGameBoard::is_win(const bgf::Player<char>& player) const
{
    char s = player.get_symbol(); // الرمز
    int len[4] = { 0,0,0,0 }; // طول سلسلة الرمز في كل اتجاه قبل اللعب = 0


    // لتحديث طول سلسلة الرمز في كل اتجاه:
    for (int i = 0; i <= 6; ++i)
    {
        for (int j = 0; j <= 6; ++j)
        {
            for (int d = 0; d <= 3; ++d) // علشان تلف على الـ directions array
            {

                int c = count_line(i, j, directions[d][0], directions[d][1], s); // بتعد عدد الرمز اللي اتكرر ورا بعض في كل direction
                if (c > len[d]) { len[d] = c; } // بنحدث طول السلسلة في كل اتجاه بعد ما عديناها في c

            }
        }
    }

    // للتحقق من شروط المكسب بعد عد السلاسل، وده بيحصل في كل دور لحد ما حد يكسب
    if ((len[0] >= 4 && (len[1] >= 3 || len[2] >= 3 || len[3] >= 3)) || (len[1] >= 4 && (len[0] >= 3 || len[2] >= 3 || len[3] >= 3)) || (len[2] >= 4 && (len[1] >= 3 || len[0] >= 3 || len[3] >= 3)) || (len[3] >= 4 && (len[1] >= 3 || len[2] >= 3 || len[0] >= 3)))
    {
        return true;
    }

    return false;
}








// للتأكد من التعادل لو البورد اتملى ومحدش كسب:
bool DiamondGameBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 25 && !is_win(player);
}


// ده الكمبيوتر العشوائي (Random):

// بيجهز كل الحركات المتاحة عشان الكمبيوتر يختار منها
std::vector<bgf::Move<char>> DiamondGameBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    // بيلف على المربعات الفاضية عشان يجمع الحركات الممكنة:
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < columns; ++j)
        {
            if (board[i][j] == BLANK && is_valid_cell(i, j)) // لو المربع فاضي
            {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves; // بيرجع كل الحركات الممكنة
}




// ==================== DiamondGameMinimaxPlayer ====================

// أقصى عدد حركات قدام الـ AI يفكر فيها (كل ما يزيد بيبقى أذكى بس أبطأ)
static constexpr int MAX_DEPTH = 3;

DiamondGameMinimaxPlayer::DiamondGameMinimaxPlayer(std::string name, char symbol) // بيجهز لاعب الـ AI باسمه ورمزه
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {} // بينادي constructor الأب ويديله الاسم والرمز ونوع AI، وstd::move بتنقل الاسم من غير نسخ

char DiamondGameMinimaxPlayer::opponent_symbol() const // بترجع رمز الخصم
{
    return (this->symbol == 'X') ? 'O' : 'X'; // لو رمزي X يبقى الخصم O، ولو غير كده يبقى X
}

int DiamondGameMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const // بتحسب قيمة الوضع الحالي؛ depth = العمق، is_maximizing = هل الدور على الـ AI
{
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI); // لاعب وهمي بنفس رمزي عشان أسأل اللوحة عنه
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN); // لاعب وهمي بنفس رمز الخصم

    if (sim_board.is_win(self_probe)) return 10 - depth; // لو الـ AI كسب نرجّع قيمة موجبة (وكل ما الفوز أقرب كان أحسن)
    if (sim_board.is_win(opp_probe)) return depth - 10; // لو الخصم كسب نرجّع قيمة سالبة (وكل ما الخسارة أقرب كانت أسوأ)
    if (sim_board.is_draw(self_probe)) return 0; // اللوحة مليانة ومحدش كسب يبقى تعادل بصفر

    if (depth >= MAX_DEPTH) return 0; // وصلنا لأقصى عمق نفكر فيه ومحدش كسب لسه، نعتبرها متعادلة ونوقف

    if (is_maximizing) // دور الـ AI: عايز أكبر نتيجة
    {
        int best_score = std::numeric_limits<int>::min(); // نبدأ بأصغر رقم عشان أي نتيجة تكسبه

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) // نلف على كل حركات الـ AI الممكنة
        {
            sim_board.update_board(move); // ننفذ الحركة على النسخة الوهمية
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false)); // نشوف رد الخصم (دوره)، ونحتفظ بأكبر نتيجة
            sim_board.undo_move(move); // نمسح الحركة عشان نجرب اللي بعدها على لوحة نضيفة
        }
        return best_score; // نرجّع أحسن نتيجة للـ AI
    }
    else // دور الخصم: عايز أقل نتيجة (أسوأ حاجة للـ AI)
    {
        int best_score = std::numeric_limits<int>::max(); // نبدأ بأكبر رقم عشان أي نتيجة تصغّره

        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) // نلف على كل حركات الخصم الممكنة
        {
            sim_board.update_board(move); // ننفذ حركة الخصم على النسخة الوهمية
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true)); // نشوف رد الـ AI (دوره)، ونحتفظ بأقل نتيجة
            sim_board.undo_move(move); // نمسح الحركة ونرجّع اللوحة زي ما كانت
        }
        return best_score; // نرجّع أسوأ نتيجة للـ AI (أحسن اختيار للخصم)
    }
}

std::optional<bgf::Move<char>> DiamondGameMinimaxPlayer::choose_move() // الدالة اللي الـ engine بينادي عليها عشان الـ AI يختار حركته
{
    const bgf::Board<char>* board = this->get_board_ptr(); // نجيب مؤشر اللوحة الحقيقية
    if (!board) return std::nullopt; // لو مفيش لوحة يبقى مفيش حركة

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone(); // نعمل نسخة من اللوحة عشان نجرب عليها من غير ما نبوّظ اللعبة الحقيقية
    if (!sim_board) return std::nullopt; // لو النسخ فشل نوقف

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol); // كل الحركات المتاحة للـ AI
    if (candidates.empty()) return std::nullopt; // لو مفيش حركات متاحة نوقف

    int best_score = std::numeric_limits<int>::min(); // أحسن نتيجة لحد دلوقتي (بتبدأ أصغر رقم)
    std::optional<bgf::Move<char>> best_move = std::nullopt; // أحسن حركة لسه ماتحددتش

    for (const auto& move : candidates) // نجرب كل حركة متاحة
    {
        sim_board->update_board(move); // ننفذها على النسخة الوهمية
        int score = minimax(*sim_board, 0, false); // نحسب قيمتها، والدور بعدها على الخصم (false) والعمق يبدأ من 0
        sim_board->undo_move(move); // نرجّع النسخة زي ما كانت

        if (score > best_score) // لو الحركة دي أحسن من أحسن حركة قبلها
        {
            best_score = score; // نحفظ نتيجتها
            best_move = move; // ونحفظ الحركة نفسها
        }
    }

    return best_move; // نرجّع أحسن حركة، والـ engine هينفذها
}



// ==================== DiamondGameConsoleUI ====================

DiamondGameConsoleUI::DiamondGameConsoleUI()
    : bgf::ConsoleUI<char>(3) {} // ده عرض المربع في الطباعة

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondGameConsoleUI::setup_players() // تجهيز مصفوفة اللاعبين
{
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> // دالة بتجهز بيانات كل لاعب
        {

            std::string name = prompt_player_name(label); // بتطلب اسم اللاعب
            bgf::PlayerType type = prompt_player_type(label); // (بتطلب نوع اللاعب (إنسان ولا كمبيوتر

            switch (type)
            {

            case bgf::PlayerType::RANDOM: // لو اللاعب كمبيوتر عشوائي
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol); // بتعمل أوبجكت للكمبيوتر العشوائي

            case bgf::PlayerType::AI: // لو اللاعب AI
                return std::make_shared<DiamondGameMinimaxPlayer>(name, symbol);// بتعمل أوبجكت لل AI

            case bgf::PlayerType::HUMAN: // لو اللاعب إنسان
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

std::optional<bgf::Move<char>> DiamondGameConsoleUI::get_human_move(const bgf::Player<char>& player) // اللاعب اللي عليه الدور بيختار حركته
{
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() // بتعرض اسم اللاعب اللي عليه الدور
        << "), enter x and y (0 to 6): ";


    // لو فيه غلط في اختيار الصف والعمود
    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {

        std::cin.clear();  // بتصلح حالة الإدخال عشان ميحصلش إيرور
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');// بتمسح الكلام الغلط اللي في الإدخال
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }


    return bgf::Move<char>(x, y, player.get_symbol()); // بترجع الحركة اللي اللاعب اختارها
}
