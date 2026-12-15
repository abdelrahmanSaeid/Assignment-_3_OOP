#include "FourBy4_Game.h"
#include <iostream>
#include <cmath>
#include <limits>
#include <algorithm>

using namespace std;

//============4*4Board============

FourBy4Board::FourBy4Board()
    :bgf::Board<char>(4,4,BLANK){
    board[0][0]='O';
    board[0][1]='X';
    board[0][2]='O';
    board[0][3]='X';
    board[3][0]='X';
    board[3][1]='O';   
    board[3][2]='X';
    board[3][3]='O';
}

bool FourBy4Board::update_board(const bgf::Move<char>&move)
{
    if(!move.has_origin()){return false;}//to chech he chose a real pice dont empty

    int fromX = move.get_from_x().value();//get from return the pice not int so value make it a int
    int fromY = move.get_from_y().value();
    char sym = move.get_symbol();

    if(!in_bounds(fromX,fromY)){return false;}
    if(board[fromX][fromY]!=sym){return false;}

    int toX = move.get_x();
    int toY = move.get_y();

    if(!in_bounds(toX,toY) || board[toX][toY] != BLANK){return false;}
    if(abs(fromX-toX)+abs(fromY-toY)!=1){return false;}// to check the move courrict just row or colum

    board[fromX][fromY]=BLANK;
    board[toX][toY]=sym;
    ++n_moves;//fastr from n_++ becose he need to creat a copy and save old valu befor he add 1 
    return true;
}

bool FourBy4Board::is_win(const bgf::Player<char>&player)const
{
    char s= player.get_symbol();

    for(int i=0;i<4;i++)                     //ROW const
    {
        for(int j=0;j<2;j++)
        {
            if(board[i][j]==s &&board[i][j+1]==s && board[i][j+2]==s )
                {return true;}
        }
    }

    for(int i=0;i<4;i++)                     //COLUM const
    {
        for(int j=0;j<2;j++)
        {
            if(board[j][i]==s &&board[j+1][i]==s && board[j+2][i]==s )
                {return true;}
        }
    }

    for(int r=0;r<2;r++)                    // diam ||
    {
        for(int c=0;c<2;c++)
        {
            if(board[r][c]==s && board[r+1][c+1]==s && board[r+2][c+2]==s)
                {return true;}
        }
    }

    for(int  r=0;r<2;r++)
    {
        for(int c=2;c<4;c++)                // diam //
        {
            if(board[r][c]==s &&board[r+1][c-1]==s && board[r+2][c-2]==s)
                {return true;}
        }
    }

    return false;

}

bool FourBy4Board::is_draw(const bgf::Player<char>&player) const
{
    return n_moves >51 && !is_win(player);
}

vector<bgf::Move<char>> FourBy4Board::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;
    const int Rr[4]={-1,1,0,0};//4 possipol move for all pice
    const int Cc[4]={0,0,-1,1};

    for(int origR=0;origR<=3;origR++)
    {
        for(int origC=0;origC<=3;origC++)
        {
            if(board[origR][origC]==symbol)
            {
                for(int edg=0;edg<4;edg++)
                {
                    int Nr= origR + Rr[edg];
                    int Nc= origC + Cc[edg];
                    if(in_bounds(Nr,Nc) && board[Nr][Nc]==BLANK)
                        {moves.emplace_back(Nr,Nc,symbol,origR,origC);}
                    
                }

            }
        }
    }
    return moves;
}

bool FourBy4Board::undo_move(const bgf::Move<char>&move)
{
    if(!move.has_origin())//chek that the pice have a origin place not creat
        {return false;}
    
    int fromX = move.get_from_x().value();
    int fromY = move.get_from_y().value();
    int toX = move.get_x();
    int toY = move.get_y();
    char sym = move.get_symbol();

    if(!in_bounds(fromX,fromY) || !in_bounds(toX,toY))
        {return false;}
    if(board[toX][toY]!=sym || board[fromX][fromY]!=BLANK)
        {return false;}

    board[toX][toY]=BLANK;
    board[fromX][fromY]=sym;
    --n_moves;
    return true;    
}

unique_ptr<bgf::Board<char>> FourBy4Board::clone()const
{
    return make_unique<FourBy4Board>(*this);
}

//=================4×4MinimaxPlayer=============

FourBy4MinimaxPlayer::FourBy4MinimaxPlayer(string name ,char symbol)
    : bgf::Player<char>(move(name),symbol,bgf::PlayerType::AI){}

char FourBy4MinimaxPlayer::opponent_symbol() const
{
    return (this->symbol== 'O') ? 'X' : 'O';
}    

