/**
 * @file PyramidTTT_Classes.cpp
 * @brief Implementation of Pyramid Tic-Tac-Toe logic.
 */
#include <iostream>
#include <iomanip>
#include <cctype>
#include <vector>
#include <limits>
#include "PyramidTTT_Classes.h"

using namespace std;

PyramidTTT_Board::PyramidTTT_Board() : Board(3, 5) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = ' ';
    
    board[0][2] = blank_symbol;
    board[1][1] = blank_symbol;
    board[1][2] = blank_symbol;
    board[1][3] = blank_symbol;
    board[2][0] = blank_symbol;
    board[2][1] = blank_symbol;
    board[2][2] = blank_symbol;
    board[2][3] = blank_symbol;
    board[2][4] = blank_symbol;
}

bool PyramidTTT_Board::is_valid_position(int x, int y) {
    if (x < 0 || x >= rows || y < 0 || y >= columns) return false;
    if (x == 0 && y != 2) return false;
    if (x == 1 && (y < 1 || y > 3)) return false;
    return true;
}

bool PyramidTTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if (is_valid_position(x, y) && board[x][y] == blank_symbol) {
        n_moves++;
        board[x][y] = toupper(mark);
        return true;
    }
    return false;
}

bool PyramidTTT_Board::check_three_in_row(char symbol) {
    if (board[2][0] == symbol && board[2][1] == symbol && board[2][2] == symbol) return true;
    if (board[2][1] == symbol && board[2][2] == symbol && board[2][3] == symbol) return true;
    if (board[2][2] == symbol && board[2][3] == symbol && board[2][4] == symbol) return true;
    
    if (board[0][2] == symbol && board[1][2] == symbol && board[2][2] == symbol) return true;
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) return true;
    if (board[0][2] == symbol && board[1][3] == symbol && board[2][4] == symbol) return true;
    
    return false;
}

bool PyramidTTT_Board::is_win(Player<char>* player) {
    return check_three_in_row(player->get_symbol());
}

bool PyramidTTT_Board::is_draw(Player<char>* player) {
    return n_moves == 9 && !is_win(player);
}

bool PyramidTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

PyramidTTT_UI::PyramidTTT_UI() : UI<char>("Pyramid Tic-Tac-Toe Game", 3) {
    cout << "Get three in a row to win!" << endl;
}

Player<char>* PyramidTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";
    return new Player<char>(name, symbol, type);
}

int minimax_pyramid(vector<vector<char>>& board, int depth, bool is_maximizing, char ai_symbol, char human_symbol, int alpha, int beta) {
    auto check_win = [&](char sym) {
        if (board[2][0] == sym && board[2][1] == sym && board[2][2] == sym) return true;
        if (board[2][1] == sym && board[2][2] == sym && board[2][3] == sym) return true;
        if (board[2][2] == sym && board[2][3] == sym && board[2][4] == sym) return true;
        if (board[0][2] == sym && board[1][2] == sym && board[2][2] == sym) return true;
        if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) return true;
        if (board[0][2] == sym && board[1][3] == sym && board[2][4] == sym) return true;
        return false;
    };
    
    if (check_win(ai_symbol)) return 10 - depth;
    if (check_win(human_symbol)) return depth - 10;
    
    bool has_moves = false;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == '.') {
                has_moves = true;
                break;
            }
        }
        if (has_moves) break;
    }
    if (!has_moves) return 0;
    
    if (depth >= 6) return 0;
    
    if (is_maximizing) {
        int max_eval = numeric_limits<int>::min();
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 5; ++j) {
                if (board[i][j] == '.') {
                    board[i][j] = ai_symbol;
                    int eval = minimax_pyramid(board, depth + 1, false, ai_symbol, human_symbol, alpha, beta);
                    board[i][j] = '.';
                    max_eval = max(max_eval, eval);
                    alpha = max(alpha, eval);
                    if (beta <= alpha) break;
                }
            }
        }
        return max_eval;
    } else {
        int min_eval = numeric_limits<int>::max();
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 5; ++j) {
                if (board[i][j] == '.') {
                    board[i][j] = human_symbol;
                    int eval = minimax_pyramid(board, depth + 1, true, ai_symbol, human_symbol, alpha, beta);
                    board[i][j] = '.';
                    min_eval = min(min_eval, eval);
                    beta = min(beta, eval);
                    if (beta <= alpha) break;
                }
            }
        }
        return min_eval;
    }
}

Move<char>* PyramidTTT_UI::get_move(Player<char>* player) {
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nEnter your move x and y: ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        Board<char>* board_ptr = player->get_board_ptr();
        vector<vector<char>> board_matrix = board_ptr->get_board_matrix();
        
        char ai_symbol = toupper(player->get_symbol());
        char human_symbol = (ai_symbol == 'X') ? 'O' : 'X';
        
        int best_score = numeric_limits<int>::min();
        x = -1;
        y = -1;
        
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 5; ++j) {
                if (board_matrix[i][j] == '.') {
                    board_matrix[i][j] = ai_symbol;
                    int score = minimax_pyramid(board_matrix, 0, false, ai_symbol, human_symbol, 
                                               numeric_limits<int>::min(), numeric_limits<int>::max());
                    board_matrix[i][j] = '.';
                    
                    if (score > best_score) {
                        best_score = score;
                        x = i;
                        y = j;
                    }
                }
            }
        }
        
        cout << "Computer plays at (" << x << ", " << y << ")" << endl;
    }
    return new Move<char>(x, y, player->get_symbol());
}
