#pragma once
#include <utility>
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using namespace std;

class MemoryTicTacToeBoard : public bgf::Board<char> {

    // Stores the positions of all moves in order
    
private:
    static constexpr char BLANK = ' ';
    vector<pair<int, int>> move_history;
public:
    MemoryTicTacToeBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    // Return a hidden version for display, while keeping the real marks in board.
    vector<vector<char>> get_display_matrix() const override;

    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class MemoryTicTacToeAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    MemoryTicTacToeAIPlayer(string name, char symbol);
    optional<bgf::Move<char>> choose_move() override;
};

class MemoryTicTacToeConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryTicTacToeConsoleUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