int FourBy4MinimaxPlayer::evaluate_board(const bgf::Board<char> & sim_board) const //if it dont find the win give the better move
{
    char ai_sym = this->symbol;
    char opp_sym = opponent_symbol();
    int the_evaluate = 0;
    auto eval_window = [&](char a, char b, char c)// we wian to chek 3 char in one line or one colum or in mian so bdl writ for each one this solv.
    {
      int ai_cont = (a== ai_sym) + (b == ai_sym) + (c == ai_sym);  
      int opp_cont = (a== opp_sym) + (b == opp_sym) + (c == opp_sym);
      int empty_cont = (a== ' ') + (b == ' ') + (c == ' ');

      if(ai_cont==2 && empty_cont==1) //if i have 2 pice in the same line and have empty pice +10 this good move 
        {the_evaluate +=10;}
      else if (opp_cont==2 && empty_cont==1)// the oppisit from above
        {the_evaluate -=10;}  
    };

    for(int i=0;i<4 ; ++i)
    {
        for (int j =0 ;j<2;++j)//chek the row and colum
        {
            eval_window(sim_board.get_cell(i,j),sim_board.get_cell(i,j+1),sim_board.get_cell(i,j+2));
            eval_window(sim_board.get_cell(j,i),sim_board.get_cell(j+1,i),sim_board.get_cell(j+2,i));
        }
    }

    for(int r=0;r<2;++r)//chek the main
    {
        for(int c=0;c<2;++c)
        {
            eval_window(sim_board.get_cell(r,c),sim_board.get_cell(r+1,c+1),sim_board.get_cell(r+2,c+2));
            eval_window(sim_board.get_cell(r,c+2),sim_board.get_cell(r+1,c+1),sim_board.get_cell(r+2,c));
        }
    }

    for(int r=1;r<=2;++r)//the advinc in midil of (rokat chees)
    {
        for(int c=1;c<=2;++c)
        {
            if(sim_board.get_cell(r,c)==ai_sym)
                {the_evaluate +=2;}
            else if (sim_board.get_cell(r,c)==opp_sym)
                {the_evaluate -=3;}    

        }
    }

    return the_evaluate;
}

int FourBy4MinimaxPlayer::minimax(bgf::Board<char>&sim_board,int depth , int alpha, int beta,bool is_maximizing) const
{
    bgf::Player<char> self_probe(this->name,this->symbol,bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("opponent",opponent_symbol(),bgf::PlayerType::HUMAN);

    if(sim_board.is_win(self_probe))
        {return 1000-depth;}
    if(sim_board.is_win(opp_probe))
        {return depth-1000;}
    if (sim_board.is_draw(self_probe))
        {return -3;}  
    if(depth >=MAX_DEPTH)
        {return evaluate_board(sim_board);}   
        
    if(is_maximizing)
    {
        int best_score = numeric_limits<int>::min();

        for(const auto& move : sim_board.get_valid_moves(this->symbol))
        {
            sim_board.update_board(move);

            int score = minimax(sim_board,depth +1,alpha, beta, false);
            sim_board.undo_move(move);
            best_score = max(best_score,score);
            alpha = max(alpha,best_score);

            if(beta <= alpha) 
                break;
        }
        return best_score;
    }    

    else 
    {
        int best_score = numeric_limits<int>::max();

        for(const auto & move : sim_board.get_valid_moves(opponent_symbol()))
        {
            sim_board.update_board(move);
            
            int score = minimax(sim_board,depth +1, alpha , beta, true);
            sim_board.undo_move(move);
            best_score = min(best_score,score);
            beta = min(beta, best_score);

            if(beta<= alpha)
                break;
        }
        return best_score;
    }
}

optional<bgf::Move<char>> FourBy4MinimaxPlayer::choose_move()
{
    const bgf::Board<char>* board = this->get_board_ptr();
    if(!board)
        {return nullopt;}

    unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if(!sim_board)
        {return nullopt;}
        
    vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if(candidates.empty())
        {return nullopt;}
        
    int best_score = numeric_limits<int>::min();
    optional <bgf::Move<char>> best_move = nullopt;
    int alpha = numeric_limits<int>::min();
    int beta = numeric_limits<int>::max();

    for (const auto & move : candidates)
    {
        sim_board->update_board(move);
        
        int score = minimax(*sim_board,0,alpha,beta,false);
        sim_board->undo_move(move);

        if(score > best_score)
        {
            best_score=score;
            best_move=move;
        }
        alpha = max(alpha,best_score);
    }
    return best_move;
}

//=================4×4ConsloUI===============

FourBy4ConsoleUI::FourBy4ConsoleUI()
    : bgf::ConsoleUI<char>(3){}

array<shared_ptr<bgf::Player<char>>,2> FourBy4ConsoleUI::setup_players()
{
    auto create_player = [this](const string&label,char symbol) -> shared_ptr<bgf::Player<char>>
    {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch(type)
        {
            case bgf::PlayerType::RANDOM:
                return make_shared<bgf::RandomPlayer<char>>(name,symbol);
            case bgf::PlayerType::AI:
                return make_shared<FourBy4MinimaxPlayer>(name,symbol);   
            case bgf::PlayerType::HUMAN:
            default:
                return make_shared<bgf::Player<char>>(name,symbol,bgf::PlayerType::HUMAN);     
        }
    };
    return 
    {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> FourBy4ConsoleUI::get_human_move(const bgf::Player<char>&player)
{
    int from_X, from_Y, to_X, to_Y;
    cout<<"\n" << player.get_name() << " (" << player.get_symbol()
     << "), enter pice position (from_X,from_Y) and the New position (to_X,to_Y) just 0-3";

     while(!(cin>>from_X >> from_Y >> to_X >> to_Y) ||  from_X < 0 || from_X > 3 || from_Y < 0 || from_Y > 3 ||
         to_X < 0 || to_X > 3 || to_Y < 0 || to_Y > 3 )
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout<< "Invalid input. foucs and enter 4 numbers (from_X,from_y,to_x,to_y) between 0 and 3 ";
        }

    return bgf::Move<char>(to_X,to_Y,player.get_symbol(),from_X,from_Y);//must the same orgnis the framework bild this

}