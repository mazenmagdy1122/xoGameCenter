/**
 * @file UltimateTTT_Classes.h
 * @brief Header file for Ultimate Tic-Tac-Toe.
 */

#ifndef ULTIMATE_TTT_CLASSES_H
#define ULTIMATE_TTT_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @class UltimateTTT_Board
 * @brief Represents a meta-board containing 9 sub-boards.
 */
class UltimateTTT_Board : public Board<char> {
private:
    char blank_symbol = '.';
    vector<vector<vector<char>>> sub_boards;

public:
    /**
     * @brief Constructor for 3x3 main board of 3x3 sub-boards.
     */
    UltimateTTT_Board();

    /**
     * @brief Updates the sub-board and possibly main board.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if the main board is won.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks for draw.
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Not used.
     */
    bool is_lose(Player<char>* player) override { return false; }

    /**
     * @brief Checks if game is over.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Displays the complex 9x9 grid.
     */
    void display_board_matrix() const;
};

/**
 * @class UltimateTTT_UI
 * @brief UI for Ultimate Tic-Tac-Toe.
 */
class UltimateTTT_UI : public UI<char> {
public:
    UltimateTTT_UI();
    ~UltimateTTT_UI() {};

    /**
     * @brief Creates a player.
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type);

    /**
     * @brief Gets a move (main coordinates and sub-coordinates).
     */
    Move<char>* get_move(Player<char>* player) override;
};

/**
 * @class UltimateTTT_Move
 * @brief Specialized Move class to handle sub-board coordinates.
 */
class UltimateTTT_Move : public Move<char> {
private:
    int x_sub;
    int y_sub;

public:
    /**
     * @brief Constructor for Ultimate TTT move.
     */
    UltimateTTT_Move(int x_main, int y_main, char symbol, int x_sub, int y_sub);

    /**
     * @brief Get sub-board row.
     */
    int get_subx() const { return x_sub; }

    /**
     * @brief Get sub-board column.
     */
    int get_suby() const { return y_sub; }
};

#endif // ULTIMATE_TTT_CLASSES_H