/**
 * @file MisereTTT_Classes.h
 * @brief Header file for Misere Tic-Tac-Toe.
 */

#ifndef MISERETTTT_CLASSES_H
#define MISERETTTT_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @class MisereTTT_Board
 * @brief Represents a 3x3 board where getting 3-in-a-row causes you to LOSE.
 */
class MisereTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';

public:
    /**
     * @brief Constructor for Misere TTT.
     */
    MisereTTT_Board();

    /**
     * @brief Updates the board.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Helper to access board reference.
     */
    vector<vector<char>>& get_board_matrix_ref() { return board; }

    /**
     * @brief Always returns false (you can't "win" normally).
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks if player formed 3-in-a-row (which means they lost).
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Checks for draw.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if game is over (loss or draw).
     */
    bool game_is_over(Player<char>* player) override;
};

/**
 * @class MisereTTT_UI
 * @brief UI for Misere Tic-Tac-Toe.
 */
class MisereTTT_UI : public UI<char> {
public:
    MisereTTT_UI();
    ~MisereTTT_UI() {};

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
    Move<char>* get_move(Player<char>* player) override;
};

#endif