/**
 * @file ObstacleTTT_Classes.cpp
 * @brief Implementation of Obstacle Tic-Tac-Toe logic.
 */
#include <iostream>
#include <iomanip>
#include <cctype>
#include <cstdlib>
#include "ObstacleTTT_Classes.h"

using namespace std;

ObstacleTTT_Board::ObstacleTTT_Board() : Board(6, 6) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

void ObstacleTTT_Board::add_random_obstacles() {
    int obstacles_added = 0;
    int attempts = 0;
    
    while (obstacles_added < 2 && attempts < 100) {
        int x = rand() % rows;
        int y = rand() % columns;
        
        if (board[x][y] == blank_symbol) {
            board[x][y] = obstacle_symbol;
            obstacles_added++;
            cout << "Obstacle added at (" << x << ", " << y << ")" << endl;
        }
        attempts++;
    }
}

bool ObstacleTTT_Board::update_board(Move<char>* move) {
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

bool ObstacleTTT_Board::check_four_in_row(char symbol) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j <= columns - 4; ++j) {
            if (board[i][j] == symbol && 
                board[i][j + 1] == symbol && 
                board[i][j + 2] == symbol && 
                board[i][j + 3] == symbol) {
                return true;
            }
        }
    }

    for (int j = 0; j < columns; ++j) {
        for (int i = 0; i <= rows - 4; ++i) {
            if (board[i][j] == symbol && 
                board[i + 1][j] == symbol && 
                board[i + 2][j] == symbol && 
                board[i + 3][j] == symbol) {
                return true;
            }
        }
    }

    for (int i = 0; i <= rows - 4; ++i) {
        for (int j = 0; j <= columns - 4; ++j) {
            if (board[i][j] == symbol && 
                board[i + 1][j + 1] == symbol && 
                board[i + 2][j + 2] == symbol && 
                board[i + 3][j + 3] == symbol) {
                return true;
            }
        }
    }

    for (int i = 0; i <= rows - 4; ++i) {
        for (int j = 3; j < columns; ++j) {
            if (board[i][j] == symbol && 
                board[i + 1][j - 1] == symbol && 
                board[i + 2][j - 2] == symbol && 
                board[i + 3][j - 3] == symbol) {
                return true;
            }
        }
    }

    return false;
}

bool ObstacleTTT_Board::is_win(Player<char>* player) {
    return check_four_in_row(player->get_symbol());
}

bool ObstacleTTT_Board::is_draw(Player<char>* player) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == blank_symbol) {
                return false;
            }
        }
    }
    return !is_win(player);
}

bool ObstacleTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

void ObstacleTTT_Board::increment_round() {
    round_count++;
    if (round_count % 2 == 0) {
        cout << "\n=== Round " << (round_count / 2) << " complete! Adding obstacles... ===" << endl;
        add_random_obstacles();
    }
}

ObstacleTTT_UI::ObstacleTTT_UI() : UI<char>("Welcome to FCAI Obstacle Tic-Tac-Toe Game", 3) {
    cout << "Get four in a row to win!" << endl;
    cout << "Two obstacles are added after each round (both players move)." << endl;
}

Player<char>* ObstacleTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Move<char>* ObstacleTTT_UI::get_move(Player<char>* player) {
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nPlease enter your move x and y (0 to 5): ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        Board<char>* board_ptr = player->get_board_ptr();
        if (board_ptr == nullptr) {
            cerr << "Error: Board pointer is null!" << endl;
            return new Move<char>(0, 0, player->get_symbol());
        }
        
        vector<vector<char>> board_matrix = board_ptr->get_board_matrix();
        
        do {
            x = rand() % 6;
            y = rand() % 6;
        } while (board_matrix[x][y] != '.');
        
        cout << "Computer plays at (" << x << ", " << y << ")" << endl;
    }
    return new Move<char>(x, y, player->get_symbol());
}
