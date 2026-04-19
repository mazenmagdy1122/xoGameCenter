/**
 * @file MisereTTT_Classes.cpp
 * @brief Implementation of Misere Tic-Tac-Toe logic.
 */
#include "MisereTTT_Classes.h"
#include <iostream>
#include <cctype>
#include <limits>

using namespace std;


bool checkLine(vector<vector<char>>& board, char player) {
    for (int i = 0; i < 3; ++i)
        if ((board[i][0] == player && board[i][1] == player && board[i][2] == player) ||
            (board[0][i] == player && board[1][i] == player && board[2][i] == player))
            return true;

    if ((board[0][0] == player && board[1][1] == player && board[2][2] == player) ||
        (board[0][2] == player && board[1][1] == player && board[2][0] == player))
        return true;

    return false;
}
int misere_minimax(vector<vector<char>> board, bool isMax, int depth) {
    
    if (checkLine(board, 'X')) return -10 + depth;

    
    if (checkLine(board, 'O')) return +10 - depth;

    bool movesLeft = false;
    for (auto& row : board)
        for (auto c : row)
            if (c == '.') movesLeft = true;

    if (!movesLeft) return 0;

    if (isMax) {
        int best = numeric_limits<int>::min();

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == '.') {
                    board[i][j] = 'X';
                    best = max(best, misere_minimax(board, false, depth + 1));
                    board[i][j] = '.';
                }
            }
        }
        return best;
    }
    else {
        int best = numeric_limits<int>::max();

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == '.') {
                    board[i][j] = 'O';
                    best = min(best, misere_minimax(board, true, depth + 1));
                    board[i][j] = '.';
                }
            }
        }
        return best;
    }
}

pair<int, int> misere_findBestMove(vector<vector<char>>& board, char ai_player) {
    int bestVal = numeric_limits<int>::min();
    pair<int, int> bestMove = { -1, -1 };
    char human_player = (ai_player == 'X') ? 'O' : 'X';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == '.') {
                board[i][j] = ai_player;
                int moveVal = misere_minimax(board, false, 0);
                board[i][j] = '.';

                if (moveVal > bestVal) {
                    bestVal = moveVal;
                    bestMove = { i, j };
                }
            }
        }
    }

    return bestMove;
}

MisereTTT_Board::MisereTTT_Board() : Board(3, 3) {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < columns; j++)
            board[i][j] = blank_symbol;
}

bool MisereTTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if (x >= 0 && x < rows && y >= 0 && y < columns && board[x][y] == blank_symbol) {
        board[x][y] = toupper(mark);
        n_moves++;
        return true;
    }
    return false;
}


bool MisereTTT_Board::is_win(Player<char>* player) {
    return false;
}

bool MisereTTT_Board::is_lose(Player<char>* player) {
    const char sym = player->get_symbol();

    auto all_equal = [&](char a, char b, char c) {
        return a == sym && b == sym && c == sym;
        };

    for (int i = 0; i < 3; i++) {
        if (all_equal(board[i][0], board[i][1], board[i][2])) return true;
        if (all_equal(board[0][i], board[1][i], board[2][i])) return true;
    }

    if (all_equal(board[0][0], board[1][1], board[2][2])) return true;
    if (all_equal(board[0][2], board[1][1], board[2][0])) return true;

    return false;
}

bool MisereTTT_Board::is_draw(Player<char>* player) {
    return (n_moves == 9 && !is_lose(player));
}

bool MisereTTT_Board::game_is_over(Player<char>* player) {
    return is_lose(player) || is_draw(player);
}

MisereTTT_UI::MisereTTT_UI() : UI<char>("Welcome to Misere Tic-Tac-Toe!", 3) {}

Player<char>* MisereTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";
    return new Player<char>(name, symbol, type);
}

Move<char>* MisereTTT_UI::get_move(Player<char>* player) {
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "Enter your move (row col): ";
        cin >> x >> y;
    }
    else {
        MisereTTT_Board* board_ptr = dynamic_cast<MisereTTT_Board*>(player->get_board_ptr());
        vector<vector<char>> board = board_ptr->get_board_matrix();
        pair<int, int> move = misere_findBestMove(board, player->get_symbol());
        x = move.first, y = move.second;
        cout << player->get_name() << " (Computer) chose: " << x << " " << y << endl;
    }
    return new Move<char>(x, y, player->get_symbol());
}
