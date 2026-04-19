/**
 * @file DiamondTTT_Classes.cpp
 * @brief Implementation of Diamond Tic-Tac-Toe logic.
 */

#include "iostream"
#include <iomanip>
#include <cctype>
#include <algorithm>
#include <limits>
#include <cmath>
#include "DiamondTTT_Classes.h"

using namespace std;



vector<vector<pair<int, int>>> getAllLines() {
    vector<vector<pair<int, int>>> all_lines;

    vector<vector<pair<int, int>>> horizontal_lines = {
        {{2,0}, {2,1}, {2,2}},
        {{2,1}, {2,2}, {2,3}},
        {{2,2}, {2,3}, {2,4}},
        {{1,1}, {1,2}, {1,3}},
        {{3,1}, {3,2}, {3,3}}
    };

    vector<vector<pair<int, int>>> vertical_lines = {
        {{0,2}, {1,2}, {2,2}},
        {{1,2}, {2,2}, {3,2}},
        {{2,2}, {3,2}, {4,2}},
        {{1,1}, {2,1}, {3,1}},
        {{1,3}, {2,3}, {3,3}}
    };

    vector<vector<pair<int, int>>> diagonal_lines = {
        {{1,1}, {2,2}, {3,3}},
        {{1,3}, {2,2}, {3,1}},
        {{0,2}, {1,1}, {2,0}},
        {{0,2}, {1,3}, {2,4}},
        {{2,0}, {3,1}, {4,2}},
        {{2,4}, {3,3}, {4,2}}
    };

    vector<vector<pair<int, int>>> horizontal_4_lines = {
        {{2,0}, {2,1}, {2,2}, {2,3}},
        {{2,1}, {2,2}, {2,3}, {2,4}}
    };

    vector<vector<pair<int, int>>> vertical_4_lines = {
        {{0,2}, {1,2}, {2,2}, {3,2}},
        {{1,2}, {2,2}, {3,2}, {4,2}}
    };

    for (auto& line : horizontal_lines) all_lines.push_back(line);
    for (auto& line : vertical_lines) all_lines.push_back(line);
    for (auto& line : diagonal_lines) all_lines.push_back(line);
    for (auto& line : horizontal_4_lines) all_lines.push_back(line);
    for (auto& line : vertical_4_lines) all_lines.push_back(line);

    return all_lines;
}

bool checkWin(const vector<vector<char>>& board, char player) {
    vector<vector<pair<int, int>>> all_lines = getAllLines();

    vector<vector<pair<int, int>>> completed_lines;

    for (auto& line : all_lines) {
        bool complete = true;
        for (auto& pos : line) {
            if (board[pos.first][pos.second] != player) {
                complete = false;
                break;
            }
        }
        if (complete) {
            completed_lines.push_back(line);
        }
    }

    if (completed_lines.size() >= 2) {
        for (size_t i = 0; i < completed_lines.size(); ++i) {
            for (size_t j = i + 1; j < completed_lines.size(); ++j) {
                if ((completed_lines[i].size() == 3 && completed_lines[j].size() == 4) ||
                    (completed_lines[i].size() == 4 && completed_lines[j].size() == 3)) {
                    return true;
                }
            }
        }
    }

    return false;
}

bool isValidCell(int x, int y) {
    return abs(x - 2) + abs(y - 2) <= 2;
}

bool isBoardFull(const vector<vector<char>>& board) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (isValidCell(i, j) && board[i][j] == '.') {
                return false;
            }
        }
    }
    return true;
}

int minimax(vector<vector<char>> board, bool isMax, int depth, int maxDepth, char ai_player, char human_player) {

    if (checkWin(board, ai_player)) return 100 - depth;
    if (checkWin(board, human_player)) return -100 + depth;

    if (isBoardFull(board)) return 0;

    if (depth >= maxDepth) {
        int score = 0;
        vector<vector<pair<int, int>>> all_lines = getAllLines();


        for (auto& line : all_lines) {
            int ai_count = 0, human_count = 0, empty_count = 0;
            for (auto& pos : line) {
                if (board[pos.first][pos.second] == ai_player) ai_count++;
                else if (board[pos.first][pos.second] == human_player) human_count++;
                else if (board[pos.first][pos.second] == '.') empty_count++;
            }


            if (human_count == 0 && ai_count > 0) {
                score += ai_count * ai_count;
            }

            if (ai_count == 0 && human_count > 0) {
                score -= human_count * human_count;
            }
        }
        return score;
    }

    if (isMax) {
        int best = numeric_limits<int>::min();

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (isValidCell(i, j) && board[i][j] == '.') {
                    board[i][j] = ai_player;
                    int eval = minimax(board, false, depth + 1, maxDepth, ai_player, human_player);
                    board[i][j] = '.';
                    best = max(best, eval);
                }
            }
        }
        return best;
    }
    else {
        int best = numeric_limits<int>::max();

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (isValidCell(i, j) && board[i][j] == '.') {
                    board[i][j] = human_player;
                    int eval = minimax(board, true, depth + 1, maxDepth, ai_player, human_player);
                    board[i][j] = '.';
                    best = min(best, eval);
                }
            }
        }
        return best;
    }
}

