/**
 * @file FourByFourTTT_Classes.h
 * @brief Header file for 4x4 Tic-Tac-Toe.
 */

#ifndef FOURBYFOUR_TTT_CLASSES_H
#define FOURBYFOUR_TTT_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @class FourByFourTTT_Board
 * @brief Represents a 4x4 Tic-Tac-Toe board.
 * * Players start with tokens on the board and move them to adjacent squares.
 * * Winning condition is 3-in-a-row.
 */
class FourByFourTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';
    bool check_three_in_row(char symbol);

public:
    /**
     * @brief Constructor for 4x4 board. Initializes starting positions.
     */
    FourByFourTTT_Board();

    /**
     * @brief Updates the board by moving a token from one cell to another.
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks if a player has aligned 3 tokens.
     */
    bool is_win(Player<char>* player);

    /**
     * @brief Not used (returns false).
     */
    bool is_lose(Player<char>*) { return false; }

    /**
     * @brief Checks for draw (usually false in this variant).
     */
    bool is_draw(Player<char>* player);

    /**
     * @brief Checks if game is over.
     */
    bool game_is_over(Player<char>* player);
};

/**
 * @class FourByFourTTT_Move
 * @brief Specialized Move class for 4x4 TTT.
 * * Stores source coordinates (from_x, from_y) in addition to destination.
 */
class FourByFourTTT_Move : public Move<char> {
private:
    int from_x;
    int from_y;

public:
    /**
     * @brief Constructor for a move with source and destination.
     */
    FourByFourTTT_Move(int fx, int fy, int tx, int ty, char symbol);

    /**
     * @brief Get source row.
     */
    int get_from_x() const { return from_x; }

    /**
     * @brief Get source column.
     */
    int get_from_y() const { return from_y; }
};

/**
 * @class FourByFourTTT_UI
 * @brief UI for 4x4 Tic-Tac-Toe.
 */
class FourByFourTTT_UI : public UI<char> {
public:
    FourByFourTTT_UI();
    ~FourByFourTTT_UI() {};

    /**
     * @brief Creates a player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type);

    /**
     * @brief Gets a move (source and destination) from the player.
     */
    Move<char>* get_move(Player<char>* player);
};

#endif