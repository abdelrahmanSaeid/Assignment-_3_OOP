#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>
#include <set>

 constexpr int ODD_PLAYER = 1; // 3lshan nfara2 ben "symbol" bta3t hwet el player(hoa 1 wla 2 , w "symbol" bta3t el rkam elle e5taro 
 constexpr int EVEN_PLAYER = 2; //satren el la5bata fe el .cpp: player.get_symbol()-> هوية اللاعب  w move.get_symbol()-> الرقم المكتوب

//da class el board:
class  NumericalGameBoard : public bgf::Board<int>  // bna5od board mn eldoctor
{

private:
	static constexpr int BLANK = 10; // bn2ol en el moraba3 el fadi hoa elle mktob feh 10
	std::set<int> usedNumbers; // h5azen fiha el arkam el mosta5dama, el rakam elle et7at fiha mynf3sh nst5dmo tani

public:
	NumericalGameBoard(); // basic constructor , bygahiz el board el fadya


	// for human players:
	bool update_board(const bgf::Move<int>& move) override;  // bya5od 7araka gdeda
	bool is_win(const bgf::Player<int>& player) const override; // llta7akok mn el macsab , const m3naha en el method de byshof el bord bs msh by3dl 7aga
	bool is_draw(const bgf::Player<int>& player) const override; // llta7akok mn el ta3adol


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
class NumericalGameConsoleUI : public bgf::ConsoleUI<int>  // bna5do mn eldoctor, llso2al 3n el ism w el no3
{
public:
	NumericalGameConsoleUI(); // basic constructor , bygahiz el board el fadya

	std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override; // bngahiz array fiha m3lomat el 2 players
	std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
	// "optional" y3ni momkn yt7arak w momkn la2 3lshan momkn elmorab3at tkon 5lst mathalan, w hina bna5od tafasil el 7araka bta3t el player
};
