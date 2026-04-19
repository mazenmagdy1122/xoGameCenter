/**
 * @file FiveByFiveTTT_Classes.h
 * @brief Header file for 5x5 Tic-Tac-Toe.
 */

#ifndef FIVEBYFIVE_TTT_CLASSES_H
#define FIVEBYFIVE_TTT_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @class FiveByFiveTTT_Board
 * @brief Represents a 5x5 Tic-Tac-Toe board.
 * * Win condition involves counting who has the most three-in-a-row sequences.
 */
class FiveByFiveTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';
    int player_x_score = 0;
    int player_o_score = 0;

    /**
     * @brief Helper to count sequences of 3 for a given symbol.
     */
    int count_three_in_a_row(char symbol);

public:
    /**
     * @brief Constructor for 5x5 board.
     */
    FiveByFiveTTT_Board();

    /**
     * @brief Places a mark on the board.
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks if the player has won (has more points than opponent).
     */
    bool is_win(Player<char>* player);

    /**
     * @brief Checks if the player has lost.
     */
    bool is_lose(Player<char>* player);

    /**
     * @brief Checks for a draw (equal points).
     */
    bool is_draw(Player<char>* player);

    /**
     * @brief Checks if the game is over (24 moves reached).
     */
    bool game_is_over(Player<char>* player);
};

/**
 * @class FiveByFiveTTT_UI
 * @brief UI for 5x5 Tic-Tac-Toe.
 */
class FiveByFiveTTT_UI : public UI<char> {
public:
    FiveByFiveTTT_UI();
    ~FiveByFiveTTT_UI() {};

    /**
     * @brief Creates a player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type);

    /**
     * @brief Gets a move from the player.
     */
    Move<char>* get_move(Player<char>* player);
};

#endif