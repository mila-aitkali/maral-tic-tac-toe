#include "tictactoe.hpp"

#include <iostream>
#include <cctype>

using namespace std;

void initializeBoard(array<char, 9>& board) {
    for (int i = 0; i < 9; i++) {
        board[i] = '1' + i;
    }
}

void printBoard(const array<char, 9>& board) {
    cout << "\n";
    cout << "    " << board[0] << "  |  " << board[1] << "  |  " << board[2] << "\n";
    cout << "  -----+-----+-----\n";
    cout << "    " << board[3] << "  |  " << board[4] << "  |  " << board[5] << "\n";
    cout << "  -----+-----+-----\n";
    cout << "    " << board[6] << "  |  " << board[7] << "  |  " << board[8] << "\n";
    cout << "\n";
}

bool isDigitsOnly(const string& input) {
    if (input.empty()) {
        return false;
    }

    for (char ch : input) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }

    return true;
}

bool isValidMove(const array<char, 9>& board, const string& input, int& move) {
    if (!isDigitsOnly(input)) {
        return false;
    }

    if (input.size() != 1) {
        return false;
    }

    move = input[0] - '0';

    if (move < 1 || move > 9) {
        return false;
    }

    if (board[move - 1] == 'X' || board[move - 1] == 'O') {
        return false;
    }

    return true;
}

bool checkWin(const array<char, 9>& board, char player) {
    return
        (board[0] == player && board[1] == player && board[2] == player) ||
        (board[3] == player && board[4] == player && board[5] == player) ||
        (board[6] == player && board[7] == player && board[8] == player) ||
        (board[0] == player && board[3] == player && board[6] == player) ||
        (board[1] == player && board[4] == player && board[7] == player) ||
        (board[2] == player && board[5] == player && board[8] == player) ||
        (board[0] == player && board[4] == player && board[8] == player) ||
        (board[2] == player && board[4] == player && board[6] == player);
}

bool checkDraw(const array<char, 9>& board) {
    for (char cell : board) {
        if (cell != 'X' && cell != 'O') {
            return false;
        }
    }

    return true;
}

bool playAgainPrompt() {
    string input;

    while (true) {
        cout << "Would you like to play again (yes/no)? ";
        getline(cin, input);

        if (input == "yes") {
            return true;
        }

        if (input == "no") {
            return false;
        }

        cout << "\nThat is not a valid entry!\n\n";
    }
}

void playGame() {
    array<char, 9> board;
    initializeBoard(board);

    char currentPlayer = 'X';

    printBoard(board);

    while (true) {
        string input;
        int move = 0;

        cout << "Player " << currentPlayer << ", what is your move? ";
        getline(cin, input);

        if (!isValidMove(board, input, move)) {
            cout << "\nThat is not a valid move! Try again.\n";
            printBoard(board);
            continue;
        }

        board[move - 1] = currentPlayer;
        printBoard(board);

        if (checkWin(board, currentPlayer)) {
            cout << "Player " << currentPlayer << " wins!\n\n";
            break;
        }

        if (checkDraw(board)) {
            cout << "It's a draw!\n\n";
            break;
        }

        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
    }
}