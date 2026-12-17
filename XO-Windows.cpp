#define NOMINMAX
#define _WIN32_WINNT 0x0600
#include <windows.h>
#include <commctrl.h>
#include <memory>
#include <string>
#include <variant>
#include <vector>
#include <array>
#include <functional>
#include <algorithm>
#include <cctype>
#include <cstdlib>

#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "Memory_TicTacToe.h"
#include "NumericalGame.h"
#include "MisereGame.h"
#include "SUS_Game.h"
#include "Pyramid_Game.h"
#include "FourBy4_Game.h"
#include "FourInARow_Game.h"
#include "DiamondGame.h"
#include "Infinity_Game.h"

// ==================== باليتة الألوان (Dark Gaming Theme) ====================
enum : COLORREF {
    CLR_BG     = RGB(20, 23, 34),    // لون خلفية النافذة الرئيسية (كحلي غامق جداً)
    CLR_PANEL  = RGB(30, 35, 52),    // لون خلفية المربعات وشريط الحالة (أفتح درجة)
    CLR_HOVER  = RGB(45, 52, 76),    // لون الزرار أو المربع لما الماوس يقف عليه
    CLR_BORDER = RGB(58, 66, 94),    // لون الإطار الخارجي للزراير والمربعات
    CLR_BTN    = RGB(35, 40, 58),    // اللون الافتراضي لزراير التحكم
    CLR_ACTIVE = RGB(59, 130, 246),  // اللون الأزرق للزرار النشط حالياً (زي وضع اللعب المختار)
    CLR_ACCENT = RGB(16, 185, 129),  // اللون الأخضر لما الـ AI يكون هو اللي هيبدأ الأول
    CLR_TEXT   = RGB(241, 245, 249), // لون الكتابة العادية (أبيض مائل للرمادي الفاتح)
    CLR_X      = RGB(255, 77, 109),  // لون رمز X وحرف S (أحمر وردي مميز)
    CLR_O      = RGB(0, 229, 255),   // لون رمز O وحرف U (سماوي لامع)
    CLR_GOLD   = RGB(255, 209, 102)  // لون ذهبي لرسالة الدور والأرقام والحروف وتحديد القطعة
};

// ==================== تعريف أنواع البيانات والمتغيرات العامة ====================
enum class OppMode { SMART = 1, RANDOM = 2, LOCAL = 3 }; // أوضاع اللعب: ذكاء اصطناعي، عشوائي، أو لاعبين محلي
using AnyEngine = std::variant<std::unique_ptr<bgf::GameEngine<char>>, std::unique_ptr<bgf::GameEngine<int>>>; // نوع موحد يشيل محرك حروف أو أرقام

// هيكل بيوصف بيانات كل لعبة عشان تتسجل في القائمة بسطر واحد
struct GameDef {
    std::string title;   // اسم اللعبة اللي بيظهر في القائمة المنسدلة
    int rows, cols;      // عدد الصفوف والأعمدة (من 3x3 لحد 7x7)
    char inputMode;      // نوع الإدخال: 0 = كليك بس، 'C' = حرف، 'N' = رقم، 'M' = تحريك قطعة (4x4)، 'D' = معين (Diamond)
    std::function<AnyEngine(OppMode, bool, const std::string&, const std::string&)> build; // دالة بتبني محرك اللعبة باللاعبين
};

// مقابض (Handles) لكل عناصر الواجهة الرسومية عشان نقدر نتحكم فيها ونحدثها
HWND g_cells[7][7];                                                      // مصفوفة أزرار شبكة اللعب (أقصى مقاس 7x7 لـ Diamond)
HWND g_gameDrop, g_modeBtns[4], g_status, g_lbl, g_input;                // القائمة المنسدلة، أزرار الوضع، شريط الحالة، وخانة الإدخال
HWND g_p1Lbl, g_p1Name, g_p2Lbl, g_p2Name;                               // خانات وأسماء اللاعب الأول واللاعب التاني
HFONT g_fntUI, g_fntStat, g_fntCell;                                     // الخطوط المستخدمة: خط الأزرار، خط الحالة، وخط رموز المربعات المتغير
HBRUSH g_brBG, g_brPanel;                                                // فرش التلوين لخلفية النافذة وخلفية المربعات
AnyEngine g_game;                                                        // الكائن اللي شايل اللعبة الشغالة حالياً
std::vector<GameDef> g_games;                                            // القائمة اللي متخزن فيها تعريفات كل الألعاب
int g_idx = 0, g_rows = 3, g_cols = 3, g_hover = -1, g_selR = -1, g_selC = -1; // رقم اللعبة، أبعادها، الزرار الملموس، والقطعة المتحددة في 4x4
int g_cellFntH = 38;                                                     // ارتفاع خط رموز المربعات الحالي (بيتغير مع تكبير النافذة)
OppMode g_mode = OppMode::SMART;                                         // وضع اللعب الحالي (افتراضياً ضد Smart AI)
bool g_human1st = true;                                                  // هل الإنسان هو اللي بيبدأ الدور الأول؟

