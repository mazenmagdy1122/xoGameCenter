/**
 * @file WordTTT_Classes.cpp
 * @brief Implementation of Word Tic-Tac-Toe logic.
 */
#include <iostream>
#include <iomanip>
#include <cctype>
#include <algorithm>
#include <vector>
#include <limits>
#include "WordTTT_Classes.h"

using namespace std;

WordTTT_Board::WordTTT_Board() : Board(3, 3) {
    for (auto& row : board)
        for (auto& cell : row)
            cell = blank_symbol;
    
    load_dictionary();
}

void WordTTT_Board::load_dictionary() {
    ifstream file("dic.txt");
    if (!file.is_open()) {
        cerr << "Warning: Could not open dic.txt. Dictionary will be empty." << endl;
        return;
    }

    string word;
    while (file >> word) {
        transform(word.begin(), word.end(), word.begin(), ::toupper);
        if (word.length() == 3) {
            dictionary.insert(word);
        }
    }
    file.close();
    
    cout << "Dictionary loaded with " << dictionary.size() << " words." << endl;
}

bool WordTTT_Board::is_valid_word(const string& word) {
    if (word.length() != 3) return false;
    
    string upper_word = word;
    transform(upper_word.begin(), upper_word.end(), upper_word.begin(), ::toupper);
    
    return dictionary.find(upper_word) != dictionary.end();
}

bool WordTTT_Board::check_for_word() {
    string word;

    for (int i = 0; i < rows; ++i) {
        word = "";
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] != blank_symbol) {
                word += board[i][j];
            }
        }
        if (word.length() == 3 && is_valid_word(word)) {
            cout << "Valid word found: " << word << endl;
            return true;
        }
    }

    for (int j = 0; j < columns; ++j) {
        word = "";
        for (int i = 0; i < rows; ++i) {
            if (board[i][j] != blank_symbol) {
                word += board[i][j];
            }
        }
        if (word.length() == 3 && is_valid_word(word)) {
            cout << "Valid word found: " << word << endl;
            return true;
        }
    }

    word = "";
    for (int i = 0; i < 3; ++i) {
        if (board[i][i] != blank_symbol) {
            word += board[i][i];
        }
    }
    if (word.length() == 3 && is_valid_word(word)) {
        cout << "Valid word found: " << word << endl;
        return true;
    }

    word = "";
    for (int i = 0; i < 3; ++i) {
        if (board[i][2 - i] != blank_symbol) {
            word += board[i][2 - i];
        }
    }
    if (word.length() == 3 && is_valid_word(word)) {
        cout << "Valid word found: " << word << endl;
        return true;
    }

    return false;
}

bool WordTTT_Board::update_board(Move<char>* move) {
    int x = move->get_x();
    int y = move->get_y();
    char letter = move->get_symbol();

    if (!(x < 0 || x >= rows || y < 0 || y >= columns) &&
        (board[x][y] == blank_symbol) && isalpha(letter)) {
        
        n_moves++;
        board[x][y] = toupper(letter);
        return true;
    }
    return false;
}

bool WordTTT_Board::is_win(Player<char>* player) {
    return check_for_word();
}

bool WordTTT_Board::is_draw(Player<char>* player) {
    return (n_moves == 9 && !check_for_word());
}

bool WordTTT_Board::game_is_over(Player<char>* player) {
    return check_for_word() || n_moves == 9;
}

WordTTT_UI::WordTTT_UI() : UI<char>("Word Tic-Tac-Toe Game", 3) {
    cout << "Form a valid 3-letter word to win!" << endl;
}

Player<char>* WordTTT_UI::create_player(string& name, char symbol, PlayerType type) {
    cout << "Creating " << (type == PlayerType::HUMAN ? "human" : "computer")
        << " player: " << name << "\n";

    return new Player<char>(name, symbol, type);
}

bool check_word_at_position(const vector<vector<char>>& board, int x, int y, char letter, const set<string>& dict) {
    vector<vector<char>> temp_board = board;
    temp_board[x][y] = toupper(letter);
    
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};
    
    for (int dir = 0; dir < 4; ++dir) {
        for (int start = -2; start <= 0; ++start) {
            string word = "";
            bool valid = true;
            
            for (int pos = 0; pos < 3; ++pos) {
                int nx = x + (start + pos) * dx[dir];
                int ny = y + (start + pos) * dy[dir];
                
                if (nx < 0 || nx >= 3 || ny < 0 || ny >= 3) {
                    valid = false;
                    break;
                }
                
                if (temp_board[nx][ny] == '.') {
                    valid = false;
                    break;
                }
                
                word += temp_board[nx][ny];
            }
            
            if (valid && word.length() == 3) {
                transform(word.begin(), word.end(), word.begin(), ::toupper);
                if (dict.find(word) != dict.end()) {
                    return true;
                }
            }
        }
    }
    
    return false;
}

int evaluate_position(const vector<vector<char>>& board, const set<string>& dict) {
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};
    int score = 0;
    
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] != '.') {
                for (int dir = 0; dir < 4; ++dir) {
                    int count = 1;
                    for (int step = 1; step <= 2; ++step) {
                        int nx = i + dx[dir] * step;
                        int ny = j + dy[dir] * step;
                        if (nx >= 0 && nx < 3 && ny >= 0 && ny < 3 && board[nx][ny] != '.') {
                            count++;
                        }
                    }
                    if (count == 2) score += 5;
                }
            }
        }
    }
    
    if (board[1][1] != '.') score += 3;
    if (board[0][0] != '.') score += 2;
    if (board[0][2] != '.') score += 2;
    if (board[2][0] != '.') score += 2;
    if (board[2][2] != '.') score += 2;
    
    return score;
}

