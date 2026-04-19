/**
 * @file FiveByFiveTTT_Classes.cpp
 * @brief Implementation of 5x5 Tic-Tac-Toe logic.
 */
#include <iostream>
#include <iomanip>
#include <cctype>
#include <vector>
#include <algorithm>
#include "FiveByFiveTTT_Classes.h"

using namespace std;

FiveByFiveTTT_Board::FiveByFiveTTT_Board() : Board(5, 5) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool FiveByFiveTTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
        (board[x][y] == blank_symbol)) {
        
        n_moves++;
        board[x][y] = toupper(mark);
        return true;
    }
    return false;
}

int FiveByFiveTTT_Board::count_three_in_a_row(char symbol) {
    int count = 0;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j <= columns - 3; ++j) {
            if (board[i][j] == symbol && 
                board[i][j + 1] == symbol && 
                board[i][j + 2] == symbol) {
                count++;
            }
        }
    }

    for (int j = 0; j < columns; ++j) {
        for (int i = 0; i <= rows - 3; ++i) {
            if (board[i][j] == symbol && 
                board[i + 1][j] == symbol && 
                board[i + 2][j] == symbol) {
                count++;
            }
        }
    }

    for (int i = 0; i <= rows - 3; ++i) {
        for (int j = 0; j <= columns - 3; ++j) {
            if (board[i][j] == symbol && 
                board[i + 1][j + 1] == symbol && 
                board[i + 2][j + 2] == symbol) {
                count++;
            }
        }
    }

    for (int i = 0; i <= rows - 3; ++i) {
        for (int j = 2; j < columns; ++j) {
            if (board[i][j] == symbol && 
                board[i + 1][j - 1] == symbol && 
                board[i + 2][j - 2] == symbol) {
                count++;
            }
        }
    }

    return count;
}

bool FiveByFiveTTT_Board::is_win(Player<char>* player) {
    if (n_moves < 24) return false;
    
    player_x_score = count_three_in_a_row('X');
    player_o_score = count_three_in_a_row('O');

    cout << "\nGame Over! Final Scores:" << endl;
    cout << "Player X: " << player_x_score << " three-in-a-row sequences" << endl;
    cout << "Player O: " << player_o_score << " three-in-a-row sequences" << endl;

    char sym = player->get_symbol();
    if (sym == 'X') {
        return player_x_score > player_o_score;
    } else {
        return player_o_score > player_x_score;
    }
}

bool FiveByFiveTTT_Board::is_lose(Player<char>* player) {
    if (n_moves < 24) return false;
    
    player_x_score = count_three_in_a_row('X');
    player_o_score = count_three_in_a_row('O');

    char sym = player->get_symbol();
    if (sym == 'X') {
        return player_x_score < player_o_score;
    } else {
        return player_o_score < player_x_score;
    }
}

bool FiveByFiveTTT_Board::is_draw(Player<char>* player) {
    if (n_moves < 24) return false;
    
    player_x_score = count_three_in_a_row('X');
    player_o_score = count_three_in_a_row('O');

    cout << "\nGame Over! Final Scores:" << endl;
    cout << "Player X: " << player_x_score << " three-in-a-row sequences" << endl;
    cout << "Player O: " << player_o_score << " three-in-a-row sequences" << endl;

    return player_x_score == player_o_score;
}

bool FiveByFiveTTT_Board::game_is_over(Player<char>* player) {
    return n_moves >= 24;
}

FiveByFiveTTT_UI::FiveByFiveTTT_UI() : UI<char>("5x5 Tic-Tac-Toe Game", 3) {
    cout << "The player with the most three-in-a-row sequences wins!" << endl;
}

Player<char>* FiveByFiveTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

int evaluate_move_quality(const vector<vector<char>>& board, int x, int y, char symbol, char opponent) {
    int score = 0;
    
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};
    
    for (int dir = 0; dir < 4; ++dir) {
        int my_count = 1;
        int opp_count = 0;
        int empty_count = 0;
        
        for (int step = 1; step <= 2; ++step) {
            int nx = x + dx[dir] * step;
            int ny = y + dy[dir] * step;
            if (nx >= 0 && nx < 5 && ny >= 0 && ny < 5) {
                if (board[nx][ny] == symbol) my_count++;
                else if (board[nx][ny] == opponent) opp_count++;
                else empty_count++;
            }
        }
        
        for (int step = 1; step <= 2; ++step) {
            int nx = x - dx[dir] * step;
            int ny = y - dy[dir] * step;
            if (nx >= 0 && nx < 5 && ny >= 0 && ny < 5) {
                if (board[nx][ny] == symbol) my_count++;
                else if (board[nx][ny] == opponent) opp_count++;
                else empty_count++;
            }
        }
        
        if (my_count >= 3) score += 100;
        else if (my_count == 2 && empty_count >= 1) score += 10;
        else if (my_count == 1 && empty_count >= 2) score += 3;
        
        if (opp_count >= 2) score += 50;
    }
    
    if ((x == 2 && y == 2)) score += 5;
    else if ((x >= 1 && x <= 3) && (y >= 1 && y <= 3)) score += 3;
    
    return score;
}

Move<char>* FiveByFiveTTT_UI::get_move(Player<char>* player) {
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nPlease enter your move x and y (0 to 4): ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        Board<char>* board_ptr = player->get_board_ptr();
        vector<vector<char>> board_matrix = board_ptr->get_board_matrix();
        
        char my_symbol = toupper(player->get_symbol());
        char opponent = (my_symbol == 'X') ? 'O' : 'X';
        
        int best_score = -1;
        x = -1;
        y = -1;
        
        vector<pair<int, pair<int, int>>> moves;
        
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                if (board_matrix[i][j] == '.') {
                    int score = evaluate_move_quality(board_matrix, i, j, my_symbol, opponent);
                    moves.push_back({score, {i, j}});
                }
            }
        }
        
        sort(moves.rbegin(), moves.rend());
        
        if (!moves.empty()) {
            x = moves[0].second.first;
            y = moves[0].second.second;
        }
        
        cout << "Computer plays at (" << x << ", " << y << ")" << endl;
    }
    return new Move<char>(x, y, player->get_symbol());
}
