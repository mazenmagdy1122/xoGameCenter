/**
 * @file SUS_Classes.cpp
 * @brief Implementation of SUS Game logic.
 */
#include "SUS_Classes.h"
#include <iostream>
#include <iomanip>
#include <cctype>
#include <vector>

using namespace std;

//---------------------------------------
// SUS_Board Implementation
//---------------------------------------

SUS_Board::SUS_Board() : Board(3, 3) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            board[i][j] = blank_symbol;
        }
    }
    player_scores['S'] = 0;
    player_scores['U'] = 0;
    previous_total_sus = 0;
}

int SUS_Board::count_sus_sequences() {
    int count = 0;
    auto check = [&](char a, char b, char c) {
        return (toupper(a) == 'S' && toupper(b) == 'U' && toupper(c) == 'S');
        };

    for (int i = 0; i < 3; ++i) {
        if (check(board[i][0], board[i][1], board[i][2])) count++;
    }
    for (int i = 0; i < 3; ++i) {
        if (check(board[0][i], board[1][i], board[2][i])) count++;
    }
    if (check(board[0][0], board[1][1], board[2][2])) count++;
    if (check(board[0][2], board[1][1], board[2][0])) count++;

    return count;
}

bool SUS_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if (x >= 0 && x < rows && y >= 0 && y < columns && board[x][y] == blank_symbol) {
        board[x][y] = toupper(mark);
        n_moves++;

        int current_total_sus = count_sus_sequences();
        int new_points = current_total_sus - previous_total_sus;

        if (new_points > 0) {
            player_scores[toupper(mark)] += new_points;
        }
        previous_total_sus = current_total_sus;
        return true;
    }
    return false;
}

bool SUS_Board::game_is_over(Player<char>* player) {
    return n_moves >= 9;
}

bool SUS_Board::is_win(Player<char>* player) {
    if (game_is_over(player)) {
        char my_sym = toupper(player->get_symbol());
        char opp_sym = (my_sym == 'S') ? 'U' : 'S';
        return player_scores[my_sym] > player_scores[opp_sym];
    }
    return false;
}

bool SUS_Board::is_draw(Player<char>* player) {
    if (game_is_over(player)) {
        return player_scores['S'] == player_scores['U'];
    }
    return false;
}

bool SUS_Board::is_lose(Player<char>* player) {
    if (game_is_over(player)) {
        return !is_win(player) && !is_draw(player);
    }
    return false;
}

int SUS_Board::get_score(char symbol) {
    return player_scores[toupper(symbol)];
}

//---------------------------------------
// SUS_UI Implementation
//---------------------------------------

SUS_UI::SUS_UI() : UI<char>("Welcome to SUS Game! Goal: Form S-U-S sequences.", 3) {}

// AI Helper: Same logic as Board::count_sus_sequences but for the UI to use
int SUS_UI::ui_calculate_sequences(const vector<vector<char>>& b) {
    int count = 0;
    auto check = [&](char x, char y, char z) {
        return (toupper(x) == 'S' && toupper(y) == 'U' && toupper(z) == 'S');
        };
    // Horizontal
    for (int i = 0; i < 3; ++i) if (check(b[i][0], b[i][1], b[i][2])) count++;
    // Vertical
    for (int i = 0; i < 3; ++i) if (check(b[0][i], b[1][i], b[2][i])) count++;
    // Diagonals
    if (check(b[0][0], b[1][1], b[2][2])) count++;
    if (check(b[0][2], b[1][1], b[2][0])) count++;
    return count;
}

Player<char>** SUS_UI::setup_players() {
    Player<char>** players = new Player<char>*[2];
    vector<string> type_options = { "Human", "Computer" };

    string name1 = get_player_name("Player S");
    PlayerType type1 = get_player_type_choice("Player S", type_options);
    players[0] = create_player(name1, 'S', type1);

    string name2 = get_player_name("Player U");
    PlayerType type2 = get_player_type_choice("Player U", type_options);
    players[1] = create_player(name2, 'U', type2);

    return players;
}

Player<char>* SUS_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

Move<char>* SUS_UI::get_move(Player<char>* player) {
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << " (" << player->get_symbol() << ") turn. Enter x y: ";
        cin >> x >> y;
    }
    else {
        // --- SMART AI LOGIC ---
        char symbol = toupper(player->get_symbol());
        vector<vector<char>> current_board = player->get_board_ptr()->get_board_matrix();

        int bestX = -1;
        int bestY = -1;

        // 1. Calculate current score of the board
        int current_score = ui_calculate_sequences(current_board);

        // 2. Try all empty spots to see if we can INCREASE that score
        bool found_scoring_move = false;

        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (current_board[i][j] == '.') {
                    // Simulate move
                    current_board[i][j] = symbol;
                    int new_score = ui_calculate_sequences(current_board);
                    current_board[i][j] = '.'; // Undo simulation

                    if (new_score > current_score) {
                        bestX = i;
                        bestY = j;
                        found_scoring_move = true;
                        cout << player->get_name() << " found a point at " << i << " " << j << endl;
                        break;
                    }
                }
            }
            if (found_scoring_move) break;
        }

        // 3. If no scoring move, use Strategic Positioning
        if (!found_scoring_move) {
            if (symbol == 'S') {
                // S prefers Corners (0,0), (0,2), (2,0), (2,2)
                int corners[4][2] = { {0,0}, {0,2}, {2,0}, {2,2} };
                for (auto& c : corners) {
                    if (current_board[c[0]][c[1]] == '.') {
                        bestX = c[0]; bestY = c[1];
                        break;
                    }
                }
            }
            else { // Symbol is 'U'
                // U prefers Center (1,1)
                if (current_board[1][1] == '.') {
                    bestX = 1; bestY = 1;
                }
            }
        }

        // 4. Fallback: If no strategy applied, pick Random Valid
        if (bestX == -1) {
            do {
                bestX = rand() % 3;
                bestY = rand() % 3;
            } while (current_board[bestX][bestY] != '.');
        }

        x = bestX;
        y = bestY;
        cout << player->get_name() << " plays " << x << " " << y << endl;
    }
    return new Move<char>(x, y, player->get_symbol());
}