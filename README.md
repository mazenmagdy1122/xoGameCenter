<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:1a1a2e,50:16213e,100:0f3460&height=220&section=header&text=Game%20Center&fontSize=72&fontColor=ffffff&fontAlignY=38&desc=Where%20strategy%20meets%20variety%20%E2%80%94%2014%20unique%20board%20games%20in%20one%20C%2B%2B%20application&descAlignY=58&descSize=16" />

<br/>

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?style=for-the-badge&logo=cplusplus&logoColor=white)
![Visual Studio](https://img.shields.io/badge/Visual%20Studio-2022-purple?style=for-the-badge&logo=visualstudio&logoColor=white)
![OOP](https://img.shields.io/badge/Paradigm-OOP-green?style=for-the-badge&logo=abstract&logoColor=white)
![Games](https://img.shields.io/badge/Games-14-orange?style=for-the-badge&logo=gamepad&logoColor=white)
![AI](https://img.shields.io/badge/AI%20Players-Included-red?style=for-the-badge&logo=robot&logoColor=white)

<br/>



</div>

---

##  Overview

**Game Center** is a console-based C++ application featuring **14 distinct board games**, all built on a clean, extensible **Object-Oriented** framework. Every game supports both **human** and **AI/Computer** players and shares a common engine, making the codebase easy to extend with new games.



---

# Games

<div align="center">

| # | Game | Board | Win Condition | Special Rule |
|:-:|------|:-----:|---------------|--------------|
| 1 | **X-O (Classic Tic-Tac-Toe)** | 3 × 3 | 3 in a row | Standard rules |
| 2 | **Infinity Tic-Tac-Toe** | 3 × 3 | 3 in a row | Oldest move disappears when each player has > 3 pieces |
| 3 | **Misère Tic-Tac-Toe** | 3 × 3 | Avoid 3 in a row | Getting 3-in-a-row = **LOSE** |
| 4 | **5 × 5 Tic-Tac-Toe** | 5 × 5 | Most 3-in-a-row sequences | Count sequences; highest count after 24 moves wins |
| 5 | **Word Tic-Tac-Toe** | 3 × 3 | Valid 3-letter word | Place letters; first to form a dictionary word wins |
| 6 | **Obstacle Tic-Tac-Toe** | 6 × 6 | 4 in a row | Random obstacles (`#`) appear every few rounds |
| 7 | **4 × 4 Moving Tokens** | 4 × 4 | 3 in a row | Move pre-placed tokens to adjacent cells |
| 8 | **Numerical Tic-Tac-Toe** | 3 × 3 | Sum any line = 15 | Player 1 uses odd numbers, Player 2 uses even |
| 9 | **SUS Game** | 3 × 3 | Most S-U-S sequences | Form "SUS" patterns for points; most points wins |
| 10 | **Diamond Tic-Tac-Toe** | 5 × 5 ◇ | Pattern completion | Diamond-shaped board; specific 3-in-a-row & 4-in-a-row lines |
| 11 | **Four in a Row (Connect 4)** | 6 × 7 | 4 consecutive pieces | Pieces drop to the bottom of each column |
| 12 | **Pyramid Tic-Tac-Toe** | Pyramid | 3 in a row | Board cells are limited to a triangular pyramid shape |
| 13 | **Memory Tic-Tac-Toe** | 3 × 3 | 3 in a row | Placed pieces are hidden (`?`) — play from memory! |
| 14 | **Ultimate Tic-Tac-Toe** | 9 × 9 | Win the meta-board | Win 3×3 sub-boards to claim cells on the outer 3×3 board |

</div>

---

## Architecture

The project uses a **generic, template-based** class hierarchy that keeps all game logic decoupled from the UI and game-flow management.

```mermaid
classDiagram
    direction TB

    class Board~T~ {
        <<abstract>>
        #rows : int
        #columns : int
        #board : vector~vector~T~~
        #n_moves : int
        +update_board(Move~T~*) bool*
        +is_win(Player~T~*) bool*
        +is_lose(Player~T~*) bool*
        +is_draw(Player~T~*) bool*
        +game_is_over(Player~T~*) bool*
        +get_board_matrix() vector
    }

    class Player~T~ {
        <<abstract>>
        #name : string
        #symbol : T
        #type : PlayerType
        #boardPtr : Board~T~*
        +get_name() string
        +get_symbol() T
        +get_type() PlayerType
    }

    class Move~T~ {
        -x : int
        -y : int
        -symbol : T
        +get_x() int
        +get_y() int
        +get_symbol() T
    }

    class UI~T~ {
        <<abstract>>
        #cell_width : int
        +setup_players() Player~T~**
        +get_move(Player~T~*) Move~T~**
        +create_player(...) Player~T~**
        +display_board_matrix(...)
    }

    class GameManager~T~ {
        -boardPtr : Board~T~*
        -players : Player~T~*[2]
        -ui : UI~T~*
        +run()
    }

    class PlayerType {
        <<enumeration>>
        HUMAN
        COMPUTER
        AI
        RANDOM
    }

    Board~T~ <|-- X_O_Board
    Board~T~ <|-- InfinityTTT_Board
    Board~T~ <|-- MisereTTT_Board
    Board~T~ <|-- FiveByFiveTTT_Board
    Board~T~ <|-- WordTTT_Board
    Board~T~ <|-- ObstacleTTT_Board
    Board~T~ <|-- FourByFourTTT_Board
    Board~T~ <|-- NumericalTTT_Board
    Board~T~ <|-- SUS_Board
    Board~T~ <|-- DiamondTTT_Board
    Board~T~ <|-- FourInARow_Board
    Board~T~ <|-- PyramidTTT_Board
    Board~T~ <|-- MemoryTTT_Board
    Board~T~ <|-- UltimateTTT_Board

    UI~T~ <|-- XO_UI
    UI~T~ <|-- InfinityTTT_UI
    UI~T~ <|-- MisereTTT_UI
    UI~T~ <|-- FiveByFiveTTT_UI
    UI~T~ <|-- WordTTT_UI
    UI~T~ <|-- ObstacleTTT_UI
    UI~T~ <|-- FourByFourTTT_UI
    UI~T~ <|-- NumericalTTT_UI
    UI~T~ <|-- SUS_UI
    UI~T~ <|-- DiamondTTT_UI
    UI~T~ <|-- FourInARow_UI
    UI~T~ <|-- PyramidTTT_UI
    UI~T~ <|-- MemoryTTT_UI
    UI~T~ <|-- UltimateTTT_UI

    Move~T~ <|-- FourByFourTTT_Move
    Move~T~ <|-- NumericalTTT_Move
    Move~T~ <|-- UltimateTTT_Move

    GameManager~T~ --> Board~T~
    GameManager~T~ --> Player~T~
    GameManager~T~ --> UI~T~
    Player~T~ --> PlayerType
```

### Key Design Principles

| Principle | How It's Applied |
|-----------|-----------------|
| **Abstraction** | `Board<T>`, `Player<T>`, and `UI<T>` define pure virtual interfaces that every game must implement |
| **Inheritance** | Each of the 14 games derives its `Board` and `UI` classes from the generic base |
| **Polymorphism** | `GameManager<T>` drives any game through base-class pointers — zero game-specific code in the loop |
| **Encapsulation** | Each game class owns its rules, board state, and AI logic internally |
| **Templates** | Core classes are templated on the symbol type (`char`, `int`, …) for maximum reusability |

---

##  Features

-  **AI / Computer Players** — every game ships with a computer opponent  
-  **Random Players** — additional random-move opponents for testing  
-  **14 Game Modes** — classic to exotic variants of Tic-Tac-Toe and beyond  
-  **Dictionary Support** — Word TTT validates words against a real dictionary file (`dic.txt`)  
-  **Score Tracking** — SUS and 5×5 modes accumulate points across the whole match  
-  **Infinite Play** — Infinity TTT ensures the board never truly fills up  
-  **Meta Boards** — Ultimate TTT nests 9 sub-games inside one master game  
   **Clean Memory Management** — all heap objects are properly deleted after each game  

---

##  Setup

### Prerequisites

| Tool | Version |
|------|---------|
| Visual Studio | 2022 (recommended) |
| C++ Compiler | MSVC (C++17) or GCC/Clang with C++17 |
| OS | Windows (primary), Linux/macOS with GCC |

### Clone & Open in Visual Studio

1. Open **Visual Studio 2022**.  
2. Go to **File → Clone Repository**.  
3. Paste the repository URL:  
   ```
   https://github.com/AbdElrahmanTarek112/CS213---OOP-Assignment-3.git
   ```
4. Choose a local path and click **Clone**.  
5. Open `OOP-Assignment3.sln` — Visual Studio will load all source files automatically.

### Clone via Command Line

```bash
git clone https://github.com/AbdElrahmanTarek112/CS213---OOP-Assignment-3.git
cd CS213---OOP-Assignment-3
```

Then open the `.sln` file in Visual Studio, or compile with GCC:

```bash
cd OOP-Assignment3
g++ -std=c++17 -o GameCenter Main.cpp \
    XO_Classes.cpp InfinityTTT_Classes.cpp MisereTTT_Classes.cpp \
    FiveByFiveTTT_Classes.cpp WordTTT_Classes.cpp ObstacleTTT_Classes.cpp \
    FourByFourTTT_Classes.cpp NumericalTTTClasses.cpp SUS_Classes.cpp \
    DiamondTTT_Classes.cpp FourInARow_Classes.cpp PyramidTTT_Classes.cpp \
    MemoryTTT_Classes.cpp UltimateTTT_Classes.cpp
```

> **Note:** `dic.txt` (word dictionary) must reside in the same directory as the executable to use Word Tic-Tac-Toe.

---

##  Usage

Run the compiled executable from Visual Studio (**F5**) or from the terminal:

```bash
./GameCenter        # Linux/macOS
GameCenter.exe      # Windows
```

You will be greeted with the main menu:

```
=========================================
   Welcome to the Our Game Center!
=========================================

Select a game to play:

 1. X-O (Classic Tic-Tac-Toe)
 2. Infinity Tic-Tac-Toe
 3. Misere Tic-Tac-Toe
 4. 5x5 Tic-Tac-Toe
 5. Word Tic-Tac-Toe
 6. Obstacle Tic-Tac-Toe (6x6)
 7. 4x4 Tic-Tac-Toe (Moving Tokens)
 8. Numerical Tic-Tac-Toe
 9. SUS Game
10. Diamond Tic-Tac-Toe
11. Four in a Row
12. Pyramid Tic-Tac-Toe
13. Memory Tic-Tac-Toe
14. Ultimate Tic-Tac-Toe (Meta 3x3 of 3x3 boards)

=========================================
Enter your choice (1-14):
```

After selecting a game, you will be prompted to:

1. **Enter player names** for Player X and Player O  
2. **Choose player type** — `1` for Human, `2` for Computer (AI)  
3. **Start playing** — the board is displayed after each move, and the game announces the winner or a draw

---

##  Project Structure

```
CS213---OOP-Assignment-3/
├── OOP-Assignment3.sln          # Visual Studio solution
└── OOP-Assignment3/
    ├── Main.cpp                 # Entry point — game selection menu
    ├── BoardGame_Classes.h      # Core templates: Board, Player, Move, UI, GameManager
    ├── XO_Classes.{h,cpp}               # Classic Tic-Tac-Toe
    ├── InfinityTTT_Classes.{h,cpp}      # Infinity Tic-Tac-Toe
    ├── MisereTTT_Classes.{h,cpp}        # Misère Tic-Tac-Toe
    ├── FiveByFiveTTT_Classes.{h,cpp}    # 5×5 Tic-Tac-Toe
    ├── WordTTT_Classes.{h,cpp}          # Word Tic-Tac-Toe
    ├── ObstacleTTT_Classes.{h,cpp}      # Obstacle Tic-Tac-Toe
    ├── FourByFourTTT_Classes.{h,cpp}    # 4×4 Moving Tokens
    ├── NumericalTTTClasses.{h,cpp}      # Numerical Tic-Tac-Toe
    ├── SUS_Classes.{h,cpp}              # SUS Game
    ├── DiamondTTT_Classes.{h,cpp}       # Diamond Tic-Tac-Toe
    ├── FourInARow_Classes.{h,cpp}       # Four in a Row
    ├── PyramidTTT_Classes.{h,cpp}       # Pyramid Tic-Tac-Toe
    ├── MemoryTTT_Classes.{h,cpp}        # Memory Tic-Tac-Toe
    ├── UltimateTTT_Classes.{h,cpp}      # Ultimate Tic-Tac-Toe
    └── dic.txt                          # English word dictionary for Word TTT
```

---

<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f3460,50:16213e,100:1a1a2e&height=120&section=footer" />



</div>
