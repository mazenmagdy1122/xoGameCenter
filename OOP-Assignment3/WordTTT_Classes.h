/**
 * @file WordTTT_Classes.h
 * @brief Header file for Word Tic-Tac-Toe.
 */

#ifndef WORD_TTT_CLASSES_H
#define WORD_TTT_CLASSES_H

#include "BoardGame_Classes.h"
#include <set>
#include <fstream>
using namespace std;

/**
 * @class WordTTT_Board
 * @brief Represents a 3x3 board where players try to form words.
 * * Uses a dictionary file to validate 3-letter words.
 */
class WordTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';
    set<string> dictionary;

    void load_dictionary();
    bool is_valid_word(const string& word);
    bool check_for_word();

public:
    /**
     * @brief Constructor that loads the dictionary.
     */
    WordTTT_Board();

    /**
     * @brief Updates the board with a character.
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks if a word is formed.
     */
    bool is_win(Player<char>* player);

    /**
     * @brief Not used.
     */
    bool is_lose(Player<char>*) { return false; }

    /**
     * @brief Checks for draw.
     */
    bool is_draw(Player<char>* player);

    /**
     * @brief Checks if game is over.
     */
    bool game_is_over(Player<char>* player);

    /**
     * @brief Getter for dictionary (used by AI).
     */
    const set<string>& get_dictionary() const { return dictionary; }
};

/**
 * @class WordTTT_UI
 * @brief UI for Word Tic-Tac-Toe.
 */
class WordTTT_UI : public UI<char> {
public:
    WordTTT_UI();
    ~WordTTT_UI() {};

    Player<char>* create_player(string& name, char symbol, PlayerType type);
    Move<char>* get_move(Player<char>* player);
};

#endif