// دالة بتقرأ النص المكتوب جوه مربع نص (Edit Box)، ولو فاضي بترجع الاسم الافتراضي
std::string GetTxt(HWND h, const char* def) {
    char b[32] = {}; GetWindowTextA(h, b, 32); // بتسحب النص من عنصر الواجهة وتخزنه في مصفوفة حروف
    return b[0] ? b : def;                      // لو أول حرف مش فاضي بترجع النص، غير كده بترجع الاسم الافتراضي
}

// دالة قالب (Template) بتبني محرك أي لعبة بتستخدم حروف (char) بطريقة موحدة ومنظمة
template <typename MakeBrd, typename MakeAI>
AnyEngine MakeCharGame(OppMode md, bool h1, const std::string& n1, const std::string& n2, char s1, char s2, MakeBrd makeBrd, MakeAI makeAI) {
    bool loc = (md == OppMode::LOCAL); // هل الوضع لاعبين ضد بعض على نفس الجهاز؟
    auto pA = std::make_shared<bgf::Player<char>>(n1, s1, bgf::PlayerType::HUMAN);              // تجهيز اللاعب الأول البشري
    auto pB = std::make_shared<bgf::Player<char>>(loc ? n2 : n1, s2, bgf::PlayerType::HUMAN);   // تجهيز اللاعب التاني البشري (لو موجود)
    auto cpu = [&](char s) -> std::shared_ptr<bgf::Player<char>> {                              // دالة داخلية بتعمل لاعب الكمبيوتر حسب الوضع
        if (md == OppMode::SMART) return makeAI("Smart AI", s);                                 // لو ذكي، بتبني الـ Minimax AI الخاص باللعبة
        return std::make_shared<bgf::RandomPlayer<char>>("Random CPU", s);                      // لو عشوائي، بتبني لاعب عشوائي من الفريمورك
    };
    std::array<std::shared_ptr<bgf::Player<char>>, 2> arr; // مصفوفة اللاعبين الاتنين اللي هياخدها المحرك
    if (loc) arr = {pA, pB};                               // لاعبين بشريين ضد بعض
    else if (h1) arr = {pA, cpu(s2)};                      // الإنسان بيلعب الأول والكمبيوتر التاني
    else arr = {cpu(s1), pB};                              // الكمبيوتر بيلعب الأول والإنسان التاني
    return std::make_unique<bgf::GameEngine<char>>(makeBrd(), arr, nullptr); // إنشاء وإرجاع محرك اللعبة جاهز للتشغيل
}

// ==================== تسجيل الألعاب في القائمة (11 لعبة) ====================
void RegisterGames() {
    g_games = std::vector<GameDef>{
        // 1. لعبة X-O العادية
        { "1. Classic X-O (3x3)", 3, 3, 0, [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'X', 'O',
                [] { return std::make_shared<XOBoard>(); }, [](auto n, char s) { return std::make_shared<XOMinimaxPlayer>(n, s); });
        }},
        // 2. لعبة X-O على بورد 5x5 (بعمق تفكير 3 للـ AI)
        { "2. 5x5 X-O", 5, 5, 0, [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'X', 'O',
                [] { return std::make_shared<FiveByFiveBoard>(); }, [](auto n, char s) { return std::make_shared<FiveByFiveAIPlayer>(n, s, 3); });
        }},
        // 3. لعبة الكلمات (بتحتاج قاموس dic.txt وحرف من اللاعب في كل دور)
        { "3. Word X-O", 3, 3, 'C', [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, '1', '2',
                [] { return std::make_shared<WordBoard>("dic.txt"); }, [](auto n, char s) { return std::make_shared<WordAIPlayer>(n, s); });
        }},
        // 4. لعبة الذاكرة (الرموز بتختفي بعد ما تتلعب)
        { "4. Memory X-O", 3, 3, 0, [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'X', 'O',
                [] { return std::make_shared<MemoryTicTacToeBoard>(); }, [](auto n, char s) { return std::make_shared<MemoryTicTacToeAIPlayer>(n, s); });
        }},
        // 5. لعبة الأرقام (محرك من نوع int: لاعب 1 أرقام فردية ولاعب 2 أرقام زوجية)
        { "5. Numerical X-O", 3, 3, 'N', [](OppMode m, bool h, const std::string& n1, const std::string& n2) -> AnyEngine {
            bool loc = (m == OppMode::LOCAL);
            auto pA = std::make_shared<bgf::Player<int>>(n1, 1, bgf::PlayerType::HUMAN);
            auto pB = std::make_shared<bgf::Player<int>>(loc ? n2 : n1, 2, bgf::PlayerType::HUMAN);
            auto cpu = [&](int s) { return std::make_shared<bgf::RandomPlayer<int>>(m == OppMode::SMART ? "Smart AI" : "Random CPU", s); };
            auto arr = loc ? std::array<std::shared_ptr<bgf::Player<int>>, 2>{pA, pB}
                           : (h ? std::array<std::shared_ptr<bgf::Player<int>>, 2>{pA, cpu(2)} : std::array<std::shared_ptr<bgf::Player<int>>, 2>{cpu(1), pB});
            return std::make_unique<bgf::GameEngine<int>>(std::make_shared<NumericalGameBoard>(), arr, nullptr);
        }},
        // 6. لعبة Misere X-O (اللي بيعمل 3 في صف بيخسر)
        { "6. Misere X-O", 3, 3, 0, [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'X', 'O',
                [] { return std::make_shared<MisereGameBoard>(); }, [](auto n, char s) { return std::make_shared<MisereGameMinimaxPlayer>(n, s); });
        }},
        // 7. لعبة SUS (تجميع كلمة S-U-S)
        { "7. SUS X-O", 3, 3, 0, [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'S', 'U',
                [] { return std::make_shared<SUSBoard>(); }, [](auto n, char s) { return std::make_shared<bgf::RandomPlayer<char>>(n, s); });
        }},
        // 8. لعبة الهرم (3 صفوف في 5 أعمدة، والمربعات المحظورة '#' بتختفي)
        { "8. Pyramid X-O", 3, 5, 0, [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'X', 'O',
                [] { return std::make_shared<PyramidBoard>(); }, [](auto n, char s) { return std::make_shared<bgf::RandomPlayer<char>>(n, s); });
        }},
        // 9. لعبة تحريك القطع 4x4 (مع Minimax AI)
        { "9. 4x4 Moving X-O", 4, 4, 'M', [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'X', 'O',
                [] { return std::make_shared<FourBy4Board>(); }, [](auto n, char s) { return std::make_shared<FourBy4MinimaxPlayer>(n, s); });
        }},
        // 10. لعبة Connect 4 (6 صفوف في 7 أعمدة)
        { "10. Four-in-a-Row", 6, 7, 0, [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'X', 'O',
                [] { return std::make_shared<FourInARowBoard>(); }, [](auto n, char s) { return std::make_shared<bgf::RandomPlayer<char>>(n, s); });
        }},
        // 11. لعبة المعين Diamond X-O (شبكة 7x7 على شكل معين مع Minimax AI)
        { "11. Diamond X-O", 7, 7, 'D', [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'X', 'O',
                [] { return std::make_shared<DiamondGameBoard>(); }, [](auto n, char s) { return std::make_shared<DiamondGameMinimaxPlayer>(n, s); });
        }},
        // 12. لعبة Infinity X-O (شبكة 3x3 بتمسح أقدم حركة بعد 6 حركات)
        { "12. Infinity X-O (3x3)", 3, 3, 0, [](OppMode m, bool h, const std::string& n1, const std::string& n2) {
            return MakeCharGame(m, h, n1, n2, 'X', 'O',
                [] { return std::make_shared<InfinityBoard>(); }, [](auto n, char s) { return std::make_shared<bgf::RandomPlayer<char>>(n, s); });
        }}
    };
}

