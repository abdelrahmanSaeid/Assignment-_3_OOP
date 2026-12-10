#ifndef FIVE_BY_FIVE_GAME_H
#define FIVE_BY_FIVE_GAME_H

#include "BoardGame_Framework.h"
#include <vector>
#include <string>
#include <memory>
#include <array>
#include <optional>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

public:
    FiveByFiveBoard();

    int count_three_in_a_row(char sym) const;
    int count_two_in_a_row(char sym) const;

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class FiveByFiveAIPlayer : public bgf::Player<char> {
private:
    int max_depth;
    int evaluate(const FiveByFiveBoard& board, char ai_sym, char opp_sym) const;
    int minimax(FiveByFiveBoard& board, int depth, int alpha, int beta,
                bool is_maximizing, char ai_sym, char opp_sym) const;

public:
    FiveByFiveAIPlayer(std::string name, char symbol, int depth = 3);
    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif // FIVE_BY_FIVE_GAME_H
