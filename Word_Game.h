#ifndef WORD_GAME_H
#define WORD_GAME_H

#include "BoardGame_Framework.h"
#include <vector>
#include <string>
#include <unordered_set>
#include <memory>
#include <array>
#include <optional>

class WordBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;

    void load_dictionary(const std::string& filename);
    bool has_winning_word() const;

public:
    WordBoard(const std::string& dict_file = "dic.txt");

    bool is_valid_word(const std::string& word) const;
    const std::unordered_set<std::string>& get_dictionary() const { return dictionary; }

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class WordAIPlayer : public bgf::Player<char> {
private:
    std::vector<bgf::Move<char>> find_winning_moves(WordBoard& board) const;
    int count_potential_words(const WordBoard& board) const;

public:
    WordAIPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class WordConsoleUI : public bgf::ConsoleUI<char> {
public:
    WordConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

#endif // WORD_GAME_H
