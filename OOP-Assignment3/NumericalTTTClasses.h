/**
 * @file NumericalTTTClasses.h
 * @brief Header file for Numerical Tic-Tac-Toe.
 */

#ifndef NUMERICAL_TTT_CLASSES_H
#define NUMERICAL_TTT_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @class NumericalTTT_Board
 * @brief Represents a board where players place numbers to sum to 15.
 */
class NumericalTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';
    vector<bool> used_numbers;

public:
    /**
     * @brief Constructor for Numerical TTT Board.
     */
    NumericalTTT_Board();

    /**
     * @brief Updates the board with a number move.
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks if any line sums to 15.
     */
    bool is_win(Player<char>* player);

    /**
     * @brief Not used.
     */
    bool is_lose(Player<char>*) { return false; };

    /**
     * @brief Checks for draw.
     */
    bool is_draw(Player<char>* player);

    /**
     * @brief Checks if game is over.
     */
    bool game_is_over(Player<char>* player);

    /**
     * @brief Helper to check if a specific number has been used.
     */
    bool is_number_available(int number) const;

    /**
     * @brief Returns available odd numbers (for Player 1).
     */
    vector<int> get_available_odd_numbers() const;

    /**
     * @brief Returns available even numbers (for Player 2).
     */
    vector<int> get_available_even_numbers() const;
};

/**
 * @class NumericalTTT_UI
 * @brief UI for Numerical Tic-Tac-Toe.
 */
class NumericalTTT_UI : public UI<char> {
public:
    NumericalTTT_UI();
    ~NumericalTTT_UI() {};

    Player<char>* create_player(string& name, char symbol, PlayerType type);

    virtual Move<char>* get_move(Player<char>* player);
};

/**
 * @class NumericalTTT_Move
 * @brief Specialized Move class to hold the integer value played.
 */
class NumericalTTT_Move : public Move<char> {
private:
    int value;

public:
    NumericalTTT_Move(int x, int y, char symbol, int value);
    int get_value() const { return value; }
};

#endif // NUMERICAL_TTT_CLASSES_H