pair<int, int> findBestMove(vector<vector<char>>& board, char ai_player) {
    int bestVal = numeric_limits<int>::min();
    pair<int, int> bestMove = { -1, -1 };

    char human_player = (ai_player == 'X') ? 'O' : 'X';


    if (isValidCell(2, 2) && board[2][2] == '.') {
        board[2][2] = ai_player;
        if (checkWin(board, ai_player)) {
            board[2][2] = '.';
            return { 2, 2 };
        }
        board[2][2] = '.';
    }


    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (isValidCell(i, j) && board[i][j] == '.') {
                board[i][j] = ai_player;
                if (checkWin(board, ai_player)) {
                    board[i][j] = '.';
                    return { i, j };
                }
                board[i][j] = '.';
            }
        }
    }


    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (isValidCell(i, j) && board[i][j] == '.') {
                board[i][j] = human_player;
                if (checkWin(board, human_player)) {
                    board[i][j] = '.';
                    return { i, j };
                }
                board[i][j] = '.';
            }
        }
    }


    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (isValidCell(i, j) && board[i][j] == '.') {
                board[i][j] = ai_player;
                int moveVal = minimax(board, false, 0, 3, ai_player, human_player);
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

DiamondTTT_Board::DiamondTTT_Board() : Board(5, 5) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (is_valid_cell(i, j)) {
                board[i][j] = blank_symbol;
            }
            else {
                board[i][j] = ' ';
            }
        }
    }
}

bool DiamondTTT_Board::is_valid_cell(int x, int y) const {
    return abs(x - 2) + abs(y - 2) <= 2;
}

bool DiamondTTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if (is_valid_cell(x, y) && board[x][y] == blank_symbol) {
        board[x][y] = toupper(mark);
        n_moves++;
        return true;
    }
    return false;
}

vector<vector<pair<int, int>>> DiamondTTT_Board::get_all_lines() {
    return getAllLines();
}

bool DiamondTTT_Board::is_line_completed(const vector<pair<int, int>>& line, char symbol) {
    for (auto& pos : line) {
        if (board[pos.first][pos.second] != symbol) {
            return false;
        }
    }
    return true;
}

string DiamondTTT_Board::get_line_direction(const vector<pair<int, int>>& line) {
    int dx = line[1].first - line[0].first;
    int dy = line[1].second - line[0].second;

    if (dx == 0) return "horizontal";
    if (dy == 0) return "vertical";
    if (dx == dy) return "diagonal";
    return "anti-diagonal";
}

bool DiamondTTT_Board::is_win(Player<char>* player) {
    char symbol = player->get_symbol();
    return checkWin(board, symbol);
}

bool DiamondTTT_Board::is_draw(Player<char>* player) {
    return (n_moves >= 13) && !is_win(player);
}

bool DiamondTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

DiamondTTT_UI::DiamondTTT_UI() : UI<char>("Welcome to Diamond Tic-Tac-Toe!", 3) {
    cout << "Board: 5x5 diamond shape" << endl;
    cout << "Win: Complete both a line of 3 and a line of 4" << endl;
    cout << "Lines must be different directions and share one mark" << endl;
}

Player<char>* DiamondTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer") << " player: " << name << " (" << symbol << ")\n";
    return new Player<char>(name, symbol, type);
}

Move<char>* DiamondTTT_UI::get_move(Player<char>* player) {
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << " (" << player->get_symbol() << "), enter your move (x y, 0-4): ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        DiamondTTT_Board* board_ptr = dynamic_cast<DiamondTTT_Board*>(player->get_board_ptr());

        vector<vector<char>> board = board_ptr->get_board_matrix();
        pair<int, int> move = findBestMove(board, player->get_symbol());
        x = move.first;
        y = move.second;

        cout << player->get_name() << " plays at (" << x << ", " << y << ")" << endl;
    }

    return new Move<char>(x, y, player->get_symbol());
}