// ==================== دالة إعادة توزيع وتكبير العناصر مع حجم النافذة ====================
void LayoutUI(HWND hwnd) {
    RECT rc; GetClientRect(hwnd, &rc);
    int W = std::max(510, (int)rc.right);
    int H = std::max(450, (int)rc.bottom);

    // توسيط شريط الأدوات العلوي بعرض ثابت أنيق 484 بكسل في نص الشاشة
    int barW = 484, bx = (W - barW) / 2;
    SetWindowPos(g_gameDrop, nullptr, bx, 14, barW, 360, SWP_NOZORDER);

    int mx[4] = { 0, 123, 246, 369 }, mw[4] = { 117, 117, 117, 115 };
    for (int i = 0; i < 4; ++i)
        SetWindowPos(g_modeBtns[i], nullptr, bx + mx[i], 58, mw[i], 34, SWP_NOZORDER);

    SetWindowPos(g_p1Lbl,  nullptr, bx,       100, 90,  28, SWP_NOZORDER);
    SetWindowPos(g_p1Name, nullptr, bx + 92,  100, 140, 28, SWP_NOZORDER);
    SetWindowPos(g_p2Lbl,  nullptr, bx + 250, 100, 75,  28, SWP_NOZORDER);
    SetWindowPos(g_p2Name, nullptr, bx + 330, 100, 154, 28, SWP_NOZORDER);

    SetWindowPos(g_status, nullptr, bx,       138, 320, 32, SWP_NOZORDER);
    SetWindowPos(g_lbl,    nullptr, bx + 330, 138, 75,  32, SWP_NOZORDER);
    SetWindowPos(g_input,  nullptr, bx + 410, 138, 74,  32, SWP_NOZORDER);

    // حساب مقاس المربعات ديناميكياً ليملى المساحة المتاحة ويتوسّط أفقياً ورأسياً
    int topY = 186, padX = 24, padB = 20, gap = 7;
    int availW = W - 2 * padX;
    int availH = H - topY - padB;
    int szW = (availW - (g_cols - 1) * gap) / g_cols;
    int szH = (availH - (g_rows - 1) * gap) / g_rows;
    int sz = std::max(36, std::min(szW, szH)); // مقاس المربع يتكبر ويتصغر مع النافذة
    int step = sz + gap;
    int gw = g_cols * step - gap;
    int gh = g_rows * step - gap;
    int sx = (W - gw) / 2;
    int sy = topY + std::max(0, (availH - gh) / 2);

    // تحديث حجم خط رموز X و O ليتناسب مع مقاس المربعات بعد التكبير
    int newFntH = std::max(22, (int)(sz * 0.62));
    if (newFntH != g_cellFntH) {
        g_cellFntH = newFntH;
        if (g_fntCell) DeleteObject(g_fntCell);
        g_fntCell = CreateFontA(g_cellFntH, 0, 0, 0, FW_EXTRABOLD, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI");
    }

    bool isDiamond = (g_games[g_idx].inputMode == 'D');
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (r < g_rows && c < g_cols) {
                char txt[8] = {}; GetWindowTextA(g_cells[r][c], txt, 8);
                bool hideCell = (txt[0] == '#') || (isDiamond && txt[0] == '\0');
                SetWindowPos(g_cells[r][c], nullptr, sx + c * step, sy + r * step, sz, sz,
                    SWP_NOZORDER | (hideCell ? SWP_HIDEWINDOW : SWP_SHOWWINDOW));
                InvalidateRect(g_cells[r][c], nullptr, FALSE);
            } else {
                ShowWindow(g_cells[r][c], SW_HIDE);
            }
        }
    }
    InvalidateRect(hwnd, nullptr, FALSE);
}

