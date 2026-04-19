/**
 * @file DiamondTTT_Classes.h
 * @brief Header file for the Diamond Tic-Tac-Toe game.
 */

#ifndef DIAMOND_TTT_CLASSES_H
#define DIAMOND_TTT_CLASSES_H

#include "BoardGame_Classes.h"
#include <vector>
using namespace std;

/**
 * @class DiamondTTT_Board
 * @brief Implementation of the Board for Diamond Tic-Tac-Toe.
 * * The board is a 5x5 grid but arranged in a diamond shape.
 * Winning requires 3-in-a-row AND 4-in-a-row.
 */
class DiamondTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';

public:
    /**
     * @brief Constructor that initializes the diamond-shaped grid.
     */
    DiamondTTT_Board();

    /**
     * @brief Updates the board with a move.
     * @param move The move to apply.
     * @return true if valid, false otherwise.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the player has won (formed specific patterns).
     * @param player The player to check.
     * @return true if won.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Returns all possible winning lines on the board.
     * @return A vector of lines, where each line is a vector of coordinates.
     */
    vector<vector<pair<int, int>>> get_all_lines();

    /**
     * @brief Checks if a coordinate is part of the diamond shape.
     */
    bool is_valid_cell(int x, int y)const;

    /**
     * @brief Checks if a specific line is filled by a symbol.
     */
    bool is_line_completed(const vector<pair<int, int>>& line, char symbol);

    /**
     * @brief Helper to determine line direction.
     */
    string get_line_direction(const vector<pair<int, int>>& line);

    /**
     * @brief Not used in this game.
     */
    bool is_lose(Player<char>* player) override { return false; }

    /**
     * @brief Checks for a draw condition.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if the game is over.
     */
    bool game_is_over(Player<char>* player) override;

};

/**
 * @class DiamondTTT_UI
 * @brief User Interface for Diamond Tic-Tac-Toe.
 */
class DiamondTTT_UI : public UI<char> {
public:
    DiamondTTT_UI();
    ~DiamondTTT_UI() {};

    /**
     * @brief Creates a player for the game.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    /**
     * @brief Gets a valid move from the player.
     */
    Move<char>* get_move(Player<char>* player) override;
};

#endif