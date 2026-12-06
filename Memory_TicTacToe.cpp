#include "Memory_TicTacToe.h"
#include <algorithm>
#include <iostream>
#include <limits>

using namespace std;

// ==================== MemoryTicTacToeBoard ====================

MemoryTicTacToeBoard::MemoryTicTacToeBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}


bool MemoryTicTacToeBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    move_history.push_back({x, y});
    ++n_moves;

    return true;
}
bool MemoryTicTacToeBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;

    if (!move_history.empty()) {
        move_history.pop_back();
    }

    --n_moves;

    return true;
}

bool MemoryTicTacToeBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true;
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool MemoryTicTacToeBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}


vector<vector<char>> MemoryTicTacToeBoard::get_display_matrix() const {

    vector<vector<char>> display(rows, vector<char>(columns, BLANK));

    if (!move_history.empty()) {

        int x = move_history.back().first;
        int y = move_history.back().second;

        display[x][y] = board[x][y];
    }

    return display;
}
unique_ptr<bgf::Board<char>> MemoryTicTacToeBoard::clone() const {
    return make_unique<MemoryTicTacToeBoard>(*this);
}

vector<bgf::Move<char>> MemoryTicTacToeBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

// ==================== MemoryTicTacToeAIPlayer ====================


// AI Constructor
MemoryTicTacToeAIPlayer::MemoryTicTacToeAIPlayer(string name, char symbol)
    : bgf::Player<char>(move(name), symbol, bgf::PlayerType::AI) {
}

// Get opponent symbol
char MemoryTicTacToeAIPlayer::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

// Minimax
int MemoryTicTacToeAIPlayer::minimax(
    bgf::Board<char>& board, int depth, bool is_maximizing
) const {

    bgf::Player<char> me(name, symbol, bgf::PlayerType::AI);

    bgf::Player<char> opponent(
        "Opponent", opponent_symbol(), bgf::PlayerType::HUMAN
    );

    // Check winning conditions
    if (board.is_win(me)) return 10 - depth;
    if (board.is_win(opponent)) return depth - 10;
    if (board.is_draw(me)) return 0;

    int best_score = is_maximizing ? -1000 : 1000;

    char current_symbol = is_maximizing ? symbol : opponent_symbol();

    // Try all available moves
    for (const auto& move : board.get_valid_moves(current_symbol)) {

        board.update_board(move);

        int score = minimax(board, depth + 1, !is_maximizing);

        board.undo_move(move);

        if (is_maximizing)
            best_score = max(best_score, score);
        else
            best_score = min(best_score, score);
    }

    return best_score;
}

// Choose best move
optional<bgf::Move<char>> MemoryTicTacToeAIPlayer::choose_move() {

    const bgf::Board<char>* board = get_board_ptr();

    if (board == nullptr) return nullopt;

    auto sim_board = board->clone();

    auto moves = sim_board->get_valid_moves(symbol);

    if (moves.empty()) return nullopt;

    int best_score = -1000;
    optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {

        sim_board->update_board(move);

        int score = minimax(*sim_board, 0, false);

        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}


// ==================== MemoryTicTacToeConsoleUI ====================

MemoryTicTacToeConsoleUI::MemoryTicTacToeConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> MemoryTicTacToeConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string player_name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return make_shared<bgf::RandomPlayer<char>>(player_name, symbol);

        case bgf::PlayerType::AI:
            return make_shared<MemoryTicTacToeAIPlayer>(player_name, symbol);
        
        case bgf::PlayerType::HUMAN:
        default:
            return make_shared<bgf::Player<char>>(player_name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<bgf::Move<char>> MemoryTicTacToeConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