// ==================== دالة الرسم المخصص للأزرار ومربعات اللعب ====================
void DrawBtn(LPDRAWITEMSTRUCT d) {
    HDC hdc = d->hDC; RECT rc = d->rcItem; int id = d->CtlID; // سحب أداة الرسم وأبعاد الزرار ورقمه التعريفي (ID)
    SetBkMode(hdc, TRANSPARENT);                               // جعل خلفية النص شفافة عشان متغطيش على لون الزرار
    char txt[64] = {}; GetWindowTextA(d->hwndItem, txt, 64);   // قراءة النص اللي هيتكتب جوه الزرار أو المربع

    bool cell = (id >= 100);                                   // لو الـ ID من 100 وطالع يبقى ده مربع في البورد مش زرار تحكم
    bool hov  = (id == g_hover);                               // هل الماوس واقف على العنصر ده دلوقتي؟
    bool act  = (id >= 1 && id <= 3 && id == (int)g_mode);     // هل ده زرار وضع اللعب المختار حالياً؟
    bool sel  = (cell && g_selR != -1 && id == 100 + g_selR * 7 + g_selC); // هل دي القطعة المتحددة حالياً في لعبة 4x4؟

    // تحديد لون تعبئة الزرار ولون الإطار الخارجي حسب حالته
    COLORREF fill = cell ? (hov ? CLR_HOVER : CLR_PANEL) : (id == 4 ? (g_human1st ? CLR_BTN : CLR_ACCENT) : (act ? CLR_ACTIVE : (hov ? CLR_HOVER : CLR_BTN)));
    COLORREF brd  = sel ? CLR_GOLD : ((id == 4 && !g_human1st) ? CLR_ACCENT : (act ? CLR_ACTIVE : CLR_BORDER));

    FillRect(hdc, &rc, g_brBG); // مسح خلفية المستطيل بلون النافذة قبل رسم الزوايا الدائرية
    HBRUSH br = CreateSolidBrush(fill); // إنشاء فرشة بلون التعبئة المختار
    HPEN pen  = CreatePen(PS_SOLID, (sel || act || (id == 4 && !g_human1st)) ? 2 : 1, brd); // سمك الإطار 2 لو نشط أو محدد، و 1 لو عادي
    auto ob = SelectObject(hdc, br), op = SelectObject(hdc, pen); // تفعيل الفرشة والقلم وحفظ القدام عشان نرجعهم
    int rad = cell ? std::max(12, (int)((rc.right - rc.left) * 0.18)) : 12;
    RoundRect(hdc, rc.left + 1, rc.top + 1, rc.right - 1, rc.bottom - 1, rad, rad); // رسم مستطيل بزوايا دائرية ناعمة
    DeleteObject(SelectObject(hdc, ob)); DeleteObject(SelectObject(hdc, op)); // مسح الفرشة والقلم من الذاكرة لمنع تسريب الذاكرة

    // تحديد لون النص: ذهبي للأرقام/الحروف، أحمر لـ X و S، سماوي لـ O و U، وأبيض لباقي الأزرار
    bool isSpec = (g_games[g_idx].inputMode == 'C' || g_games[g_idx].inputMode == 'N');
    COLORREF tc = (cell && txt[0] > ' ') ? (isSpec ? CLR_GOLD : (txt[0] == 'X' || txt[0] == 'S') ? CLR_X : CLR_O) : CLR_TEXT;
    SetTextColor(hdc, tc); // تطبيق لون النص
    auto of = SelectObject(hdc, cell ? g_fntCell : g_fntUI); // اختيار الخط الكبير للمربعات أو الخط العادي للأزرار
    DrawTextA(hdc, txt, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE); // كتابة النص في منتصف الزرار بالضبط أفقياً ورأسياً
    SelectObject(hdc, of); // إرجاع الخط القديم
}

