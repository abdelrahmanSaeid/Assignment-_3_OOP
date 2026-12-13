#include "Word_Game.h"
#include <fstream>
#include <cctype>
#include <cstdlib>
#include <ctime>
#include <limits>
#include <iostream>
#include <algorithm>

// ================= كلاس البورد (WordBoard) =================

// الكونستراكتور: بيجهز بورد 3 في 3 فاضي، وبيحمل ملف القاموس
WordBoard::WordBoard(const std::string& dict_file) : bgf::Board<char>(3, 3, BLANK) {
    static bool seeded = false;
    if (!seeded) {
        std::srand(static_cast<unsigned int>(std::time(nullptr)));
        seeded = true;
    }
    load_dictionary(dict_file);
}

// بيقرأ ملف القاموس وياخد الكلمات اللي من 3 حروف بس ويحولها لـ Capital
void WordBoard::load_dictionary(const std::string& filename) {
    std::ifstream file(filename);
    std::string word;
    while (file >> word) {
        if (word.size() == 3) {
            for (char& ch : word) {
                ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
            }
            dictionary.insert(word);
        }
    }
}

// بيتأكد هل الكلمة دي موجودة في القاموس ولا لأ
bool WordBoard::is_valid_word(const std::string& word) const {
    return dictionary.find(word) != dictionary.end();
}

// بيلف على الصفوف والأعمدة والأقطار يشوف هل اتكونت كلمة صح من 3 حروف
bool WordBoard::has_winning_word() const {
    // 1. الصفوف (أفقي)
    for (int r = 0; r < 3; ++r) {
        if (board[r][0] != BLANK && board[r][1] != BLANK && board[r][2] != BLANK) {
            std::string w = { board[r][0], board[r][1], board[r][2] };
            if (is_valid_word(w)) return true;
        }
    }

    // 2. الأعمدة (رأسي)
    for (int c = 0; c < 3; ++c) {
        if (board[0][c] != BLANK && board[1][c] != BLANK && board[2][c] != BLANK) {
            std::string w = { board[0][c], board[1][c], board[2][c] };
            if (is_valid_word(w)) return true;
        }
    }

    // 3. القطر الرئيسي (\)
    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK) {
        std::string d1 = { board[0][0], board[1][1], board[2][2] };
        if (is_valid_word(d1)) return true;
    }

    // 4. القطر العكسي (/)
    if (board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK) {
        std::string d2 = { board[0][2], board[1][1], board[2][0] };
        if (is_valid_word(d2)) return true;
    }

    return false;
}

// بينفذ النقلة على البورد (يحط الحرف في الخانة لو فاضية)
bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    char letter = move.get_symbol();
    if (std::isalpha(static_cast<unsigned char>(letter))) {
        letter = static_cast<char>(std::toupper(static_cast<unsigned char>(letter)));
    } else {
        // لو جاي رمز مش حرف (زي RandomPlayer اللي بيبعت '1' أو '2')، نختارله حرف عشوائي A-Z
        letter = static_cast<char>('A' + (std::rand() % 26));
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

// بيرجع في النقلة ويمسح الحرف (عشان الـ AI يجرب احتمالات)
bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK || n_moves <= 0) {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& /*player*/) const {
    return has_winning_word();
}

bool WordBoard::is_lose(const bgf::Player<char>& /*player*/) const {
    return false;
}

bool WordBoard::is_draw(const bgf::Player<char>& /*player*/) const {
    return (n_moves == 9) && !has_winning_word();
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

// ================= كلاس اللاعب الذكي (نسخة مختصرة وقوية) =================

WordAIPlayer::WordAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

// بتجرب الـ 26 حرف في كل خانة فاضية وتشوف لو فيه نقلة تكسب فوراً
std::vector<bgf::Move<char>> WordAIPlayer::find_winning_moves(WordBoard& board) const {
    std::vector<bgf::Move<char>> winners;
    const auto& mat = board.get_board_matrix();

    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (mat[r][c] != ' ') continue;
            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                bgf::Move<char> m(r, c, ch);
                board.update_board(m);
                if (board.is_win(*this)) winners.push_back(m);
                board.undo_move(m);
            }
        }
    }
    return winners;
}

