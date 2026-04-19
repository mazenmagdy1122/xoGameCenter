/**
 * @file FourByFourTTT_Classes.cpp
 * @brief Implementation of 4x4 Tic-Tac-Toe logic.
 */
#include <iostream>
#include <iomanip>
#include <cctype>
#include <cmath>
#include "FourByFourTTT_Classes.h"

using namespace std;

FourByFourTTT_Board::FourByFourTTT_Board() : Board(4, 4) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
    
    board[0][0] = 'X';
    board[0][3] = 'X';
    board[3][0] = 'X';
    board[3][3] = 'X';
    
    board[0][1] = 'O';
    board[0][2] = 'O';
    board[3][1] = 'O';
    board[3][2] = 'O';
}

bool FourByFourTTT_Board::update_board(Move<char>* move) {
    FourByFourTTT_Move* special_move = static_cast<FourByFourTTT_Move*>(move);
    
    if (special_move == nullptr) {
        return false;
    }
    
    int from_x = special_move->get_from_x();
    int from_y = special_move->get_from_y();
    int to_x = special_move->get_x();
    int to_y = special_move->get_y();
    char symbol = special_move->get_symbol();
    
    if (from_x < 0 || from_x >= rows || from_y < 0 || from_y >= columns) {
        return false;
    }
    
    if (to_x < 0 || to_x >= rows || to_y < 0 || to_y >= columns) {
        return false;
    }
    
    if (board[from_x][from_y] != toupper(symbol)) {
        return false;
    }
    
    if (board[to_x][to_y] != blank_symbol) {
        return false;
    }
    
    int dx = abs(to_x - from_x);
    int dy = abs(to_y - from_y);
    
    if (!((dx == 1 && dy == 0) || (dx == 0 && dy == 1))) {
        return false;
    }
    
    board[to_x][to_y] = toupper(symbol);
    board[from_x][from_y] = blank_symbol;
    n_moves++;
    
    return true;
}

bool FourByFourTTT_Board::check_three_in_row(char symbol) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j <= columns - 3; ++j) {
            if (board[i][j] == symbol && 
                board[i][j + 1] == symbol && 
                board[i][j + 2] == symbol) {
                return true;
            }
        }
    }
    
    for (int j = 0; j < columns; ++j) {
        for (int i = 0; i <= rows - 3; ++i) {
            if (board[i][j] == symbol && 
                board[i + 1][j] == symbol && 
                board[i + 2][j] == symbol) {
                return true;
            }
        }
    }
    
    for (int i = 0; i <= rows - 3; ++i) {
        for (int j = 0; j <= columns - 3; ++j) {
            if (board[i][j] == symbol && 
                board[i + 1][j + 1] == symbol && 
                board[i + 2][j + 2] == symbol) {
                return true;
            }
        }
    }
    
    for (int i = 0; i <= rows - 3; ++i) {
        for (int j = 2; j < columns; ++j) {
            if (board[i][j] == symbol && 
                board[i + 1][j - 1] == symbol && 
                board[i + 2][j - 2] == symbol) {
                return true;
            }
        }
    }
    
    return false;
}

bool FourByFourTTT_Board::is_win(Player<char>* player) {
    return check_three_in_row(player->get_symbol());
}

bool FourByFourTTT_Board::is_draw(Player<char>* player) {
    return false;
}

bool FourByFourTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player);
}

FourByFourTTT_Move::FourByFourTTT_Move(int fx, int fy, int tx, int ty, char symbol) 
    : Move<char>(tx, ty, symbol), from_x(fx), from_y(fy) {}

FourByFourTTT_UI::FourByFourTTT_UI() : UI<char>("4x4 Tic-Tac-Toe Game", 3) {
    cout << "Move your tokens to adjacent squares. First to get 3 in a row wins!" << endl;
}

Player<char>* FourByFourTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Move<char>* FourByFourTTT_UI::get_move(Player<char>* player) {
    int from_x, from_y, to_x, to_y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nEnter source position (x y) and destination (x y): ";
        cin >> from_x >> from_y >> to_x >> to_y;
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        Board<char>* board_ptr = player->get_board_ptr();
        if (board_ptr == nullptr) {
            return new FourByFourTTT_Move(0, 0, 0, 0, player->get_symbol());
        }
        
        vector<vector<char>> board_matrix = board_ptr->get_board_matrix();
        char symbol = toupper(player->get_symbol());
        char opponent = (symbol == 'X') ? 'O' : 'X';
        
        vector<pair<int, int>> my_tokens;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (board_matrix[i][j] == symbol) {
                    my_tokens.push_back({i, j});
                }
            }
        }
        
        if (my_tokens.empty()) {
            return new FourByFourTTT_Move(0, 0, 0, 0, player->get_symbol());
        }
        
        int best_score = -1000;
        from_x = my_tokens[0].first;
        from_y = my_tokens[0].second;
        to_x = from_x;
        to_y = from_y;
        
        for (auto& token : my_tokens) {
            int fx = token.first;
            int fy = token.second;
            
            int dx[] = {-1, 1, 0, 0};
            int dy[] = {0, 0, -1, 1};
            
            for (int dir = 0; dir < 4; ++dir) {
                int tx = fx + dx[dir];
                int ty = fy + dy[dir];
                
                if (tx >= 0 && tx < 4 && ty >= 0 && ty < 4 && board_matrix[tx][ty] == '.') {
                    int score = 0;
                    
                    vector<vector<char>> temp = board_matrix;
                    temp[tx][ty] = symbol;
                    temp[fx][fy] = '.';
                    
                    for (int i = 0; i < 4; ++i) {
                        for (int j = 0; j <= 1; ++j) {
                            if (temp[i][j] == symbol && temp[i][j+1] == symbol && temp[i][j+2] == symbol)
                                score += 100;
                        }
                    }
                    
                    for (int j = 0; j < 4; ++j) {
                        for (int i = 0; i <= 1; ++i) {
                            if (temp[i][j] == symbol && temp[i+1][j] == symbol && temp[i+2][j] == symbol)
                                score += 100;
                        }
                    }
                    
                    for (int i = 0; i <= 1; ++i) {
                        for (int j = 0; j <= 1; ++j) {
                            if (temp[i][j] == symbol && temp[i+1][j+1] == symbol && temp[i+2][j+2] == symbol)
                                score += 100;
                        }
                    }
                    
                    for (int i = 0; i <= 1; ++i) {
                        for (int j = 2; j < 4; ++j) {
                            if (temp[i][j] == symbol && temp[i+1][j-1] == symbol && temp[i+2][j-2] == symbol)
                                score += 100;
                        }
                    }
                    
                    if ((tx == 1 || tx == 2) && (ty == 1 || ty == 2)) score += 5;
                    
                    if (score > best_score) {
                        best_score = score;
                        from_x = fx;
                        from_y = fy;
                        to_x = tx;
                        to_y = ty;
                    }
                }
            }
        }
        
        cout << "Computer moves from (" << from_x << ", " << from_y 
             << ") to (" << to_x << ", " << to_y << ")" << endl;
    }
    
    return new FourByFourTTT_Move(from_x, from_y, to_x, to_y, player->get_symbol());
}
