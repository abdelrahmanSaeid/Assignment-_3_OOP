#include "Pyramid_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>
using namespace std;


//=====================PyramidBoard================

PyramidBoard::PyramidBoard():
    bgf::Board<char>(3,5,BLANK){
    board[0][0] = BLOCKED;
    board[0][1] = BLOCKED;
    board[0][3] = BLOCKED;
    board[0][4] = BLOCKED;
    board[1][0] = BLOCKED;
    board[1][4] = BLOCKED;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if(!in_bounds(x,y)|| board[x][y] != BLANK )
    {return false;}

    board[x][y]=sym;
    n_moves ++;
    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player)const
{
    char s= player.get_symbol();

    if(board[0][2]==s && board[1][2]==s && board[2][2]==s)
    {return true;}

    if(board[0][2]==s && board[1][1]==s && board[2][0]==s)
    {return true;}

    if(board[0][2]==s && board[1][3]==s && board[2][4]==s)
    {return true;}

    if(board[1][1]==s && board[1][2]==s && board[1][3]==s)
    {return true;}

    if(board[2][0]==s && board[2][1]==s && board[2][2]==s)
    {return true;}

    if(board[2][1]==s && board[2][2]==s && board[2][3]==s)
    {return true;}

    if(board[2][2]==s && board[2][3]==s && board[2][4]==s)
    {return true;}

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>&player)const
{
    return n_moves ==9 && !is_win(player);
}

vector <bgf::Move<char>> PyramidBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    
    for(int i=0;i<rows;i++)
    {
        for(int j=0;j<columns;j++)
        {
            if(board[i][j]==BLANK)
            {moves.push_back(bgf::Move<char>(i,j,symbol));}
        }
    }
    return moves;
}

bool PyramidBoard::undo_move(const bgf::Move<char>&move)
{
    int x = move.get_x();
    int y = move.get_y();
    
    if(!in_bounds(x,y) || board[x][y]==BLANK || board[x][y]==BLOCKED)//extre for PyramidGame for dont delet #
        {return false;}

    board[x][y]=BLANK;
    n_moves--;
    return true;
}

unique_ptr<bgf::Board<char>> PyramidBoard::clone() const
    {return make_unique<PyramidBoard>(*this);}

//===================PyramidMinimaxPlayer=================

PyramidMinimaxPlayer::PyramidMinimaxPlayer(string name , char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
    {}

char PyramidMinimaxPlayer::opponent_symbol()const
{
    return (this->symbol=='X') ? 'O' : 'X';
}    

int PyramidMinimaxPlayer::minimax(bgf::Board<char>&sim_board,int depth, bool is_maximizing) const
{
    bgf::Player<char> self_probe(this->name,this->symbol,bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if(sim_board.is_win(self_probe)) 
        {return 10 - depth;}
    if(sim_board.is_win(opp_probe)) 
        {return depth - 10;}
    if(sim_board.is_draw(self_probe)) 
        {return 0;}

    if(is_maximizing)
    {
        int best_score = numeric_limits<int>::min();//the smolist numer in int to start
        for (const auto& move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);
            int score = minimax(sim_board,depth + 1, false);
            best_score = max(best_score,score);
            sim_board.undo_move(move);
        }
    return best_score;
    }
    else 
    {
        int best_score= numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            int score = minimax(sim_board,depth + 1 , true);
            best_score = min(best_score,score);
            sim_board.undo_move(move);
        }
    return best_score;
    }
}

optional<bgf::Move<char>> PyramidMinimaxPlayer::choose_move()
{
    const bgf::Board<char>* board = this->get_board_ptr();
    if(!board) {return nullopt;}

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) {return nullopt;}

    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) {return nullopt;}

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move = nullopt;

    for (const auto& move : candidates)
    {
        sim_board->update_board(move);
        int score = minimax(*sim_board,0,false);
        sim_board->undo_move(move);

        if(score>best_score)
        {
            best_score = score;
            best_move = move;
        }
    }
    
    return best_move;
}




//===================PyramidConsolUI================
PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3){}

array<shared_ptr<bgf::Player<char>>,2> PyramidConsoleUI::setup_players()
{
    string name1 = prompt_player_name("Player X");
    bgf::PlayerType type1 = prompt_player_type("Player X");

    shared_ptr<bgf::Player<char>> p1;
    shared_ptr<bgf::Player<char>> p2;

    if(type1 == bgf::PlayerType::RANDOM)
        {p1 = make_shared<bgf::RandomPlayer<char>>(name1, 'X');}

    else if(type1 == bgf::PlayerType::AI)
        {p1 = make_shared<PyramidMinimaxPlayer>(name1,'X');}

    else 
        {p1= make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);}
    
    string name2 = prompt_player_name("Player O");
    bgf::PlayerType type2 = prompt_player_type("Player O");

    if(type2 == bgf::PlayerType::RANDOM)
        {p2 = make_shared<bgf::RandomPlayer<char>>(name2, 'O');}

    else if(type2 == bgf::PlayerType::AI)
        {p2 = make_shared<PyramidMinimaxPlayer>(name2,'O');}

    else 
        {p2= make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);}
    
    return {p1,p2};
}

optional<bgf::Move<char>> PyramidConsoleUI::get_human_move(const bgf::Player<char>&player)
{
    int x,y;
    cout<< player.get_name() << '(' << player.get_symbol()<<"), enter row (0-2) and colum (0-4):";
    while (!(cin>>x>>y) || x<0 || x>2 || y<0 || y>4)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout<< "Invalid input. row from (0-2) and colum form(0-4): ";
    }
    return bgf::Move<char>(x,y,player.get_symbol());
}