// بتحسب البورد ده يقدر يكوّن كام كلمة صح من القاموس (تقييم قوة الوضع)
int WordAIPlayer::count_potential_words(const WordBoard& board) const {
    const auto& mat = board.get_board_matrix();
    const auto& dict = board.get_dictionary();
    int total = 0;

    auto score_line = [&](char a, char b, char c) {
        int filled = (a != ' ') + (b != ' ') + (c != ' ');
        if (filled == 0 || filled == 3) return;

        int matches = 0;
        for (const auto& w : dict) {
            if ((a == ' ' || w[0] == a) && (b == ' ' || w[1] == b) && (c == ' ' || w[2] == c))
                ++matches;
        }
        // لو الخط ناقصه حرف واحد وبيكمل كلمات كتير، نديله وزن أعلى
        total += (filled == 2) ? (matches * 10) : (matches * 2);
    };

    for (int r = 0; r < 3; ++r) score_line(mat[r][0], mat[r][1], mat[r][2]);
    for (int c = 0; c < 3; ++c) score_line(mat[0][c], mat[1][c], mat[2][c]);
    score_line(mat[0][0], mat[1][1], mat[2][2]);
    score_line(mat[0][2], mat[1][1], mat[2][0]);

    return total;
}

// بتختار أحسن خانة وأحسن حرف
std::optional<bgf::Move<char>> WordAIPlayer::choose_move() {
    const auto* base_board = dynamic_cast<const WordBoard*>(this->get_board_ptr());
    if (!base_board) return std::nullopt;

    auto sim_ptr = base_board->clone();
    auto* sim_board = dynamic_cast<WordBoard*>(sim_ptr.get());
    if (!sim_board) return std::nullopt;

    // 1. لو فيه نقلة تكسب حالاً، العبها فوراً
    auto wins = find_winning_moves(*sim_board);
    if (!wins.empty()) return wins[0];

    // 2. لو البورد فاضي، العب أحسن حرف افتتاحي في السنتر (1,1)
    if (sim_board->get_n_moves() == 0) return bgf::Move<char>(1, 1, 'A');

    const auto& mat = sim_board->get_board_matrix();
    const std::string letters = "EAIOUTSRNLCDPMHGBFYWKVXZJQ"; // مترتبين من الأكثر شيوعاً للأقل
    bgf::Move<char> best_move(0, 0, 'E');
    int best_score = std::numeric_limits<int>::min();

    // بنجرب كل خانة فاضية مع كل حرف ونقيم النتيجة
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (mat[r][c] != ' ') continue;

            for (char ch : letters) {
                bgf::Move<char> m(r, c, ch);
                sim_board->update_board(m);

                // نشوف النقلة دي هتعمل إيه: هل بتدي الخصم مكسب؟ ولا بتفتحلنا فرص كتير؟
                int opp_wins = static_cast<int>(find_winning_moves(*sim_board).size());
                int pos_bonus = (r == 1 && c == 1) ? 50 : ((r != 1 && c != 1) ? 25 : 10);

                // لو النقلة بتخلي الخصم يكسب في دوره الجاي، نديها عقوبة ضخمة (-100000)
                int score = (opp_wins > 0)
                    ? (-100000 - opp_wins * 1000)
                    : (count_potential_words(*sim_board) + pos_bonus);

                sim_board->undo_move(m);

                if (score > best_score) {
                    best_score = score;
                    best_move = m;
                }
            }
        }
    }
    return best_move;
}

// ================= كلاس الشاشة (WordConsoleUI) =================

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = { '1', '2' };

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1);
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        } else if (type == bgf::PlayerType::AI) {
            players[i] = std::make_shared<WordAIPlayer>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    char letter;
    std::cout << player.get_name() << ", enter row (0-2), column (0-2), and a letter (A-Z): ";
    if (!(std::cin >> r >> c >> letter)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    if (!std::isalpha(static_cast<unsigned char>(letter))) {
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, static_cast<char>(std::toupper(static_cast<unsigned char>(letter))));
}
