#include "FiveByFive_Game.h"
#include <limits>
#include <iostream>
#include <algorithm>

// ================= كلاس البورد (FiveByFiveBoard) =================

// الكونستراكتور: بيجهز البورد بمقاس 5 في 5 وبيملاه خانات فاضية (BLANK)
FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

// الدالة دي بتعد كام "3 رموز ورا بعض" اللاعب قدر يجمعهم في كل الاتجاهات
int FiveByFiveBoard::count_three_in_a_row(char sym) const {
    int count = 0;

    // 1. بنلف على الصفوف (أفقي) ونشوف كل 3 خانات جنب بعض
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym)
                ++count;
        }
    }

    // 2. بنلف على الأعمدة (رأسي) ونشوف كل 3 خانات فوق بعض
    for (int c = 0; c < 5; ++c) {
        for (int r = 0; r <= 2; ++r) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym)
                ++count;
        }
    }

    // 3. بنلف على الأقطار الرئيسية (\)
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym)
                ++count;
        }
    }

    // 4. بنلف على الأقطار العكسية (/)
    for (int r = 0; r <= 2; ++r) {
        for (int c = 2; c < 5; ++c) {
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym)
                ++count;
        }
    }

    return count; // بيرجع إجمالي النقط اللي اللاعب جمعها
}

// الدالة دي بتساعد الـ AI: بتعد الفرص اللي فيها رمزين من نفس النوع وخانة فاضية (يعني ناقصلها نقلة وتبقى 3)
int FiveByFiveBoard::count_two_in_a_row(char sym) const {
    int threats = 0;

    // دالة صغيرة (Lambda) بتفحص أي 3 خانات: لو 2 منهم نفس الرمز وواحدة فاضية بتزود العداد
    auto check_window = [&](char a, char b, char c) {
        int s = (a == sym) + (b == sym) + (c == sym);
        int bl = (a == BLANK) + (b == BLANK) + (c == BLANK);
        if (s == 2 && bl == 1) ++threats;
    };

    // فحص الصفوف
    for (int r = 0; r < 5; ++r)
        for (int c = 0; c <= 2; ++c)
            check_window(board[r][c], board[r][c + 1], board[r][c + 2]);

    // فحص الأعمدة
    for (int c = 0; c < 5; ++c)
        for (int r = 0; r <= 2; ++r)
            check_window(board[r][c], board[r + 1][c], board[r + 2][c]);

    // فحص الأقطار الرئيسية (\)
    for (int r = 0; r <= 2; ++r)
        for (int c = 0; c <= 2; ++c)
            check_window(board[r][c], board[r + 1][c + 1], board[r + 2][c + 2]);

    // فحص الأقطار العكسية (/)
    for (int r = 0; r <= 2; ++r)
        for (int c = 2; c < 5; ++c)
            check_window(board[r][c], board[r + 1][c - 1], board[r + 2][c - 2]);

    return threats;
}

// بتنفذ النقلة على البورد: لو الإحداثيات صح والخانة فاضية ولسه موصلناش لـ 24 نقلة
bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= 24) {
        return false; // نقلة غير مسموحة
    }
    board[x][y] = move.get_symbol(); // بنحط رمز اللاعب في الخانة
    ++n_moves; // بنزود عداد النقلات
    return true;
}

// بترجع في النقلة وتمسحها (دي الـ AI بيستخدمها وهو بيجرب احتمالات في دماغه)
bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK || n_moves <= 0) {
        return false;
    }
    board[x][y] = BLANK; // بنرجع الخانة فاضية تاني
    --n_moves; // بننقص عداد النقلات
    return true;
}

// بنشوف اللاعب كسب ولا لأ: اللعبة بتخلص عند 24 نقلة، واللي نقطته أكتر يكسب
bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false; // لسه اللعبة مخلصتش
    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(my_sym) > count_three_in_a_row(opp_sym);
}

// بنشوف اللاعب خسر ولا لأ (لو نقط الخصم أكتر عند نقلة 24)
bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(my_sym) < count_three_in_a_row(opp_sym);
}

// بنشوف حصل تعادل ولا لأ (لو الاتنين جابوا نفس عدد النقط عند نقلة 24)
bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(my_sym) == count_three_in_a_row(opp_sym);
}

// بترجع لستة بكل الخانات الفاضية المتاحة عشان الكمبيوتر (Random أو AI) يختار منها
std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves; // لو وصلنا 24 مفيش لعب تاني
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

// بتعمل نسخة طبق الأصل من البورد الحالي عشان الـ AI يجرب عليها من غير ما يبوظ البورد الحقيقي
std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

// ================= كلاس اللاعب الذكي (FiveByFiveAIPlayer) =================

// الكونستراكتور: بيجهز الـ AI بالاسم والرمز وعمق التفكير (كام خطوة لقدام)
FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {}

