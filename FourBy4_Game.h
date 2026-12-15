#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourBy4Board : public bgf::Board<char>
{
private:
    static constexpr char BLANK = ' ';

public:
    FourBy4Board();

    bool update_board(const bgf::Move<char>&move)override;
    bool is_win(const bgf::Player<char>&player) const override;
    bool is_draw(const bgf::Player<char>&player) const override;
    bool undo_move(const bgf::Move<char>&move)override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone()const override;

};

class FourBy4MinimaxPlayer : public bgf::Player<char>
{
private:
    static constexpr int MAX_DEPTH = 6;// it is a XO we dont it think for 1000DEPTH

    char opponent_symbol() const;
    int evaluate_board(const bgf::Board<char>& sim_board) const; //if it dont find the win give the better move
    int minimax(bgf::Board<char>& sim_board,int depth,int alpha, int beta, bool is_maximizing) const;//alpha,beta to faster the run if it find that the way have worst ans. it dont contuen

public:
    FourBy4MinimaxPlayer(std::string name,char symbol);
    
    std::optional<bgf::Move<char>> choose_move() override;
};

class FourBy4ConsoleUI : public bgf::ConsoleUI<char> 
{
public:
    FourBy4ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>,2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>&player) override;
};
