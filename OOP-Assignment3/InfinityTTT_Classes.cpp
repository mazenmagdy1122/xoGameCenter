/**
 * @file InfinityTTT_Classes.cpp
 * @brief Implementation of Infinity Tic-Tac-Toe logic.
 */

#include "InfinityTTT_Classes.h"

#include <iostream>
#include <iomanip>
#include <cctype>



InfinityTTT_Board::InfinityTTT_Board() : Board(3, 3) {
    
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            board[i][j] = blank_symbol;
        }
    }
}

bool InfinityTTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char mark = move->get_symbol();

  
    if (x >= 0 && x < rows && y >= 0 && y < columns && board[x][y] == blank_symbol) {

        
        board[x][y] = toupper(mark);

        
        move_history.push({ x, y });


        
        if (move_history.size() > 6) {
            
            pair<int, int> oldest_move = move_history.front();

           
            move_history.pop();

           
            board[oldest_move.first][oldest_move.second] = blank_symbol;
        }

        n_moves++; 
        return true;
    }

    
    return false;
}

bool InfinityTTT_Board::is_win(Player<char>* player) {
    
    const char sym = player->get_symbol();

    auto all_equal = [&](char a, char b, char c) {
        return a == b && b == c && a == sym;
        };

    
    for (int i = 0; i < 3; ++i) {
        if (all_equal(board[i][0], board[i][1], board[i][2]) ||
            all_equal(board[0][i], board[1][i], board[2][i]))
            return true;
    }

    
    if (all_equal(board[0][0], board[1][1], board[2][2]) ||
        all_equal(board[0][2], board[1][1], board[2][0]))
        return true;

    return false;
}

bool InfinityTTT_Board::is_draw(Player<char>* player) {
    
    return false;
}

bool InfinityTTT_Board::game_is_over(Player<char>* player) {
   
    return is_win(player);
}

bool InfinityTTT_Board::is_lose(Player<char>* player) {
   
    return false;
}


//---------------------------------------
// InfinityTTT_UI Implementation
//---------------------------------------

InfinityTTT_UI::InfinityTTT_UI() : UI<char>("Welcome to Infinity Tic-Tac-Toe!", 3) {}

Player<char>* InfinityTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";
    return new Player<char>(name, symbol, type);
}

Move<char>* InfinityTTT_UI::get_move(Player<char>* player) {
   
    int x, y;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << "'s turn. Enter your move (row col): ";
        cin >> x >> y;
    }
    else {
       
        do {
            x = rand() % 3;
            y = rand() % 3;
        } while (player->get_board_ptr()->get_board_matrix()[x][y] != '.');

        cout << player->get_name() << " (Computer) chose: " << x << " " << y << endl;
    }
    return new Move<char>(x, y, player->get_symbol());
}