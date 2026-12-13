#include "SUS_Game.h"
#include <iostream>
#include <limits>
#include <utility>

// ==================== SUSBoard ====================

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

// A valid SUS sequence must be exactly S-U-S.
bool SUSBoard::is_sus_line(char a, char b, char c) const {
    return a == 'S' && b == 'U' && c == 'S';
}

// Counts SUS sequences that pass through the cell just played.
// There are at most four possible lines: row, column, and two diagonals.
int SUSBoard::count_sus_through(int x, int y) const {
    int count = 0;

    // Row containing (x, y)
    if (is_sus_line(board[x][0], board[x][1], board[x][2])) {
        ++count;
    }

    // Column containing (x, y)
    if (is_sus_line(board[0][y], board[1][y], board[2][y])) {
        ++count;
    }

    // Main diagonal, if the cell belongs to it
    if (x == y && is_sus_line(board[0][0], board[1][1], board[2][2])) {
        ++count;
    }

    // Other diagonal, if the cell belongs to it
    if (x + y == 2 && is_sus_line(board[0][2], board[1][1], board[2][0])) {
        ++count;
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK ||
        (symbol != 'S' && symbol != 'U')) {
        return false;
    }

    board[x][y] = symbol;
    ++n_moves;

    // The player who completes an SUS sequence gets its point.
    int new_points = count_sus_through(x, y);

    if (symbol == 'S') {
        s_score += new_points;
    } else {
        u_score += new_points;
    }

    if (new_points > 0) {
        std::cout << "\n" << symbol << " completed "
                  << new_points << " SUS sequence(s)!\n";
    }

    std::cout << "Score -> S: " << s_score
              << " | U: " << u_score << "\n";

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK ||
        board[x][y] != move.get_symbol()) {
        return false;
    }

    // Count the sequences before removing the played letter.
    int points_to_remove = count_sus_through(x, y);

    if (board[x][y] == 'S') {
        s_score -= points_to_remove;
    } else {
        u_score -= points_to_remove;
    }

    board[x][y] = BLANK;
    --n_moves;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    // The game is decided only after all nine cells are filled.
    if (n_moves != 9) {
        return false;
    }

    if (player.get_symbol() == 'S') {
        return s_score > u_score;
    }

    if (player.get_symbol() == 'U') {
        return u_score > s_score;
    }

    return false;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    (void)player;
    return n_moves == 9 && s_score == u_score;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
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

// ==================== SUSConsoleUI ====================

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    int mode;

    std::cout << "\nChoose game mode:\n";
    std::cout << "1. Human vs Human\n";
    std::cout << "2. Human vs Random\n";
    std::cout << "Enter choice: ";

    while (!(std::cin >> mode) || (mode != 1 && mode != 2)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }

    std::string first_name = prompt_player_name("Player S");

    auto player_s = std::make_shared<bgf::Player<char>>(
        first_name, 'S', bgf::PlayerType::HUMAN
    );

    std::shared_ptr<bgf::Player<char>> player_u;

    if (mode == 1) {
        // Human vs Human
        std::string second_name = prompt_player_name("Player U");

        player_u = std::make_shared<bgf::Player<char>>(
            second_name, 'U', bgf::PlayerType::HUMAN
        );
    } else {
        // Human vs Random: the Random player uses U.
        player_u = std::make_shared<bgf::RandomPlayer<char>>(
            "Random Computer", 'U'
        );
    }

    return { player_s, player_u };
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {
    int x, y;

    std::cout << "\n" << player.get_name() << " ("
              << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
