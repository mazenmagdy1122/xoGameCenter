/**
 * @file NumericalTTTClasses.cpp
 * @brief Implementation of Numerical Tic-Tac-Toe logic.
 *//**
 * @file NumericalTTTClasses.cpp
 * @brief Implementation of Numerical Tic-Tac-Toe logic.
 */
#include "NumericalTTTClasses.h"
//--------------------------------------- IMPLEMENTATION

#include <iostream>
#include <iomanip>
#include <cctype>

using namespace std;

//--------------------------------------- X_O_Board Implementation

NumericalTTT_Board::NumericalTTT_Board() : Board(3, 3) {
    // Initialize all cells with blank_symbol
    used_numbers.resize(10, false);
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
}

bool NumericalTTT_Board::is_number_available(int number) const {
    if (number < 1 || number > 9) return false;
    return !used_numbers[number];
}
vector<int> NumericalTTT_Board::get_available_odd_numbers() const {
    vector<int> available;
    for (int i = 1; i <= 9; i += 2) {
        if (!used_numbers[i]) available.push_back(i);
    }
    return available;
}

vector<int> NumericalTTT_Board::get_available_even_numbers() const {
    vector<int> available;
    for (int i = 2; i <= 8; i += 2) {
        if (!used_numbers[i]) available.push_back(i);
    }
    return available;
}
NumericalTTT_Move::NumericalTTT_Move(int x, int y, char symbol,int value)
    : Move<char>(x, y, symbol), value(value){}

bool NumericalTTT_Board::update_board(Move<char>* move) {
    NumericalTTT_Move* special_move = static_cast<NumericalTTT_Move*>(move);
    
    if (special_move == nullptr) {
        return false;
    }

    int x = special_move->get_x();
    int y = special_move->get_y();
    char mark = special_move->get_symbol();
    int value = special_move->get_value();
    

    // Validate move and apply if valid
    if (!(x < 0 || x >= rows || y < 0 || y >= columns) && (board[x][y] == blank_symbol) and (value > 0 and value < 10) and !used_numbers[value] and ((mark == 'X' and value%2 !=0) or (mark == 'O' and value % 2 == 0))) {
        board[x][y] = value+48;
        used_numbers[value] = true;
        n_moves++;
        return true;
    }
    return false;
}

bool NumericalTTT_Board::is_win(Player<char>* player) {
    const char sym = player->get_symbol();

    auto all_equal = [&](char a, char b, char c) {

        if (a == '.' or b == '.' or c == '.')return false;
        return a+b+c == 159;
    };

    // Check rows and columns
    for (int i = 0; i < rows; ++i) {
        if ((all_equal(board[i][0], board[i][1], board[i][2]) && board[i][0] == sym) ||
            (all_equal(board[0][i], board[1][i], board[2][i]) && board[0][i] == sym))
            return true;
    }

    // Check diagonals
    if ((all_equal(board[0][0], board[1][1], board[2][2]) && board[1][1] == sym) ||
        (all_equal(board[0][2], board[1][1], board[2][0]) && board[1][1] == sym))
        return true;

    return false;
}

bool NumericalTTT_Board::is_draw(Player<char>* player) {
    return (n_moves == 9 && !is_win(player));
}

bool NumericalTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}

//--------------------------------------- XO_UI Implementation

NumericalTTT_UI::NumericalTTT_UI() : UI<char>("=========================================\nWelcome to Numerical Tic-Tac-Toe!\n=========================================\n- X uses odd numbers (1,3,5,7,9)\n- O uses even numbers (2,4,6,8)\n- First to get 3 numbers summing to 15 wins!", 3) {}

Player<char>* NumericalTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    // Create player based on type
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";

    return new Player<char>(name, symbol, type);
}

Move<char>* NumericalTTT_UI::get_move(Player<char>* player) {
    int x, y, value;
    NumericalTTT_Board* board_ptr = dynamic_cast<NumericalTTT_Board*>(player->get_board_ptr());
    vector<int> available_numbers;
    if (player->get_symbol() == 'X') {
        available_numbers = board_ptr->get_available_odd_numbers();
    }
    else {
        available_numbers = board_ptr->get_available_even_numbers();
    }
    if (player->get_type() == PlayerType::HUMAN) {
        cout << player->get_name() << " (" << player->get_symbol() << "): ";
        cout << "Enter position (x y) and number to place (available numbers: ";

        // Display available numbers to the human player
        for (size_t i = 0; i < available_numbers.size(); i++) {
            cout << available_numbers[i];
            if (i < available_numbers.size() - 1) {
                cout << ", ";
            }
        }
        cout << "): ";

        // Human manually inputs coordinates and number
        cin >> x >> y >> value;
    }
    else {
        // Computer AI - use the board's helper functions
        
        

        // Choose random valid position and number
        do {
            x = rand() % 3;
            y = rand() % 3;
        } while (board_ptr->get_board_matrix()[x][y] != '.');

        // Choose random available number
        if (!available_numbers.empty()) {
            value = available_numbers[rand() % available_numbers.size()];
        }
        else {
            value = (player->get_symbol() == 'X') ? 1 : 2; // Fallback
        }

        cout << player->get_name() << " plays " << value << " at (" << x << ", " << y << ")" << endl;
    }

    return new NumericalTTT_Move(x, y, player->get_symbol(), value);
}