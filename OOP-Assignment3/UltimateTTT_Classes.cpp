/**
 * @file UltimateTTT_Classes.cpp
 * @brief Implementation of Ultimate Tic-Tac-Toe logic.
 */
#include <iostream>
#include <iomanip>
#include <cctype>
#include "UltimateTTT_Classes.h"

using namespace std;

UltimateTTT_Board::UltimateTTT_Board() : Board(3, 3) {
    board = vector<vector<char>>(3, vector<char>(3, blank_symbol));

    sub_boards.resize(3, vector<vector<char>>(3, vector<char>(9, blank_symbol)));
}


void UltimateTTT_Board::display_board_matrix() const {
    cout << "\n=============================================\n";
    cout << "        Ultimate Tic-Tac-Toe Board\n";
    cout << "=============================================\n\n";

    cout << "       0       1       2\n";
    cout << "  " << string(28, '=') << "\n";

    for (int main_row = 0; main_row < 3; main_row++) {

        for (int sub_row = 0; sub_row < 3; sub_row++) {
            if (sub_row == 1) {
                cout << main_row << " ";
            }
            else {
                cout << "  ";
            }

            for (int main_col = 0; main_col < 3; main_col++) {
                cout << "| ";

                for (int sub_col = 0; sub_col < 3; sub_col++) {
                    int sub_index = sub_row * 3 + sub_col;
                    char c = sub_boards[main_row][main_col][sub_index];
                    cout << (c == '.' ? '.' : c) << " ";
                }

                cout << " ";
            }
            cout << "|\n";
        }

        if (main_row < 2) {
            cout << "  " << string(28, '-') << "\n";
        }
    }

    cout << "  " << string(28, '=') << "\n\n";

    cout << "Main Board Status (X/O=won sub-board):\n";
    cout << "   0   1   2\n";
    cout << "  " << string(13, '-') << "\n";
    for (int i = 0; i < 3; i++) {
        cout << i << " | ";
        for (int j = 0; j < 3; j++) {
            cout << board[i][j] << " | ";
        }
        cout << "\n  " << string(13, '-') << "\n";
    }
    cout << endl;
}

UltimateTTT_Move::UltimateTTT_Move(int x_main, int y_main, char symbol, int x_sub, int y_sub)
    : Move<char>(x_main, y_main, symbol), x_sub(x_sub), y_sub(y_sub) {}


bool UltimateTTT_Board::update_board(Move<char>* move) {
    UltimateTTT_Move* ultimate_move = static_cast<UltimateTTT_Move*>(move);

    if (ultimate_move == nullptr) return false;

    int x_main = ultimate_move->get_x();
    int y_main = ultimate_move->get_y();
    char mark = ultimate_move->get_symbol();
    int x_sub = ultimate_move->get_subx();
    int y_sub = ultimate_move->get_suby();

    if (x_main < 0 || x_main >= 3 || y_main < 0 || y_main >= 3 ||
        x_sub < 0 || x_sub >= 3 || y_sub < 0 || y_sub >= 3) {
        return false;
    }

    int sub_index = x_sub * 3 + y_sub;

    if (sub_boards[x_main][y_main][sub_index] == blank_symbol &&
        board[x_main][y_main] == blank_symbol) {

        n_moves++;
        sub_boards[x_main][y_main][sub_index] = mark;

        bool sub_won = false;

        for (int i = 0; i < 3; i++) {
            int base = i * 3;
            if (sub_boards[x_main][y_main][base] == mark &&
                sub_boards[x_main][y_main][base + 1] == mark &&
                sub_boards[x_main][y_main][base + 2] == mark) {
                sub_won = true;
                break;
            }
        }


        if (!sub_won) {
            for (int j = 0; j < 3; j++) {
                if (sub_boards[x_main][y_main][j] == mark &&
                    sub_boards[x_main][y_main][j + 3] == mark &&
                    sub_boards[x_main][y_main][j + 6] == mark) {
                    sub_won = true;
                    break;
                }
            }
        }

        if (!sub_won) {
            if (sub_boards[x_main][y_main][0] == mark &&
                sub_boards[x_main][y_main][4] == mark &&
                sub_boards[x_main][y_main][8] == mark) {
                sub_won = true;
            }
            else if (sub_boards[x_main][y_main][2] == mark &&
                sub_boards[x_main][y_main][4] == mark &&
                sub_boards[x_main][y_main][6] == mark) {
                sub_won = true;
            }
        }

        if (sub_won) {
            board[x_main][y_main] = mark;
        }

        return true;
    }

    return false;
}

bool UltimateTTT_Board::is_win(Player<char>* player) {
    char symbol = player->get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return true;
        }
    }

    for (int j = 0; j < 3; j++) {
        if (board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol) {
            return true;
        }
    }

    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
        return true;
    }

    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
        return true;
    }

    return false;
}

bool UltimateTTT_Board::is_draw(Player<char>* player) {
    if (is_win(player)) return false;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == blank_symbol) {
                bool has_empty = false;
                for (int k = 0; k < 9; k++) {
                    if (sub_boards[i][j][k] == blank_symbol) {
                        has_empty = true;
                        break;
                    }
                }
                if (has_empty) return false;
            }
        }
    }
    return true;
}


bool UltimateTTT_Board::game_is_over(Player<char>* player) {
    return is_win(player) || is_draw(player);
}


UltimateTTT_UI::UltimateTTT_UI() : UI<char>(
    "=========================================\n"
    "     Welcome to Ultimate Tic-Tac-Toe!\n"
    "     (Meta 3x3 grid of 3x3 boards)\n"
    "=========================================\n",
    3) {
}


Player<char>* UltimateTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << " (" << symbol << ")\n";
    return new Player<char>(name, symbol, type);
}


Move<char>* UltimateTTT_UI::get_move(Player<char>* player) {
    int x_main, y_main, x_sub, y_sub;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\n" << player->get_name() << "'s turn (" << player->get_symbol() << ")\n";

        cout << "Enter coordinates: MAIN_ROW MAIN_COL SUB_ROW SUB_COL (0-2 for each)\n";
        cout << "Example: '1 2 0 1' places in main[1,2] sub[0,1]\n";
        cout << "Your move: ";
        cin >> x_main >> y_main >> x_sub >> y_sub;
    }
    else {
        x_main = rand() % 3;
        y_main = rand() % 3;
        x_sub = rand() % 3;
        y_sub = rand() % 3;
    }

    return new UltimateTTT_Move(x_main, y_main, player->get_symbol(), x_sub, y_sub);
}