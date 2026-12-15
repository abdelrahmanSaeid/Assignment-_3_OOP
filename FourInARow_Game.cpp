
#include "FourInARow_Game.h"
#include <iostream>
#include <limits>

// ==================== FourInARowBoard ====================

// Constructor
FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}


// Check if a player has four consecutive symbols
bool FourInARowBoard::has_four(char symbol) const {

    // 1. Check horizontally
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j <= 3; j++) {

            if (board[i][j] == symbol &&
                board[i][j + 1] == symbol &&
                board[i][j + 2] == symbol &&
                board[i][j + 3] == symbol) {

                return true;
            }
        }
    }


    // 2. Check vertically
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j < columns; j++) {

            if (board[i][j] == symbol &&
                board[i + 1][j] == symbol &&
                board[i + 2][j] == symbol &&
                board[i + 3][j] == symbol) {

                return true;
            }
        }
    }


    // 3. Check diagonal: top-left to bottom-right
    for (int i = 0; i <= 2; i++) {
        for (int j = 0; j <= 3; j++) {

            if (board[i][j] == symbol &&
                board[i + 1][j + 1] == symbol &&
                board[i + 2][j + 2] == symbol &&
                board[i + 3][j + 3] == symbol) {

                return true;
            }
        }
    }


    // 4. Check diagonal: top-right to bottom-left
    for (int i = 0; i <= 2; i++) {
        for (int j = 3; j < columns; j++) {

            if (board[i][j] == symbol &&
                board[i + 1][j - 1] == symbol &&
                board[i + 2][j - 2] == symbol &&
                board[i + 3][j - 3] == symbol) {

                return true;
            }
        }
    }

    return false;
}


// Add a symbol to the selected column
bool FourInARowBoard::update_board(const bgf::Move<char>& move) {

    int col = move.get_y();
    char symbol = move.get_symbol();

    if (col < 0 || col >= columns ||
        (symbol != 'X' && symbol != 'O')) {

        return false;
    }

    // Start from the bottom row
    for (int row = rows - 1; row >= 0; row--) {

        if (board[row][col] == BLANK) {

            board[row][col] = symbol;
            n_moves++;

            return true;
        }
    }

    return false;
}


// Undo the last move in the selected column
bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {

    int col = move.get_y();

    if (col < 0 || col >= columns) {
        return false;
    }

   // Get the highest non-empty cell
    for (int row = 0; row < rows; row++) {

        if (board[row][col] != BLANK) {

            if (board[row][col] != move.get_symbol()) {
                return false;
            }

            board[row][col] = BLANK;
            n_moves--;

            return true;
        }
    }

    return false;
}


// Check if the player won
bool FourInARowBoard::is_win(
    const bgf::Player<char>& player
) const {

    return has_four(player.get_symbol());
}


// Check if the board is full
bool FourInARowBoard::is_draw(
    const bgf::Player<char>& player
) const {

    (void)player;

    return n_moves == rows * columns;
}


// Create a copy of the board
std::unique_ptr<bgf::Board<char>>
FourInARowBoard::clone() const {

    return std::make_unique<FourInARowBoard>(*this);
}


// Get all available columns
std::vector<bgf::Move<char>>
FourInARowBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves;

    for (int col = 0; col < columns; col++) {

        if (board[0][col] == BLANK) {

            moves.emplace_back(0, col, symbol);
        }
    }

    return moves;
}



// ==================== FourInARowConsoleUI ====================

FourInARowConsoleUI::FourInARowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}


// Choose game mode and create players
std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowConsoleUI::setup_players() {

    int mode;

    std::cout << "\nChoose game mode:\n";
    std::cout << "1. Human vs Human\n";
    std::cout << "2. Human vs Random\n";
    std::cout << "Enter choice: ";

    while (!(std::cin >> mode) ||
           (mode != 1 && mode != 2)) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid choice. Enter 1 or 2: ";
    }


    std::string first_name = prompt_player_name("Player X");

    auto player_x =
        std::make_shared<bgf::Player<char>>(
            first_name, 'X', bgf::PlayerType::HUMAN
        );


    std::shared_ptr<bgf::Player<char>> player_o;

    if (mode == 1) {

        std::string second_name = prompt_player_name("Player O");

        player_o =
            std::make_shared<bgf::Player<char>>(
                second_name, 'O', bgf::PlayerType::HUMAN
            );
    }
    else {

        player_o =
            std::make_shared<bgf::RandomPlayer<char>>(
                "Random Computer", 'O'
            );
    }

    return { player_x, player_o };
}


// Get the column selected by the human player
std::optional<bgf::Move<char>>
FourInARowConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {

    int col;

    std::cout << "\n" << player.get_name()
              << " (" << player.get_symbol()
              << "), choose a column (0 to 6): ";

    while (!(std::cin >> col) || col < 0 || col > 6) {

        std::cin.clear();

        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        std::cout << "Invalid input. Choose a column from 0 to 6: ";
    }

    return bgf::Move<char>(
        0, col, player.get_symbol()
    );
}
