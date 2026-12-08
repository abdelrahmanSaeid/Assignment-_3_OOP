#pragma once

#include "BoardGame_Framework.h" 
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>


// ده كلاس البورد:

class MisereGameBoard : public bgf::Board<char> 
{
private:

    static constexpr char BLANK = ' ';

public:

    MisereGameBoard();

    // دوال اللاعب العادي:
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;


    // هنستخدمهم للـ AI:
    std::unique_ptr<bgf::Board<char>> clone() const override; // بياخد نسخة من البورد
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; // بيشوف الأماكن الفاضية عشان يلعب فيها
};



// ده كلاس الـ AI:
class MisereGameMinimaxPlayer : public bgf::Player<char> // وارث من كلاس اللاعب الأساسي
{
private:

    char opponent_symbol() const; // بيتوقع رمز اللاعب التاني عشان يحسب رد فعله
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const; // بيعمل بورد وهمي يجرب فيه عشان يلاقي أحسن خطة للمكسب


public:

    MisereGameMinimaxPlayer(std::string name, char symbol); // الكونستراكتور بتاع الـ AI

    std::optional<bgf::Move<char>> choose_move() override;// الـ AI بيختار الحركة بتاعته في دوره
};


// ده كلاس الـ UI اللي بيتعامل مع اليوزر:
class MisereGameConsoleUI : public bgf::ConsoleUI<char> 
{
public:

    MisereGameConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