// ==================== تحديث شاشة اللعبة وحالتها بعد كل حركة ====================
void UpdateScreen(HWND hwnd) {
    bool over = false; std::string msg; // متغيرات لمعرفة هل اللعبة خلصت ورسالة الحالة اللي هتتعرض
    bool isDiamond = (g_games[g_idx].inputMode == 'D'); // هل اللعبة الحالية هي Diamond؟
    std::visit([&](auto& eng) { // فتح الـ variant سواء كان محرك char أو محرك int
        if (!eng) return; // لو المحرك فاضي اخرج بأمان
        const auto b = eng->get_board().get_display_matrix(); // سحب مصفوفة الرموز الحالية من البورد
        over = (eng->get_status() != bgf::GameStatus::IN_PROGRESS); // التأكد هل اللعبة لسه شغالة ولا انتهت بفوز أو تعادل
        for (int r = 0; r < g_rows; ++r) // المرور على كل صفوف البورد
            for (int c = 0; c < g_cols; ++c) { // المرور على كل أعمدة البورد
                // تحويل رمز الخانة لنص: لو char ناخده كحرف، ولو int نحوله لرقم (ولو 0 نخليه فاضي)
                std::string t = std::is_same_v<std::decay_t<decltype(eng)>, std::unique_ptr<bgf::GameEngine<char>>>
                    ? std::string(1, b[r][c]) : (b[r][c] ? std::to_string(b[r][c]) : " ");
                // في لعبة Diamond: المربعات اللي بره المعين بتكون ' ' فبنخفيها، واللي جوه المعين بتكون '-' فبنعرضها فاضية " "
                bool hideCell = (t == "#") || (isDiamond && t == " ");
                std::string disp = hideCell ? "" : ((isDiamond && t == "-") ? " " : t);
                SetWindowTextA(g_cells[r][c], disp.c_str()); // تحديث النص المكتوب جوه مربع الشاشة
                ShowWindow(g_cells[r][c], hideCell ? SW_HIDE : SW_SHOW); // إظهار المربعات الصالحة وإخفاء اللي بره الشكل
                InvalidateRect(g_cells[r][c], nullptr, FALSE); // إجبار الويندوز يعيد رسم المربع ده فوراً
            }
        const auto& cur = eng->get_current_player(); // جلب بيانات اللاعب اللي عليه الدور دلوقتي
        // تجهيز رسالة الشريط: لو اللعبة خلصت نعرض النتيجة، ولو شغالة نعرض اسم اللاعب اللي عليه الدور
        msg = over ? ("  " + eng->get_status_message())
                   : ("  Turn: " + cur.get_name() + (g_games[g_idx].inputMode == 'N' ? (cur.get_symbol() == 1 ? " (Odd 1-9)" : " (Even 2-8)") : ""));
    }, g_game);

    SetWindowTextA(g_status, msg.c_str()); InvalidateRect(g_status, nullptr, TRUE); // تحديث نص ولون شريط الحالة
    SetWindowTextA(g_modeBtns[3], g_human1st ? "1st: Human" : "1st: AI / CPU"); // تحديث نص زرار مين يبدأ الأول
    EnableWindow(g_modeBtns[3], g_mode != OppMode::LOCAL); // تعطيل زرار (مين يبدأ الأول) لو بنلعب لاعبين محلي
    for (HWND h : g_modeBtns) InvalidateRect(h, nullptr, FALSE); // إعادة رسم أزرار الأوضاع الأربعة لتحديث ألوانها
    if (over) MessageBoxA(hwnd, msg.c_str() + 2, "Game Over", MB_OK | MB_ICONINFORMATION); // إظهار رسالة منبثقة بالنتيجة النهائية عند انتهاء اللعبة
}

// ==================== تهيئة وبدء لعبة جديدة ====================
void StartGame(HWND hwnd, int idx, OppMode md, bool h1st) {
    g_idx = idx; g_mode = md; g_human1st = h1st; g_selR = g_selC = -1; // حفظ الإعدادات وتصفير تحديد القطعة
    const auto& def = g_games[idx]; // جلب تعريف اللعبة المختارة من القائمة
    g_rows = def.rows; g_cols = def.cols; // تحديث عدد الصفوف والأعمدة

    bool loc = (md == OppMode::LOCAL); // هل الوضع لاعبين محلي؟
    SetWindowTextA(g_p1Lbl, loc ? "P1 Name:" : "Your Name:"); // تغيير تسمية اللاعب الأول حسب الوضع
    ShowWindow(g_p2Lbl, loc ? SW_SHOW : SW_HIDE); ShowWindow(g_p2Name, loc ? SW_SHOW : SW_HIDE); // إظهار خانة اسم اللاعب التاني في وضع 2 Players فقط

    bool needBox = (def.inputMode == 'C' || def.inputMode == 'N'); // هل اللعبة بتحتاج مربع كتابة (حرف أو رقم)؟
    ShowWindow(g_lbl, needBox ? SW_SHOW : SW_HIDE); // إظهار كلمة Letter أو Number لو محتاجين إدخال
    ShowWindow(g_input, needBox ? SW_SHOW : SW_HIDE); // إظهار مربع الكتابة لو محتاجين إدخال
    SetWindowTextA(g_lbl, def.inputMode == 'C' ? "Letter:" : "Number:"); // تحديد النص التوضيحي لمربع الإدخال
    SetWindowTextA(g_input, ""); // تفريغ مربع الإدخال مع بداية كل لعبة

    // بناء محرك اللعبة الجديد بأسماء اللاعبين المكتوبة في الخانات
    g_game = def.build(md, h1st, GetTxt(g_p1Name, loc ? "Player 1" : "You"), GetTxt(g_p2Name, "Player 2"));
    if (!loc && !h1st) std::visit([](auto& e) { if (e) e->step_ai(); }, g_game); // لو الـ AI هو اللي بيبدأ الأول، خليه يلعب حركته فوراً

    UpdateScreen(hwnd);
    LayoutUI(hwnd); // توزيع المربعات وتكبيرها على قد مقاس النافذة الحالي
}

