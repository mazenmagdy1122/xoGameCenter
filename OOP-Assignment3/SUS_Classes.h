/**
 * @file SUS_Classes.h
 * @brief Header file for the SUS Game.
 */

#ifndef SUS_CLASSES_H
#define SUS_CLASSES_H

#include "BoardGame_Classes.h"
#include <vector>
#include <map>
#include <string>

using namespace std;

/**
 * @class SUS_Board
 * @brief Represents the SUS game board.
 * * Players aim to form 'S-U-S' sequences.
 * * The game tracks points for each completed sequence.
 */
class SUS_Board : public Board<char> {
private:
    char blank_symbol = '.';
    int previous_total_sus = 0;
    map<char, int> player_scores;

    // Helper for internal game logic
    int count_sus_sequences();

public:
    /**
     * @brief Constructor for 3x3 board.
     */
    SUS_Board();

    /**
     * @brief Updates board and calculates points gained.
     */
    bool update_board(Move<char>* move) override;

    /**
     * @brief Checks if player has the higher score at game end.
     */
    bool is_win(Player<char>* player) override;

    /**
     * @brief Checks for draw (equal scores at game end).
     */
    bool is_draw(Player<char>* player) override;

    /**
     * @brief Checks if board is full.
     */
    bool game_is_over(Player<char>* player) override;

    /**
     * @brief Checks if player has lower score at game end.
     */
    bool is_lose(Player<char>* player) override;

    /**
     * @brief Gets current score for a symbol.
     */
    int get_score(char symbol);
};

/**
 * @class SUS_UI
 * @brief UI for SUS Game.
 */
class SUS_UI : public UI<char> {
public:
    SUS_UI();
    ~SUS_UI() {}

    /**
     * @brief Setup function to ask for S and U players.
     */
    Player<char>** setup_players() override;

    Player<char>* create_player(string& name, char symbol, PlayerType type) override;
    Move<char>* get_move(Player<char>* player) override;

private:
    // New AI Helper: Counts S-U-S sequences on a given board matrix
    int ui_calculate_sequences(const vector<vector<char>>& board);
};

#endif // SUS_CLASSES_H