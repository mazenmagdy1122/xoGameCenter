/**
 * @file PyramidTTT_Classes.h
 * @brief Header file for Pyramid Tic-Tac-Toe.
 */

#ifndef PYRAMID_TTT_CLASSES_H
#define PYRAMID_TTT_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @class PyramidTTT_Board
 * @brief Represents a pyramid-shaped board.
 * * Board logic handles valid positions within the pyramid structure.
 */
class PyramidTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';
    bool is_valid_position(int x, int y);
    bool check_three_in_row(char symbol);

public:
    /**
     * @brief Constructor for Pyramid Board.
     */
    PyramidTTT_Board();

    /**
     * @brief Updates board (checks if position is valid in pyramid).
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks for 3-in-a-row.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Not used.
     */
    bool is_lose(Player<char>*) override { return false; }

    /**
     * @brief Checks for draw.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if game is over.
     */
    bool game_is_over(Player<char>* player) override;
};

/**
 * @class PyramidTTT_UI
 * @brief UI for Pyramid Tic-Tac-Toe.
 */
class PyramidTTT_UI : public UI<char> {
public:
    PyramidTTT_UI();
    ~PyramidTTT_UI() {};

    /**
     * @brief Creates a player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Gets a move from the player.
     */
    Move<char>* get_move(Player<char>* player) override;
};

#endif