// دالة التقييم: بتحسب البورد الحالي حلو ولا وحش بالنسبة للـ AI وبتديله رقم (سكور)
int FiveByFiveAIPlayer::evaluate(const FiveByFiveBoard& board, char ai_sym, char opp_sym) const {
    int ai_three = board.count_three_in_a_row(ai_sym);
    int opp_three = board.count_three_in_a_row(opp_sym);

    // لو اللعبة خلصت (24 نقلة)، ندي سكور ضخم للمكسب أو خسارة كبيرة لو الخصم كسب
    if (board.get_n_moves() >= 24) {
        if (ai_three > opp_three) return 10000 + (ai_three - opp_three) * 100;
        if (ai_three < opp_three) return -10000 - (opp_three - ai_three) * 100;
        return 0; // تعادل
    }

    // لو اللعبة لسه شغالة: بنحسب النقط الحالية + التهديدات (اتنين في صف)
    int ai_two = board.count_two_in_a_row(ai_sym);
    int opp_two = board.count_two_in_a_row(opp_sym);

    // بنضرب نقط الخصم في وزن أعلى شوية (-120 و -15) عشان الـ AI يركز إنه يقفل على الخصم الأول
    return (ai_three * 100 + ai_two * 12) - (opp_three * 120 + opp_two * 15);
}

// خوارزمية Minimax مع Alpha-Beta Pruning: بتتوقع لعب الخصم وتختار أحسن مسار للمكسب
int FiveByFiveAIPlayer::minimax(FiveByFiveBoard& board, int depth, int alpha, int beta,
                                bool is_maximizing, char ai_sym, char opp_sym) const {
    // شرط التوقف: لو وصلنا لأقصى عمق مسموح أو اللعبة خلصت، نقيّم الوضع ونرجع السكور
    if (depth == 0 || board.get_n_moves() >= 24) {
        return evaluate(board, ai_sym, opp_sym);
    }

    char current_sym = is_maximizing ? ai_sym : opp_sym;
    auto moves = board.get_valid_moves(current_sym);

    if (is_maximizing) {
        // دور الـ AI: بيدور على أعلى سكور ممكن
        int best = std::numeric_limits<int>::min();
        for (const auto& m : moves) {
            board.update_board(m); // جرب النقلة
            int val = minimax(board, depth - 1, alpha, beta, false, ai_sym, opp_sym); // شوف رد الخصم
            board.undo_move(m); // امسح النقلة عشان نجرب غيرها
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break; // قص الفروع (Alpha-Beta Cutoff) لو لقينا إن المسار ده مالوش لازمة
        }
        return best;
    } else {
        // دور الخصم: بنفترض إنه ذكي وهيلعب أحسن نقلة تقلل سكور الـ AI
        int best = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            board.update_board(m); // جرب نقلة الخصم
            int val = minimax(board, depth - 1, alpha, beta, true, ai_sym, opp_sym); // شوف دور الـ AI بعدها
            board.undo_move(m); // امسح النقلة
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break; // قص الفروع لتسريع التفكير
        }
        return best;
    }
}

// الدالة الرئيسية اللي الفريمورك بيناديها لما ييجي دور الـ AI عشان يختار نقلة
std::optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move() {
    // بنجيب البورد الحالي من الفريمورك
    const auto* base_board = dynamic_cast<const FiveByFiveBoard*>(this->get_board_ptr());
    if (!base_board) return std::nullopt;

    // بناخد نسخة قابلة للتعديل عشان نعمل عليها محاكاة (Simulation) من غير ما نأثر على البورد الأصلي
    auto sim_ptr = base_board->clone();
    auto* sim_board = dynamic_cast<FiveByFiveBoard*>(sim_ptr.get());
    if (!sim_board) return std::nullopt;

    char ai_sym = this->symbol;
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    auto moves = sim_board->get_valid_moves(ai_sym);
    if (moves.empty()) return std::nullopt;

    // بنرتب النقلات بحيث يبدأ بالخانات الأقرب لمنتصف البورد (2,2) لأنها أقوى استراتيجياً وبتسرّع القص
    std::sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
        int dist_a = std::abs(a.get_x() - 2) + std::abs(a.get_y() - 2);
        int dist_b = std::abs(b.get_x() - 2) + std::abs(b.get_y() - 2);
        return dist_a < dist_b;
    });

    int best_val = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves[0];
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    // بنلف على كل النقلات المتاحة ونشوف مين فيهم هتجيب أعلى تقييم بعد الحسابات
    for (const auto& m : moves) {
        sim_board->update_board(m);
        int move_val = minimax(*sim_board, max_depth - 1, alpha, beta, false, ai_sym, opp_sym);
        sim_board->undo_move(m);

        if (move_val > best_val) {
            best_val = move_val;
            best_move = m; // سجلنا أحسن نقلة لحد دلوقتي
        }
        alpha = std::max(alpha, best_val);
    }

    return best_move; // بنرجع أحسن نقلة الـ AI استقر عليها
}

// ================= كلاس الشاشة (FiveByFiveConsoleUI) =================

// الكونستراكتور: بيحدد عرض الخانة الواحدة في الطباعة على الشاشة (3 مسافات)
FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

// بتجهز اللاعبين الاتنين: بتسأل على اسم كل لاعب ونوعه (إنسان / ذكاء اصطناعي / عشوائي)
std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + std::string(1, symbols[i]) + ")";
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        } else if (type == bgf::PlayerType::AI) {
            // بنعمل لاعب ذكي بعمق تفكير 3 خطوات لقدام
            players[i] = std::make_shared<FiveByFiveAIPlayer>(name, symbols[i], 3);
        } else {
            // كمبيوتر عشوائي جاهز من الفريمورك
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

// بتطلب من اللاعب البشري يدخل رقم الصف والعمود (من 0 لـ 4) في دوره
std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-4): ";
    if (!(std::cin >> r >> c)) {
        // لو اليوزر دخل حروف بدل أرقام، بننضف الـ cin عشان البرنامج ميهنجش
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
