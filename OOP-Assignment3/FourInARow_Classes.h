/**
 * @file FourInARow_Classes.h
 * @brief Header file for Four-in-a-Row (Connect 4) game.
 */

#ifndef FOUR_IN_A_ROW_CLASSES_H
#define FOUR_IN_A_ROW_CLASSES_H

#include "BoardGame_Classes.h"
#include <vector>

using namespace std;

/**
 * @class FourInARow_Board
 * @brief Represents a 6x7 board where pieces drop to the bottom.
 */
class FourInARow_Board : public Board<char> {
private:
    char blank_symbol = '.';

public:
    /**
     * @brief Constructor initializing 6x7 grid.
     */
    FourInARow_Board();

    /**
     * @brief Places piece in the lowest empty row of the chosen column.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks for 4 consecutive symbols.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks for a draw (full board).
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if game is over.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Not used.
     */
    bool is_lose(Player<char>* player) override { return false; }
};

/**
 * @class FourInARow_UI
 * @brief UI for Four-in-a-Row.
 */
class FourInARow_UI : public UI<char> {
public:
    FourInARow_UI();

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
    Move<char>* get_move(Player<char>* player) override;

private:
    /**
     * @brief AI helper to simulate moves for heuristic scoring.
     */
    bool check_win_simulation(vector<vector<char>> matrix, int col, char symbol);
};

#endif // FOUR_IN_A_ROW_CLASSES_H