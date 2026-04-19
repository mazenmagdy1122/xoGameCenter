/**
 * @file ObstacleTTT_Classes.h
 * @brief Header file for Obstacle Tic-Tac-Toe.
 */

#ifndef OBSTACLE_TTT_CLASSES_H
#define OBSTACLE_TTT_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @class ObstacleTTT_Board
 * @brief Represents a 6x6 board with dynamic obstacles.
 * * Obstacles are added after specific rounds, blocking cells.
 */
class ObstacleTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';
    char obstacle_symbol = '#';
    int round_count = 0;

    void add_random_obstacles();
    bool check_four_in_row(char symbol);

public:
    /**
     * @brief Constructor for 6x6 board.
     */
    ObstacleTTT_Board();

    /**
     * @brief Updates the board with a move.
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks for 4-in-a-row winning condition.
     */
    bool is_win(Player<char>* player);

    /**
     * @brief Not used.
     */
    bool is_lose(Player<char>*) { return false; }

    /**
     * @brief Checks for draw (full board).
     */
    bool is_draw(Player<char>* player);

    /**
     * @brief Checks if game is over.
     */
    bool game_is_over(Player<char>* player);

    /**
     * @brief Increments round counter and adds obstacles if needed.
     */
    void increment_round();
};

/**
 * @class ObstacleTTT_UI
 * @brief UI for Obstacle Tic-Tac-Toe.
 */
class ObstacleTTT_UI : public UI<char> {
public:
    ObstacleTTT_UI();
    ~ObstacleTTT_UI() {};

    Player<char>* create_player(string& name, char symbol, PlayerType type);
    Move<char>* get_move(Player<char>* player);
};

#endif