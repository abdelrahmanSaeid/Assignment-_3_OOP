#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <set>

 constexpr int ODD_PLAYER = 1; 
 constexpr int EVEN_PLAYER = 2;

// ده كلاس البورد:
class  NumericalGameBoard : public bgf::Board<int> 
{

private:
	static constexpr int BLANK = 0; 

public:
	NumericalGameBoard();


	// دوال اللاعب العادي:
	bool update_board(const bgf::Move<int>& move) override; 
	bool is_win(const bgf::Player<int>& player) const override; 
	bool is_draw(const bgf::Player<int>& player) const override;

	std::set<int> usedNumbers;

	// هنستخدمهم بعدين للـ AI:

   //bool undo_move(const bgf::Move<int>& move) override;
   //std::unique_ptr<bgf::Board<int>> clone() const override; // بياخد نسخة من البورد
   std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override; // بيشوف الأماكن الفاضية عشان يلعب فيها
};


/* ده كلاس الـ AI:
	class NumericalGameMinimaxPlayer : public bgf::Player<int> // وارث من كلاس اللاعب الأساسي
	{
	private:
		int opponent_symbol() const; // بيتوقع رمز اللاعب التاني عشان يحسب رد فعله
		int minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const; // بيعمل بورد وهمي يجرب فيه عشان يلاقي أحسن خطة للمكسب
	
	public:
		NumericalGameMinimaxPlayer(std::string name, int symbol); // الكونستراكتور بتاع الـ AI
		
		std::optional<bgf::Move<int>> choose_move() override; // الـ AI بيختار الحركة بتاعته في دوره
	}; */




// ده كلاس الـ UI اللي بيتعامل مع اليوزر:
class NumericalGameConsoleUI : public bgf::ConsoleUI<int>  
{
public:
	NumericalGameConsoleUI(); 
	std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override; 
	std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