int minimax(vector<vector<char>>& board, const set<string>& dict, int depth, bool is_maximizing, int alpha, int beta) {
    bool has_word = false;
    for (int i = 0; i < 3 && !has_word; ++i) {
        for (int j = 0; j < 3 && !has_word; ++j) {
            if (board[i][j] != '.') {
                for (char test = 'A'; test <= 'Z' && !has_word; ++test) {
                    char old = board[i][j];
                    board[i][j] = test;
                    if (check_word_at_position(board, i, j, test, dict)) {
                        has_word = true;
                    }
                    board[i][j] = old;
                }
            }
        }
    }
    
    if (has_word) {
        return is_maximizing ? -1000 : 1000;
    }
    
    int empty_count = 0;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == '.') empty_count++;
        }
    }
    
    if (empty_count == 0 || depth >= 3) {
        return evaluate_position(board, dict);
    }
    
    if (is_maximizing) {
        int max_eval = numeric_limits<int>::min();
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == '.') {
                    for (char c : {'A', 'E', 'I', 'O', 'U', 'R', 'S', 'T', 'N'}) {
                        board[i][j] = c;
                        int eval = minimax(board, dict, depth + 1, false, alpha, beta);
                        board[i][j] = '.';
                        max_eval = max(max_eval, eval);
                        alpha = max(alpha, eval);
                        if (beta <= alpha) break;
                    }
                    if (beta <= alpha) break;
                }
            }
            if (beta <= alpha) break;
        }
        return max_eval;
    } else {
        int min_eval = numeric_limits<int>::max();
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board[i][j] == '.') {
                    for (char c : {'A', 'E', 'I', 'O', 'U', 'R', 'S', 'T', 'N'}) {
                        board[i][j] = c;
                        int eval = minimax(board, dict, depth + 1, true, alpha, beta);
                        board[i][j] = '.';
                        min_eval = min(min_eval, eval);
                        beta = min(beta, eval);
                        if (beta <= alpha) break;
                    }
                    if (beta <= alpha) break;
                }
            }
            if (beta <= alpha) break;
        }
        return min_eval;
    }
}

Move<char>* WordTTT_UI::get_move(Player<char>* player) {
    int x, y;
    char letter;

    if (player->get_type() == PlayerType::HUMAN) {
        cout << "\nEnter position (x y) and letter: ";
        cin >> x >> y >> letter;
        letter = toupper(letter);
    }
    else if (player->get_type() == PlayerType::COMPUTER) {
        Board<char>* board_ptr = player->get_board_ptr();
        WordTTT_Board* word_board = dynamic_cast<WordTTT_Board*>(board_ptr);
        
        if (word_board == nullptr) {
            return new Move<char>(0, 0, 'A');
        }
        
        vector<vector<char>> board_matrix = board_ptr->get_board_matrix();
        const set<string>& dict = word_board->get_dictionary();
        
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board_matrix[i][j] == '.') {
                    for (char c = 'A'; c <= 'Z'; ++c) {
                        if (check_word_at_position(board_matrix, i, j, c, dict)) {
                            cout << "Computer plays '" << c << "' at (" << i << ", " << j << ") - Winning move!" << endl;
                            return new Move<char>(i, j, c);
                        }
                    }
                }
            }
        }
        
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board_matrix[i][j] == '.') {
                    for (char c = 'A'; c <= 'Z'; ++c) {
                        vector<vector<char>> temp = board_matrix;
                        temp[i][j] = c;
                        
                        bool opponent_wins = false;
                        for (int ii = 0; ii < 3 && !opponent_wins; ++ii) {
                            for (int jj = 0; jj < 3 && !opponent_wins; ++jj) {
                                if (temp[ii][jj] == '.') {
                                    for (char cc = 'A'; cc <= 'Z'; ++cc) {
                                        if (check_word_at_position(temp, ii, jj, cc, dict)) {
                                            opponent_wins = true;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                        
                        if (opponent_wins) {
                            cout << "Computer plays '" << c << "' at (" << i << ", " << j << ") - Blocking!" << endl;
                            return new Move<char>(i, j, c);
                        }
                    }
                }
            }
        }
        
        int best_score = numeric_limits<int>::min();
        x = -1;
        y = -1;
        letter = 'A';
        
        vector<char> common_letters = {'E', 'A', 'R', 'I', 'O', 'T', 'N', 'S'};
        
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (board_matrix[i][j] == '.') {
                    for (char c : common_letters) {
                        vector<vector<char>> temp = board_matrix;
                        temp[i][j] = c;
                        
                        int score = minimax(temp, dict, 0, false, numeric_limits<int>::min(), numeric_limits<int>::max());
                        
                        if (score > best_score) {
                            best_score = score;
                            x = i;
                            y = j;
                            letter = c;
                        }
                    }
                }
            }
        }
        
        if (x == -1 || y == -1) {
            do {
                x = rand() % 3;
                y = rand() % 3;
            } while (board_matrix[x][y] != '.');
            letter = common_letters[rand() % common_letters.size()];
        }
        
        cout << "Computer plays '" << letter << "' at (" << x << ", " << y << ")" << endl;
    }
    
    return new Move<char>(x, y, letter);
}
