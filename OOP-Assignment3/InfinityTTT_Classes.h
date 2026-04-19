/**
 * @file InfinityTTT_Classes.h
 * @brief Header file for Infinity Tic-Tac-Toe.
 */

#ifndef INFINITYTTT_CLASSES_H
#define INFINITYTTT_CLASSES_H

#include "BoardGame_Classes.h"
#include <queue> 
#include <utility>

using namespace std;

/**
 * @class InfinityTTT_Board
 * @brief Represents a 3x3 board where the oldest move disappears after 3 moves.
 */
class InfinityTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';

    queue<pair<int, int>> move_history;

public:

    /**
     * @brief Constructor for Infinity TTT board.
     */
    InfinityTTT_Board();

    /**
     * @brief Updates board. Removes oldest move if queue exceeds size.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks for 3-in-a-row.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Always returns false (no draws allowed).
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if game is over (only via win).
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Not used.
     */
    bool is_lose(Player<char>* player) override;
};

/**
 * @class InfinityTTT_UI
 * @brief UI for Infinity Tic-Tac-Toe.
 */
class InfinityTTT_UI : public UI<char> {
public:

    InfinityTTT_UI();

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;

    Move<char>* get_move(Player<char>* player) override;
};

#endif // INFINITYTTT_CLASSES_H