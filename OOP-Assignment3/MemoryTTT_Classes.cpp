/**
 * @file MemoryTTT_Classes.cpp
 * @brief Implementation of Memory Tic-Tac-Toe logic.
 */
#include <iostream>
#include <iomanip>
#include <cctype>
#include "MemoryTTT_Classes.h"

using namespace std;

MemoryTTT_Board::MemoryTTT_Board() : Board(3, 3) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
    
    hidden_board = board;
}

bool MemoryTTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

    if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
        (hidden_board[x][y] == blank_symbol)) {
        
        n_moves++;
        hidden_board[x][y] = toupper(mark);
        board[x][y] = '?';
        return true;
    }
    return false;
}

bool MemoryTTT_Board::check_three_in_row(char symbol) {
    for (int i = 0; i < rows; ++i) {
        if (hidden_board[i][0] == symbol && hidden_board[i][1] == symbol && hidden_board[i][2] == symbol)
            return true;
    }
    
    for (int j = 0; j < columns; ++j) {
        if (hidden_board[0][j] == symbol && hidden_board[1][j] == symbol && hidden_board[2][j] == symbol)
            return true;
    }
    
    if (hidden_board[0][0] == symbol && hidden_board[1][1] == symbol && hidden_board[2][2] == symbol)
        return true;
    
    if (hidden_board[0][2] == symbol && hidden_board[1][1] == symbol && hidden_board[2][0] == symbol)
        return true;
    
    return false;
}

bool MemoryTTT_Board::is_win(Player<char>* player) {
    return check_three_in_row(player->get_symbol());
}

bool MemoryTTT_Board::is_draw(Player<char>* player) {
    return n_moves == 9 && !is_win(player);
}

bool MemoryTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

MemoryTTT_UI::MemoryTTT_UI() : UI<char>("Memory Tic-Tac-Toe Game", 3) {
    cout << "Marks are hidden after placement. Remember where you played!" << endl;
    for (int i = 0; i < 3; ++i) {
        memory_board.push_back(vector<char>(3, '.'));
    }
}

Player<char>* MemoryTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";
    return new Player<char>(name, symbol, type);
}

void MemoryTTT_UI::display_board_matrix(const vector<vector<char>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;

    int rows = matrix.size();
    int cols = matrix[0].size();

    cout << "\n    ";
    for (int j = 0; j < cols; ++j)
        cout << setw(cell_width + 1) << j;
    cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        cout << setw(2) << i << " |";
        for (int j = 0; j < cols; ++j) {
            cout << setw(cell_width) << matrix[i][j] << " |";
        }
        cout << "\n   " << string((cell_width + 2) * cols, '-') << "\n";
    }
    cout << endl;
}

Move<char>* MemoryTTT_UI::get_move(Player<char>* player) {
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nEnter your move x and y (0 to 2): ";
        cin >> x >> y;
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        Board<char>* board_ptr = player->get_board_ptr();
        MemoryTTT_Board* mem_board = dynamic_cast<MemoryTTT_Board*>(board_ptr);
        
        if (mem_board != nullptr) {
            vector<vector<char>> hidden = mem_board->get_hidden_board();
            
            do {
                x = rand() % 3;
                y = rand() % 3;
            } while (hidden[x][y] != '.');
        } else {
            x = rand() % 3;
            y = rand() % 3;
        }
        
        cout << "Computer plays at (" << x << ", " << y << ")" << endl;
    }
    
    return new Move<char>(x, y, player->get_symbol());
}
