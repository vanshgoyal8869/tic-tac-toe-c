#include <stdio.h>

char board[3][3];

void initBoard(void) {
    char cell = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = cell++;
        }
    }
}

void printBoard(void) {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
        if (i < 2) {
            printf("---|---|---\n");
        }
    }
    printf("\n");
}

char checkWinner(void) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
            return board[i][0];
        }
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
            return board[0][i];
        }
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        return board[0][0];
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        return board[0][2];
    }
    return ' ';
}

int main(void) {
    int choice;
    int moves = 0;
    char player = 'X';
    char winner = ' ';

    initBoard();

    printf("=== Tic-Tac-Toe ===\n");
    printf("Player 1: X | Player 2: O\n");

    while (moves < 9 && winner == ' ') {
        printBoard();
        printf("Player %c, enter a cell number (1-9): ", player);

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number from 1 to 9.\n");
            continue;
        }

        if (choice < 1 || choice > 9) {
            printf("Invalid cell. Choose a number between 1 and 9.\n");
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            printf("Cell %d is already taken. Try again.\n", choice);
            continue;
        }

        board[row][col] = player;
        moves++;
        winner = checkWinner();

        if (winner == ' ') {
            player = (player == 'X') ? 'O' : 'X';
        }
    }

    printBoard();

    if (winner != ' ') {
        printf("Player %c wins!\n", winner);
    } else {
        printf("It's a draw!\n");
    }

    return 0;
}