// ==================== دالة مراقبة حركة الماوس (Hover Effect) ====================
LRESULT CALLBACK HoverProc(HWND h, UINT m, WPARAM w, LPARAM l, UINT_PTR, DWORD_PTR) {
    if (m == WM_MOUSEMOVE && g_hover != GetDlgCtrlID(h)) { // لو الماوس دخل على زرار جديد
        g_hover = GetDlgCtrlID(h); InvalidateRect(h, nullptr, FALSE); // سجل رقمه وأعد رسمه بلون الـ Hover
        TRACKMOUSEEVENT t = { sizeof(t), TME_LEAVE, h, 0 }; TrackMouseEvent(&t); // اطلب من الويندوز ينبهنا أول ما الماوس يخرج من الزرار
    } else if (m == WM_MOUSELEAVE && g_hover == GetDlgCtrlID(h)) { // لو الماوس خرج من الزرار
        g_hover = -1; InvalidateRect(h, nullptr, FALSE); // الغي التحديد وأعد رسم الزرار بلونه الطبيعي
    }
    return DefSubclassProc(h, m, w, l); // تمرير باقي رسائل الويندوز لمعالج الزرار الافتراضي
}

// ==================== المعالج الرئيسي لأحداث ورسائل النافذة ====================
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) { // بتتنفذ مرة واحدة لحظة إنشاء النافذة
        RegisterGames(); // تسجيل كل الألعاب في القائمة
        g_brBG = CreateSolidBrush(CLR_BG); g_brPanel = CreateSolidBrush(CLR_PANEL); // إنشاء فرش الألوان الأساسية
        auto mkFnt = [](int h, int w) { return CreateFontA(h, 0, 0, 0, w, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, "Segoe UI"); }; // دالة صغيرة لإنشاء الخطوط بجودة ClearType
        g_fntUI = mkFnt(16, FW_SEMIBOLD); g_fntStat = mkFnt(19, FW_BOLD); g_fntCell = mkFnt(g_cellFntH, FW_EXTRABOLD); // إنشاء الخطوط التلاتة

        // إنشاء القائمة المنسدلة (ComboBox) وملؤها بأسماء الألعاب المسجلة
        g_gameDrop = CreateWindowA("COMBOBOX", "", WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL, 20, 14, 484, 360, hwnd, (HMENU)10, nullptr, nullptr);
        SendMessageA(g_gameDrop, WM_SETFONT, (WPARAM)g_fntStat, 1); // تطبيق الخط على القائمة المنسدلة
        for (const auto& g : g_games) SendMessageA(g_gameDrop, CB_ADDSTRING, 0, (LPARAM)g.title.c_str()); // إضافة اسم كل لعبة للقائمة
        SendMessageA(g_gameDrop, CB_SETCURSEL, 0, 0); // اختيار أول لعبة افتراضياً

        // دالة صغيرة لإنشاء زرار مخصص الرسم وتفعيل تأثير الماوس عليه
        auto mkBtn = [&](const char* t, DWORD st, int x, int y, int w, int h, int id) {
            HWND b = CreateWindowA("BUTTON", t, st | WS_CHILD | BS_OWNERDRAW, x, y, w, h, hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
            SetWindowSubclass(b, HoverProc, 0, 0); return b;
        };

        // إنشاء أزرار التحكم الأربعة (Smart AI, Random CPU, 2 Players, 1st: Human)
        const char* mNames[4] = { "Smart AI", "Random CPU", "2 Players", "1st: Human" };
        int mx[4] = { 20, 143, 266, 389 }, mw[4] = { 117, 117, 117, 115 };
        for (int i = 0; i < 4; ++i) g_modeBtns[i] = mkBtn(mNames[i], WS_VISIBLE, mx[i], 58, mw[i], 34, 1 + i);

        // إنشاء خانات إدخال أسماء اللاعبين وتسمياتهم
        g_p1Lbl  = CreateWindowA("STATIC", "Your Name:", WS_VISIBLE | WS_CHILD | SS_CENTERIMAGE, 20, 100, 90, 28, hwnd, nullptr, nullptr, nullptr);
        g_p1Name = CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 112, 100, 140, 28, hwnd, (HMENU)201, nullptr, nullptr);
        g_p2Lbl  = CreateWindowA("STATIC", "P2 Name:", WS_CHILD | SS_CENTERIMAGE, 270, 100, 75, 28, hwnd, nullptr, nullptr, nullptr);
        g_p2Name = CreateWindowA("EDIT", "", WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 350, 100, 154, 28, hwnd, (HMENU)202, nullptr, nullptr);

        // إنشاء شريط الحالة ومربع الإدخال الخاص بألعاب الحروف والأرقام
        g_status = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD | SS_CENTERIMAGE, 20, 138, 320, 32, hwnd, nullptr, nullptr, nullptr);
        g_lbl    = CreateWindowA("STATIC", "", WS_CHILD | SS_CENTERIMAGE, 350, 138, 75, 32, hwnd, nullptr, nullptr, nullptr);
        g_input  = CreateWindowA("EDIT", "", WS_CHILD | WS_BORDER | ES_CENTER | ES_UPPERCASE, 430, 138, 74, 32, hwnd, nullptr, nullptr, nullptr);

        // تطبيق الخطوط على كل النصوص ومربعات الإدخال
        for (HWND h : { g_p1Lbl, g_p1Name, g_p2Lbl, g_p2Name, g_lbl }) SendMessageA(h, WM_SETFONT, (WPARAM)g_fntUI, 1);
        SendMessageA(g_status, WM_SETFONT, (WPARAM)g_fntStat, 1); SendMessageA(g_input, WM_SETFONT, (WPARAM)g_fntStat, 1);
        // إنشاء الـ 49 زرار بتوع شبكة اللعب (7 صفوف × 7 أعمدة، بأرقام ID من 100 إلى 148)
        for (int r = 0; r < 7; ++r) for (int c = 0; c < 7; ++c) g_cells[r][c] = mkBtn(" ", 0, 0, 0, 80, 80, 100 + r * 7 + c);

        StartGame(hwnd, 0, OppMode::SMART, true); // بدء أول لعبة تلقائياً عند فتح البرنامج
        return 0;
    }
    if (msg == WM_SIZE && wParam != SIZE_MINIMIZED) { // عند تكبير أو تصغير النافذة أعد توزيع المربعات وتكبيرها
        LayoutUI(hwnd);
        return 0;
    }
    if (msg == WM_GETMINMAXINFO) { // تحديد أقل حجم مسموح للنافذة عشان العناصر متدخلش في بعض
        auto* mmi = (MINMAXINFO*)lParam;
        mmi->ptMinTrackSize.x = 535;
        mmi->ptMinTrackSize.y = 580;
        return 0;
    }
    if (msg == WM_ERASEBKGND) { // مسح خلفية النافذة بنعومة بدون تقطيع أثناء السحب والتكبير
        RECT rc; GetClientRect(hwnd, &rc);
        FillRect((HDC)wParam, &rc, g_brBG);
        return 1;
    }
    if (msg == WM_DRAWITEM) { DrawBtn((LPDRAWITEMSTRUCT)lParam); return TRUE; } // استدعاء دالة الرسم المخصص لكل زرار
    if (msg == WM_CTLCOLORSTATIC || msg == WM_CTLCOLOREDIT) { // تلوين خلفيات ونصوص النصوص الثابتة ومربعات الكتابة بالوضع الليلي
        HDC hdc = (HDC)wParam; bool p = (msg == WM_CTLCOLOREDIT || (HWND)lParam == g_status);
        SetTextColor(hdc, ((HWND)lParam == g_p1Name || (HWND)lParam == g_p2Name) ? CLR_TEXT : (p ? CLR_GOLD : CLR_TEXT));
        SetBkColor(hdc, p ? CLR_PANEL : CLR_BG); return (INT_PTR)(p ? g_brPanel : g_brBG);
    }
    if (msg == WM_COMMAND) { // التعامل مع أي كليك على زرار أو تغيير في القائمة أو الكتابة
        int id = LOWORD(wParam); // استخراج رقم العنصر اللي حصل عليه الحدث
        if (id == 10 && HIWORD(wParam) == CBN_SELCHANGE) StartGame(hwnd, (int)SendMessageA(g_gameDrop, CB_GETCURSEL, 0, 0), g_mode, g_human1st); // تغيير اللعبة من القائمة
        if (id >= 1 && id <= 3) StartGame(hwnd, g_idx, (OppMode)id, g_human1st); // تغيير وضع اللعب (Smart / Random / 2 Players)
        if (id == 4 && g_mode != OppMode::LOCAL) StartGame(hwnd, g_idx, g_mode, !g_human1st); // تبديل مين يبدأ الأول (الإنسان ولا AI)
        if ((id == 201 || id == 202) && HIWORD(wParam) == EN_CHANGE) UpdateScreen(hwnd); // تحديث الاسم على الشاشة لحظة بلحظة أثناء الكتابة

        if (id >= 100 && id <= 148) { // لو اللاعب ضغط على مربع من مربعات البورد
            bool over = false; std::visit([&](auto& e) { if (e) over = (e->get_status() != bgf::GameStatus::IN_PROGRESS); }, g_game);
            if (over) return 0; // لو اللعبة انتهت تجاهل أي ضغطة على البورد
            int r = (id - 100) / 7, c = (id - 100) % 7; // حساب رقم الصف والعمود من رقم الزرار
            char buf[8] = {}; GetWindowTextA(g_input, buf, 8); // قراءة الحرف أو الرقم المكتوب في مربع الإدخال (إن وجد)

            // الحالة الأولى: اللعبة بتشتغل بمحرك حروف (char)
            if (auto* ce = std::get_if<std::unique_ptr<bgf::GameEngine<char>>>(&g_game)) {
                char sym = (*ce)->get_current_player().get_symbol(); // الرمز الافتراضي للاعب الحالي (X, O, S, U)
                // حالة خاصة للعبة 4x4 Moving X-O: أول كليك يحدد قطعتك، وتاني كليك يحركها للمربع الفاضي المجاور
                if (g_games[g_idx].inputMode == 'M') {
                    char cellTxt[4] = {}; GetWindowTextA(g_cells[r][c], cellTxt, 4);
                    if (cellTxt[0] == sym) { // لو ضغط على قطعة من قطعه يحددها باللون الذهبي (أو يلغي تحديدها)
                        g_selR = (g_selR == r && g_selC == c) ? -1 : r;
                        g_selC = (g_selR == -1) ? -1 : c;
                        UpdateScreen(hwnd); return 0;
                    }
                    if (g_selR != -1 && (*ce)->submit_move(bgf::Move<char>(r, c, sym, g_selR, g_selC))) {
                        g_selR = g_selC = -1; (*ce)->step_ai(); UpdateScreen(hwnd);
                    }
                    return 0;
                }
                if (g_games[g_idx].inputMode == 'C') { // لو اللعبة هي Word X-O اللي بتطلب حرف من اللاعب
                    if (!std::isalpha((unsigned char)buf[0])) { MessageBoxA(hwnd, "Type a letter (A-Z) first!", "Input Needed", MB_OK); return 0; }
                    sym = (char)std::toupper((unsigned char)buf[0]); // تحويل الحرف المدخل إلى Capital
                }
                // إرسال الحركة للمحرك: لو صحيحة، نمسح مربع الإدخال، نخلي الـ AI يلعب رده، ونحدث الشاشة
                if ((*ce)->submit_move(bgf::Move<char>(r, c, sym))) { SetWindowTextA(g_input, ""); (*ce)->step_ai(); UpdateScreen(hwnd); }
            }
            // الحالة التانية: اللعبة بتشتغل بمحرك أرقام (int) زي Numerical X-O
            else if (auto* ie = std::get_if<std::unique_ptr<bgf::GameEngine<int>>>(&g_game)) {
                int num = std::atoi(buf), s = (*ie)->get_current_player().get_symbol(); // تحويل النص لرقم ومعرفة رقم اللاعب (1 فردي، 2 زوجي)
                bool ok = (s == 1 && num >= 1 && num <= 9 && num % 2 != 0) || (s == 2 && num >= 2 && num <= 8 && num % 2 == 0); // التحقق من صحة الرقم
                if (!ok) { MessageBoxA(hwnd, s == 1 ? "Enter an ODD number (1,3,5,7,9)!" : "Enter an EVEN number (2,4,6,8)!", "Invalid", MB_OK); return 0; }
                // إرسال الرقم للمحرك: لو صحيح ومش متكرر، نخلي الـ AI يلعب ونحدث الشاشة
                if ((*ie)->submit_move(bgf::Move<int>(r, c, num))) { SetWindowTextA(g_input, ""); (*ie)->step_ai(); UpdateScreen(hwnd); }
                else MessageBoxA(hwnd, "Cell occupied or number used!", "Invalid Move", MB_OK);
            }
        }
        return 0;
    }
    if (msg == WM_DESTROY) { DeleteObject(g_brBG); DeleteObject(g_brPanel); DeleteObject(g_fntUI); DeleteObject(g_fntStat); DeleteObject(g_fntCell); PostQuitMessage(0); return 0; } // تنظيف الفرش والخطوط وإغلاق البرنامج بأمان
    return DefWindowProcA(hwnd, msg, wParam, lParam); // تمرير أي رسائل تانية لمعالج الويندوز الافتراضي
}

// ==================== نقطة بداية البرنامج (WinMain) ====================
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nShow) {
    // تسجيل كلاس النافذة في نظام الويندوز وتحديد معالج الرسائل وشكل مؤشر الماوس (يد) ولون الخلفية
    WNDCLASSA wc = { 0, WindowProc, 0, 0, hInst, nullptr, LoadCursor(nullptr, IDC_HAND), CreateSolidBrush(CLR_BG), nullptr, "BGWin" };
    RegisterClassA(&wc);
    // إنشاء النافذة الرئيسية مع دعم التكبير والتصغير وسحب الحواف (WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN)
    HWND hwnd = CreateWindowA("BGWin", "Board Games Arena", WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, CW_USEDEFAULT, 560, 650, nullptr, nullptr, hInst, nullptr);
    ShowWindow(hwnd, nShow); // إظهار النافذة على الشاشة
    // حلقة استقبال الرسائل (Message Loop) اللي بتخلي البرنامج شغال ومستجيب للماوس والكيبورد
    MSG msg; while (GetMessageA(&msg, nullptr, 0, 0)) { TranslateMessage(&msg); DispatchMessage(&msg); }
    return 0;
}
