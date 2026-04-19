#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include "BoardGame_Classes.h"
#include "XO_Classes.h"
#include "InfinityTTT_Classes.h"
#include "MisereTTT_Classes.h"
#include "FiveByFiveTTT_Classes.h"
#include "WordTTT_Classes.h"
#include "ObstacleTTT_Classes.h"
#include "FourByFourTTT_Classes.h"
#include "NumericalTTTClasses.h"
#include "SUS_Classes.h"
#include "DiamondTTT_Classes.h"
#include "FourInARow_Classes.h"
#include "PyramidTTT_Classes.h"
#include "MemoryTTT_Classes.h"
#include "UltimateTTT_Classes.h"

using namespace std;

int main() {
    srand(static_cast<unsigned int>(time(0)));
    
    cout << "=========================================" << endl;
    cout << "   Welcome to the Our Game Center!" << endl;
    cout << "=========================================" << endl;
    cout << "\nSelect a game to play:\n" << endl;
    cout << "1. X-O (Classic Tic-Tac-Toe)" << endl;
    cout << "2. Infinity Tic-Tac-Toe" << endl;
    cout << "3. Misere Tic-Tac-Toe" << endl;
    cout << "4. 5x5 Tic-Tac-Toe" << endl;
    cout << "5. Word Tic-Tac-Toe" << endl;
    cout << "6. Obstacle Tic-Tac-Toe (6x6)" << endl;
    cout << "7. 4x4 Tic-Tac-Toe (Moving Tokens)" << endl;
    cout << "8. Numerical Tic-Tac-Toe" << endl;
    cout << "9. SUS Game" << endl;
    cout << "10. Diamond Tic-Tac-Toe" << endl;
    cout << "11. Four in a Row" << endl;
    cout << "12. Pyramid Tic-Tac-Toe" << endl;
    cout << "13. Memory Tic-Tac-Toe" << endl;
    cout << "14. Ultimate Tic-Tac-Toe (Meta 3x3 of 3x3 boards)" << endl;
    cout << "\n=========================================" << endl;
    
    int choice;
    cout << "Enter your choice (1-14): ";
    cin >> choice;
    
    UI<char>* game_ui = nullptr;
    Board<char>* game_board = nullptr;
    ObstacleTTT_Board* obstacle_board = nullptr;
    Player<char>** players = nullptr;
    switch (choice) {
    case 1:
        game_ui = new XO_UI();
        game_board = new X_O_Board();
        break;
    case 2:
        game_ui = new InfinityTTT_UI();
        game_board = new InfinityTTT_Board();
        break;
    case 3:
        game_ui = new MisereTTT_UI();
        game_board = new MisereTTT_Board();
        break;
    case 4:
        game_ui = new FiveByFiveTTT_UI();
        game_board = new FiveByFiveTTT_Board();
        break;
    case 5:
        game_ui = new WordTTT_UI();
        game_board = new WordTTT_Board();
        break;
    case 6:
        game_ui = new ObstacleTTT_UI();
        obstacle_board = new ObstacleTTT_Board();
        game_board = obstacle_board;
        break;
    case 7:
        game_ui = new FourByFourTTT_UI();
        game_board = new FourByFourTTT_Board();
        break;
    case 8:
        game_ui = new NumericalTTT_UI();
        game_board = new NumericalTTT_Board();
        break;
    case 9:
        game_ui = new SUS_UI();
        game_board = new SUS_Board();
        break;
    case 10:
        game_ui = new DiamondTTT_UI();
        game_board = new DiamondTTT_Board();
        break;
    case 11:
        game_ui = new FourInARow_UI();
        game_board = new FourInARow_Board();
        break;
    case 12:
        game_ui = new PyramidTTT_UI();
        game_board = new PyramidTTT_Board();
        break;
    case 13:
        game_ui = new MemoryTTT_UI();
        game_board = new MemoryTTT_Board();
        break;
    case 14:
        game_ui = new UltimateTTT_UI();
        game_board = new UltimateTTT_Board();
        break;
    default:
        cout << "Invalid choice. Exiting." << endl;
        return 1;
    }
    
    cout << "\n=========================================" << endl;
    cout << "          Starting Game..." << endl;
    cout << "=========================================" << endl;
    
    players = game_ui->setup_players();
    players[0]->set_board_ptr(game_board);
    players[1]->set_board_ptr(game_board);
    
    if (choice == 6 && obstacle_board != nullptr) {
        game_ui->display_board_matrix(game_board->get_board_matrix());
        Player<char>* currentPlayer = players[0];
        
        while (true) {
            for (int i : {0, 1}) {
                currentPlayer = players[i];
                Move<char>* move = game_ui->get_move(currentPlayer);
                
                while (!game_board->update_board(move))
                    move = game_ui->get_move(currentPlayer);
                
                obstacle_board->increment_round();
                game_ui->display_board_matrix(game_board->get_board_matrix());
                
                if (game_board->is_win(currentPlayer)) {
                    game_ui->display_message(currentPlayer->get_name() + " wins!");
                    goto cleanup;
                }
                if (game_board->is_draw(currentPlayer)) {
                    game_ui->display_message("Draw!");
                    goto cleanup;
                }
            }
        }
    }
    else if (choice == 14) {
        UltimateTTT_Board* ultimate_board = static_cast<UltimateTTT_Board*>(game_board);
        ultimate_board->display_board_matrix();
        Player<char>* currentPlayer = players[0];

        bool game_ended = false;

        while (!game_ended) {
            for (int i : {0, 1}) {
                currentPlayer = players[i];
                Move<char>* move = game_ui->get_move(currentPlayer);

                while (!game_board->update_board(move))
                    move = game_ui->get_move(currentPlayer);

                delete move;
                ultimate_board->display_board_matrix();

                if (game_board->is_win(currentPlayer)) {
                    game_ui->display_message(currentPlayer->get_name() + " wins the Ultimate Tic-Tac-Toe!");
                    game_ended = true;
                    break;
                }
                if (game_board->is_draw(currentPlayer)) {
                    game_ui->display_message("Ultimate Tic-Tac-Toe ends in a draw!");
                    game_ended = true;
                    break;
                }
            }
        }
    }
    else {
        GameManager<char> game_manager(game_board, players, game_ui);
        game_manager.run();
    }
    
cleanup:
    delete game_board;
    delete game_ui;
    for (int i = 0; i < 2; ++i)
        delete players[i];
    delete[] players;
    
    cout << "\n=========================================" << endl;
    cout << "      Thank you for playing!" << endl;
    cout << "=========================================" << endl;
    
    return 0;
}
