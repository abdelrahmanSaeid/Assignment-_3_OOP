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

//da class el board:
class  NumericalGameBoard : public bgf::Board<int> 
{

private:
	static constexpr int BLANK = 10; 
	std::set<int> usedNumbers; 

public:
	NumericalGameBoard();


	// for human players:
	bool update_board(const bgf::Move<int>& move) override; 
	bool is_win(const bgf::Player<int>& player) const override; 
	bool is_draw(const bgf::Player<int>& player) const override;


	// hansta5demo ba3den for AI player:

   //bool undo_move(const bgf::Move<int>& move) override;
   //std::unique_ptr<bgf::Board<int>> clone() const override; // hat nos5a mn el board
   //std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override; // byshof el amakn el fadia 3lshan yl3ab
};


/* da class el AI player :
	class NumericalGameMinimaxPlayer : public bgf::Player<int> // bna5od board mn eldoctor
	{
	private:
		int opponent_symbol() const; // byt5yl ramz el player el tany 3lsha ytwk3 rd f3lo
		int minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing) const; // by3ml board fe 5yalo ygrab fiha 3lshan y3ml 5ta llmksab
	
	public:
		NumericalGameMinimaxPlayer(std::string name, int symbol);// da t3reef lel IA player (m3lomato)
		
		std::optional<bgf::Move<int>> choose_move() override; // el AI by5tar 7araka fe doro
	}; */




// da class el UI elle byt3aml m3 el usser:
class NumericalGameConsoleUI : public bgf::ConsoleUI<int>  
{
public:
	NumericalGameConsoleUI(); 

	std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override; 
	std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
