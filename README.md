# ♟️ Chess Engine in C++

A terminal-based chess application built using **C++ and Object-Oriented Programming (OOP)**. This project implements the core rules of chess, including legal move validation, checkmate, stalemate, castling, en passant, and pawn promotion.

The project focuses on building a modular chess engine with separate classes for each chess piece and a centralized board management system.

## 🚀 Features

### Chess Mechanics
- Complete chessboard initialization.
- Movement validation for all six chess pieces:
  - King
  - Queen
  - Rook
  - Bishop
  - Knight
  - Pawn
- Piece capturing and movement restrictions.
- Detection of check.
- Checkmate detection.
- Stalemate detection.
- Prevention of illegal king captures.

### Special Chess Rules
- **Castling:** Supports kingside and queenside castling with standard restrictions.
- **En Passant:** Implements the special pawn capture rule.
- **Pawn Promotion:** Allows promotion to Queen, Rook, Bishop, or Knight.

### User Interface
- Terminal-based chessboard display.
- Standard algebraic board coordinates (a1–h8).
- Interactive move input.
- Turn-based gameplay.
- Check and game-ending notifications.

### Testing
- Separate `test.cpp` file for automated testing.
- 15 tests covering core movement, captures, king safety, castling, en passant, checkmate, stalemate, and other edge cases.

## 🛠️ Tech Stack

- **Language:** C++
- **Concepts:** Object-Oriented Programming, Inheritance, Polymorphism, Encapsulation, Dynamic Memory Management.
- **Data Structures:** 2D arrays, pointers.
- **Testing:** C++ assertions (`assert`).

## 📁 Project Structure

```text
Chess/
│
├── main.cpp
├── test.cpp
│
├── Game.h
├── Board.h
├── piece.h
├── position.h
│
├── king.h
├── queen.h
├── rook.h
├── bishop.h
├── knight.h
└── pawn.h
```

## ⚙️ Getting Started

### Prerequisites

- A C++ compiler supporting C++11 or later.
- GCC (recommended) or MinGW on Windows.

### Clone the Repository

```bash
git clone YOUR_REPOSITORY_URL
cd Chess
```

### Compile and Run

Compile the main application:

```bash
g++ main.cpp -o chess
```

Run on Windows:

```bash
.\chess.exe
```

Run on Linux/macOS:

```bash
./chess
```

### Run Automated Tests

Compile the test file separately:

```bash
g++ test.cpp -o test
```

Run tests on Windows:

```bash
.\test.exe
```

Run tests on Linux/macOS:

```bash
./test
```

## 🎮 How to Play

1. Launch the application.
2. The chessboard will appear in the terminal.
3. Enter the starting position.
4. Enter the destination position.
5. The game validates the move and updates the board.

Example:

```text
Enter the starting position: e2
Enter the ending position: e4
```

The game automatically switches turns after a valid move.

## 🧠 OOP Design

The project follows an object-oriented architecture:

- **Piece:** Abstract base class containing common piece properties and virtual movement functions.
- **Derived Piece Classes:** Separate implementations for King, Queen, Rook, Bishop, Knight, and Pawn.
- **Board:** Manages piece positions, movement, captures, and board-related validation.
- **Game:** Handles turns, gameplay flow, special moves, and game-ending conditions.

Polymorphism allows different chess pieces to implement their own movement and attack logic through a common interface.

## 🗺️ Future Roadmap

### Phase 1 – Chess Engine ✅
- Core chess mechanics.
- Special chess rules.
- Move validation.
- Automated testing.

### Phase 2 – Graphical User Interface
- Build a graphical chessboard using SFML.
- Mouse-based piece movement.
- Highlight legal moves.
- Move history and game controls.

### Phase 3 – Chess AI
- Minimax algorithm.
- Alpha-beta pruning.
- Position evaluation.
- AI opponent with adjustable difficulty.

### Phase 4 – Advanced Features
- Detailed game analysis.
- Move recommendations.
- Game review and statistics.
- Improved user experience.

## 👨‍💻 Author

**Akhil**

B.Tech Computer Science and Engineering  
IIT Bhubaneswar

---

*This project is being developed incrementally, starting with a complete terminal-based chess engine and progressing towards a graphical chess application with AI capabilities.*
