#include "FiveByFive_Game.h"
#include <limits>
#include <iostream>
#include <algorithm>

// ================= FiveByFiveBoard =================

FiveByFiveBoard::FiveByFiveBoard() : bgf::Board<char>(5, 5, BLANK) {}

int FiveByFiveBoard::count_three_in_a_row(char sym) const {
    int count = 0;

    // 1. صفوف (أفقي)
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym)
                ++count;
        }
    }

    // 2. أعمدة (رأسي)
    for (int c = 0; c < 5; ++c) {
        for (int r = 0; r <= 2; ++r) {
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym)
                ++count;
        }
    }

    // 3. أقطار رئيسية (\)
    for (int r = 0; r <= 2; ++r) {
        for (int c = 0; c <= 2; ++c) {
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym)
                ++count;
        }
    }

    // 4. أقطار عكسية (/)
    for (int r = 0; r <= 2; ++r) {
        for (int c = 2; c < 5; ++c) {
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym)
                ++count;
        }
    }

    return count;
}

int FiveByFiveBoard::count_two_in_a_row(char sym) const {
    int threats = 0;
    auto check_window = [&](char a, char b, char c) {
        int s = (a == sym) + (b == sym) + (c == sym);
        int bl = (a == BLANK) + (b == BLANK) + (c == BLANK);
        if (s == 2 && bl == 1) ++threats;
    };

    for (int r = 0; r < 5; ++r)
        for (int c = 0; c <= 2; ++c)
            check_window(board[r][c], board[r][c + 1], board[r][c + 2]);

    for (int c = 0; c < 5; ++c)
        for (int r = 0; r <= 2; ++r)
            check_window(board[r][c], board[r + 1][c], board[r + 2][c]);

    for (int r = 0; r <= 2; ++r)
        for (int c = 0; c <= 2; ++c)
            check_window(board[r][c], board[r + 1][c + 1], board[r + 2][c + 2]);

    for (int r = 0; r <= 2; ++r)
        for (int c = 2; c < 5; ++c)
            check_window(board[r][c], board[r + 1][c - 1], board[r + 2][c - 2]);

    return threats;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= 24) {
        return false;
    }
    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y) || board[x][y] == BLANK || n_moves <= 0) {
        return false;
    }
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(my_sym) > count_three_in_a_row(opp_sym);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(my_sym) < count_three_in_a_row(opp_sym);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < 24) return false;
    char my_sym = player.get_symbol();
    char opp_sym = (my_sym == 'X') ? 'O' : 'X';
    return count_three_in_a_row(my_sym) == count_three_in_a_row(opp_sym);
}

std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= 24) return moves;
    for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}

// ================= FiveByFiveAIPlayer =================

FiveByFiveAIPlayer::FiveByFiveAIPlayer(std::string name, char symbol, int depth)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), max_depth(depth) {}

int FiveByFiveAIPlayer::evaluate(const FiveByFiveBoard& board, char ai_sym, char opp_sym) const {
    int ai_three = board.count_three_in_a_row(ai_sym);
    int opp_three = board.count_three_in_a_row(opp_sym);

    if (board.get_n_moves() >= 24) {
        if (ai_three > opp_three) return 10000 + (ai_three - opp_three) * 100;
        if (ai_three < opp_three) return -10000 - (opp_three - ai_three) * 100;
        return 0;
    }

    int ai_two = board.count_two_in_a_row(ai_sym);
    int opp_two = board.count_two_in_a_row(opp_sym);

    return (ai_three * 100 + ai_two * 12) - (opp_three * 120 + opp_two * 15);
}

int FiveByFiveAIPlayer::minimax(FiveByFiveBoard& board, int depth, int alpha, int beta,
                                bool is_maximizing, char ai_sym, char opp_sym) const {
    if (depth == 0 || board.get_n_moves() >= 24) {
        return evaluate(board, ai_sym, opp_sym);
    }

    char current_sym = is_maximizing ? ai_sym : opp_sym;
    auto moves = board.get_valid_moves(current_sym);

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& m : moves) {
            board.update_board(m);
            int val = minimax(board, depth - 1, alpha, beta, false, ai_sym, opp_sym);
            board.undo_move(m);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break; // Alpha-Beta Cutoff
        }
        return best;
    } else {
        int best = std::numeric_limits<int>::max();
        for (const auto& m : moves) {
            board.update_board(m);
            int val = minimax(board, depth - 1, alpha, beta, true, ai_sym, opp_sym);
            board.undo_move(m);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break; // Alpha-Beta Cutoff
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move() {
    const auto* base_board = dynamic_cast<const FiveByFiveBoard*>(this->get_board_ptr());
    if (!base_board) return std::nullopt;

    // نأخذ نسخة قابلة للتعديل عشان نعمل عليها simulate من غير ما نأثر على البورد الأصلي
    auto sim_ptr = base_board->clone();
    auto* sim_board = dynamic_cast<FiveByFiveBoard*>(sim_ptr.get());
    if (!sim_board) return std::nullopt;

    char ai_sym = this->symbol;
    char opp_sym = (ai_sym == 'X') ? 'O' : 'X';

    auto moves = sim_board->get_valid_moves(ai_sym);
    if (moves.empty()) return std::nullopt;

    // ترتيب النقلات بحيث يبدأ بالخانات الأقرب لمنتصف البورد (2,2) لتسريع القص
    std::sort(moves.begin(), moves.end(), [](const bgf::Move<char>& a, const bgf::Move<char>& b) {
        int dist_a = std::abs(a.get_x() - 2) + std::abs(a.get_y() - 2);
        int dist_b = std::abs(b.get_x() - 2) + std::abs(b.get_y() - 2);
        return dist_a < dist_b;
    });

    int best_val = std::numeric_limits<int>::min();
    bgf::Move<char> best_move = moves[0];
    int alpha = std::numeric_limits<int>::min();
    int beta = std::numeric_limits<int>::max();

    for (const auto& m : moves) {
        sim_board->update_board(m);
        int move_val = minimax(*sim_board, max_depth - 1, alpha, beta, false, ai_sym, opp_sym);
        sim_board->undo_move(m);

        if (move_val > best_val) {
            best_val = move_val;
            best_move = m;
        }
        alpha = std::max(alpha, best_val);
    }

    return best_move;
}

// ================= FiveByFiveConsoleUI =================

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}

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
            players[i] = std::make_shared<FiveByFiveAIPlayer>(name, symbols[i], 3);
        } else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0-4): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
