/**
 * @file XO_Classes.h
 * @brief Defines the X-O (Tic-Tac-Toe) specific classes.
 */

#ifndef XO_CLASSES_H
#define XO_CLASSES_H

#include "BoardGame_Classes.h"
using namespace std;

/**
 * @class X_O_Board
 * @brief Represents the Tic-Tac-Toe game board.
 * * 3x3 grid.
 * * Standard win/draw rules.
 */
class X_O_Board : public Board<char> {
private:
    char blank_symbol = '.';

public:
    /**
     * @brief Default constructor for 3x3 board.
     */
    X_O_Board();

    /**
     * @brief Updates the board with a move.
     */
    bool update_board(Move<char>* move);

    /**
     * @brief Checks for 3-in-a-row.
     */
    bool is_win(Player<char>* player);

    /**
     * @brief Not used.
     */
    bool is_lose(Player<char>*) { return false; };

    /**
     * @brief Checks for draw (full board).
     */
    bool is_draw(Player<char>* player);

    /**
     * @brief Checks if game is over.
     */
    bool game_is_over(Player<char>* player);
};


/**
 * @class XO_UI
 * @brief User Interface for X-O Game.
 */
class XO_UI : public UI<char> {
public:
    XO_UI();
    ~XO_UI() {};

    /**
     * @brief Creates a player (Human/Computer).
     */
    Player<char>* create_player(string& name, char symbol, PlayerType type);

    /**
     * @brief Gets a move (x, y) from the player.
     */
    virtual Move<char>* get_move(Player<char>* player);
};

#endif // XO_CLASSES_H