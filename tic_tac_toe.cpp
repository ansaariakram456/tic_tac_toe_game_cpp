/*
 * Tic-Tac-Toe (Console Mini Game)
 * ================================
 * A simple two-player console game written in C++ that demonstrates
 * core programming concepts: loops, arrays, and conditional logic.
 *
 * Features:
 *   - 3x3 game board stored as a 2D char array
 *   - Board is redrawn after every move
 *   - Input validation (range checks + cell-already-taken checks)
 *   - Win detection (rows, columns, diagonals) and draw detection
 *   - Replay option after each game, with a running score tally
 *
 * Compile:
 *   g++ -std=c++17 -o tictactoe tic_tac_toe.cpp
 *
 * Run:
 *   ./tictactoe
 */

#include <iostream>
#include <string>
#include <limits>

using namespace std;

const int SIZE = 3;

// ------------------------------------------------------------------
// Initialize the board with '1'..'9' placeholders so players can see
// which number corresponds to which cell.
// ------------------------------------------------------------------
void initBoard(char board[SIZE][SIZE]) {
    int num = 1;
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            board[row][col] = '0' + num;
            num++;
        }
    }
}

// ------------------------------------------------------------------
// Display the board dynamically after every move.
// ------------------------------------------------------------------
void displayBoard(const char board[SIZE][SIZE]) {
    cout << "\n";
    for (int row = 0; row < SIZE; row++) {
        cout << "  ";
        for (int col = 0; col < SIZE; col++) {
            cout << board[row][col];
            if (col < SIZE - 1) cout << " | ";
        }
        cout << "\n";
        if (row < SIZE - 1) cout << " ---+---+---\n";
    }
    cout << "\n";
}

// ------------------------------------------------------------------
// Convert a 1-9 cell number into (row, col) coordinates.
// ------------------------------------------------------------------
void numberToCoords(int number, int& row, int& col) {
    row = (number - 1) / SIZE;
    col = (number - 1) % SIZE;
}

// ------------------------------------------------------------------
// Read a valid move from the current player: must be 1-9 and the
// target cell must still be empty (i.e. still holding its number).
// ------------------------------------------------------------------
void getMove(char board[SIZE][SIZE], char playerSymbol) {
    int choice;
    int row, col;

    while (true) {
        cout << "Player " << playerSymbol << ", enter your move (1-9): ";

        if (!(cin >> choice)) {
            // Non-numeric input
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number between 1 and 9.\n";
            continue;
        }

        if (choice < 1 || choice > 9) {
            cout << "Please choose a number between 1 and 9.\n";
            continue;
        }

        numberToCoords(choice, row, col);

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            cout << "That cell is already taken. Try again.\n";
            continue;
        }

        board[row][col] = playerSymbol;
        break;
    }
}

// ------------------------------------------------------------------
// Check all rows, columns, and both diagonals for a winning line.
// ------------------------------------------------------------------
bool checkWin(const char board[SIZE][SIZE], char playerSymbol) {
    // Rows and columns
    for (int i = 0; i < SIZE; i++) {
        bool rowWin = true, colWin = true;
        for (int j = 0; j < SIZE; j++) {
            if (board[i][j] != playerSymbol) rowWin = false;
            if (board[j][i] != playerSymbol) colWin = false;
        }
        if (rowWin || colWin) return true;
    }

    // Diagonals
    bool diag1 = true, diag2 = true;
    for (int i = 0; i < SIZE; i++) {
        if (board[i][i] != playerSymbol) diag1 = false;
        if (board[i][SIZE - 1 - i] != playerSymbol) diag2 = false;
    }

    return diag1 || diag2;
}

// ------------------------------------------------------------------
// Board is full when no cell still holds a digit placeholder.
// ------------------------------------------------------------------
bool isBoardFull(const char board[SIZE][SIZE]) {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (board[row][col] != 'X' && board[row][col] != 'O') {
                return false;
            }
        }
    }
    return true;
}

// ------------------------------------------------------------------
// Play a single round of Tic-Tac-Toe. Returns the winning symbol
// ('X' or 'O'), or ' ' for a draw.
// ------------------------------------------------------------------
char playRound() {
    char board[SIZE][SIZE];
    initBoard(board);

    char currentPlayer = 'X';
    displayBoard(board);

    while (true) {
        getMove(board, currentPlayer);
        displayBoard(board);

        if (checkWin(board, currentPlayer)) {
            cout << "Player " << currentPlayer << " wins!\n";
            return currentPlayer;
        }

        if (isBoardFull(board)) {
            cout << "It's a draw!\n";
            return ' ';
        }

        // Switch turns
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}

int main() {
    int scoreX = 0, scoreO = 0, draws = 0;
    char playAgain;

    cout << "===== Welcome to Tic-Tac-Toe =====\n";
    cout << "Players take turns entering a number (1-9) to place their mark:\n";
    cout << "  1 | 2 | 3\n ---+---+---\n  4 | 5 | 6\n ---+---+---\n  7 | 8 | 9\n";

    do {
        char result = playRound();

        if (result == 'X') scoreX++;
        else if (result == 'O') scoreO++;
        else draws++;

        cout << "\nScoreboard -> Player X: " << scoreX
             << " | Player O: " << scoreO
             << " | Draws: " << draws << "\n";

        cout << "\nPlay again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\nThanks for playing! Final Score -> X: " << scoreX
         << " | O: " << scoreO << " | Draws: " << draws << "\n";

    return 0;
}
