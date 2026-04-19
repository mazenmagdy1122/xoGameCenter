/**
 * @file MemoryTTT_Classes.h
 * @brief Header file for Memory Tic-Tac-Toe.
 */

#ifndef MEMORY_TTT_CLASSES_H
#define MEMORY_TTT_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @class MemoryTTT_Board
 * @brief Represents a 3x3 board where moves are hidden after being played.
 */
class MemoryTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';
    vector<vector<char>> hidden_board;
    bool check_three_in_row(char symbol);

public:
    /**
     * @brief Constructor initializing the board.
     */
    MemoryTTT_Board();

    /**
     * @brief Updates the board (hides the move visually).
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks for a win based on the internal (hidden) state.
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
     * @brief Returns the true state of the board (for AI logic).
     */
    vector<vector<char>> get_hidden_board() const { return hidden_board; }
};

/**
 * @class MemoryTTT_UI
 * @brief UI for Memory Tic-Tac-Toe.
 */
class MemoryTTT_UI : public UI<char> {
private:
    vector<vector<char>> memory_board;

public:
    MemoryTTT_UI();
    ~MemoryTTT_UI() {};

    Player<char>* create_player(string& name, char symbol, PlayerType type);
    Move<char>* get_move(Player<char>* player);

    /**
     * @brief Displays the board (showing '?' for moves).
     */
    void display_board_matrix(const vector<vector<char>>& matrix) const;
};

#endif