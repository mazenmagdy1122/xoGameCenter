/**
 * @file FourInARow_Classes.cpp
 * @brief Implementation of Four-in-a-Row logic with Heuristic AI.
 */
#include "FourInARow_Classes.h"
#include <iostream>
#include <iomanip>
#include <cctype>
#include <vector>

using namespace std;

//---------------------------------------
// FourInARow_Board Implementation
//---------------------------------------

FourInARow_Board::FourInARow_Board() : Board(6, 7) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            board[i][j] = blank_symbol;
        }
    }
}

bool FourInARow_Board::update_board(Move<char>* move) {
    int col = move->get_y();
    char mark = move->get_symbol();

    if (col < 0 || col >= columns) return false;

    // Gravity logic: Find the first empty spot from bottom up
    for (int i = rows - 1; i >= 0; --i) {
        if (board[i][col] == blank_symbol) {
            board[i][col] = toupper(mark);
            n_moves++;
            return true;
        }
    }
    return false;
}

bool FourInARow_Board::is_win(Player<char>* player) {
    char sym = toupper(player->get_symbol());

    // Horizontal
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns - 3; ++j) {
            if (board[i][j] == sym && board[i][j + 1] == sym &&
                board[i][j + 2] == sym && board[i][j + 3] == sym) return true;
        }
    }
    // Vertical
    for (int i = 0; i < rows - 3; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == sym && board[i + 1][j] == sym &&
                board[i + 2][j] == sym && board[i + 3][j] == sym) return true;
        }
    }
    // Diagonal (/)
    for (int i = 3; i < rows; ++i) {
        for (int j = 0; j < columns - 3; ++j) {
            if (board[i][j] == sym && board[i - 1][j + 1] == sym &&
                board[i - 2][j + 2] == sym && board[i - 3][j + 3] == sym) return true;
        }
    }
    // Anti-Diagonal (\)
    for (int i = 0; i < rows - 3; ++i) {
        for (int j = 0; j < columns - 3; ++j) {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym &&
                board[i + 2][j + 2] == sym && board[i + 3][j + 3] == sym) return true;
        }
    }
    return false;
}

bool FourInARow_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

bool FourInARow_Board::is_draw(Player<char>* player) {
    return (n_moves == rows * columns) && !is_win(player);
}

//---------------------------------------
// FourInARow_UI Implementation
//---------------------------------------

FourInARow_UI::FourInARow_UI() : UI<char>("Welcome to Four-in-a-row!", 3) {}

Player<char>* FourInARow_UI::create_player(string& name, char symbol, PlayerType type) {
    return new Player<char>(name, symbol, type);
}

// --- AI HELPER: Checks if placing 'symbol' in 'col' results in a win ---
bool FourInARow_UI::check_win_simulation(vector<vector<char>> matrix, int col, char symbol) {
    int rows = 6;
    int cols = 7;
    int r = -1;

    // 1. Simulate Gravity: Find where the piece lands
    for (int i = rows - 1; i >= 0; --i) {
        if (matrix[i][col] == '.') {
            r = i;
            break;
        }
    }
    if (r == -1) return false; // Column full, cannot move here

    // 2. Place the piece temporarily
    matrix[r][col] = toupper(symbol);

    // 3. Check for 4-in-a-row (Simplified win check on the matrix)
    char sym = toupper(symbol);

    // Horizontal
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols - 3; ++j) {
            if (matrix[i][j] == sym && matrix[i][j + 1] == sym &&
                matrix[i][j + 2] == sym && matrix[i][j + 3] == sym) return true;
        }
    }
    // Vertical
    for (int i = 0; i < rows - 3; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == sym && matrix[i + 1][j] == sym &&
                matrix[i + 2][j] == sym && matrix[i + 3][j] == sym) return true;
        }
    }
    // Diagonals
    for (int i = 3; i < rows; ++i) {
        for (int j = 0; j < cols - 3; ++j) {
            if (matrix[i][j] == sym && matrix[i - 1][j + 1] == sym &&
                matrix[i - 2][j + 2] == sym && matrix[i - 3][j + 3] == sym) return true;
        }
    }
    for (int i = 0; i < rows - 3; ++i) {
        for (int j = 0; j < cols - 3; ++j) {
            if (matrix[i][j] == sym && matrix[i + 1][j + 1] == sym &&
                matrix[i + 2][j + 2] == sym && matrix[i + 3][j + 3] == sym) return true;
        }
    }
    return false;
}

Move<char>* FourInARow_UI::get_move(Player<char>* player) {
    int col;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << " (" << player->get_symbol() << ") turn. Enter Column (0-6): ";
        cin >> col;
    }
    else {
        // --- SMART AI LOGIC ---

        // 1. Setup
        char aiSym = player->get_symbol();
        char humanSym = (aiSym == 'X') ? 'O' : 'X';
        vector<vector<char>> currentBoard = player->get_board_ptr()->get_board_matrix();

        // Find valid columns (not full)
        vector<int> valid_cols;
        for (int c = 0; c < 7; c++) {
            if (currentBoard[0][c] == '.') valid_cols.push_back(c);
        }

        // 2. Strategy: Win -> Block -> Random
        int bestCol = -1;

        // A. Can I win right now?
        for (int c : valid_cols) {
            if (check_win_simulation(currentBoard, c, aiSym)) {
                bestCol = c;
                cout << player->get_name() << " sees a winning move!" << endl;
                break;
            }
        }

        // B. If I can't win, must I block the human?
        if (bestCol == -1) {
            for (int c : valid_cols) {
                if (check_win_simulation(currentBoard, c, humanSym)) {
                    bestCol = c;
                    cout << player->get_name() << " is blocking you!" << endl;
                    break;
                }
            }
        }

        // C. Fallback: Pick a random valid column
        if (bestCol == -1) {
            if (!valid_cols.empty()) {
                bestCol = valid_cols[rand() % valid_cols.size()];
            }
            else {
                bestCol = 0; // Should not happen if game isn't over
            }
        }

        col = bestCol;
        cout << player->get_name() << " chooses column " << col << endl;
    }

    return new Move<char>(0, col, player->get_symbol());
}