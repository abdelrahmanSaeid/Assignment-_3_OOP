#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// ده كلاس البورد:
class  DiamondGameBoard : public bgf::Board<char>
{

private:
	static constexpr char BLANK = '-';

	int directions[4][2] = 
	{ 
     { 0, 1 }
	,{ 1, 0 }
	,{ 1, 1 }
	,{ 1, -1 }
	};

public:
	DiamondGameBoard();


	// دوال اللاعب العادي:
	bool update_board(const bgf::Move<char>& move) override;
	bool is_win(const bgf::Player<char>& player) const override;
	bool is_draw(const bgf::Player<char>& player) const override;
	bool is_valid_cell(int x, int y) const ;
	
	int count_line(int x, int y, int dx, int dy, char s) const; // الدالة const ممنوع تنادي على دالة مش const. (I mean into is_win)
	
	
	// هنستخدمهم بعدين للـ AI:

   bool undo_move(const bgf::Move<char>& move) override;
   std::unique_ptr<bgf::Board<char>> clone() const override; // بياخد نسخة من البورد
	std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; // بيشوف الأماكن الفاضية عشان يلعب فيها
};


// ده كلاس الـ AI:
	class DiamondGameMinimaxPlayer : public bgf::Player<char> // وارث من كلاس اللاعب الأساسي
	{
	private:
		char opponent_symbol() const; // بيتوقع رمز اللاعب التاني عشان يحسب رد فعله
		int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const; // بيعمل بورد وهمي يجرب فيه عشان يلاقي أحسن خطة للمكسب

	public:
		DiamondGameMinimaxPlayer(std::string name, char symbol); // الكونستراكتور بتاع الـ AI

		std::optional<bgf::Move<char>> choose_move() override; // الـ AI بيختار الحركة بتاعته في دوره
	}; 




	// ده كلاس الـ UI اللي بيتعامل مع اليوزر:
class DiamondGameConsoleUI : public bgf::ConsoleUI<char>
{
public:
	DiamondGameConsoleUI();
	std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
	std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};


