
#include <stdio.h>
#include <stdlib.h>

#define SIZE 8

char board[SIZE][SIZE];

void initializeBoard()
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            board[i][j] = '.';
        }
    }

    // Place red pieces
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if((i + j) % 2 == 1)
                board[i][j] = 'r';
        }
    }

    // Place blue pieces
    for(int i = 5; i < 8; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if((i + j) % 2 == 1)
                board[i][j] = 'b';
        }
    }
}

void displayBoard()
{
    printf("\n   0 1 2 3 4 5 6 7\n");

    for(int i = 0; i < SIZE; i++)
    {
        printf("%d  ", i);

        for(int j = 0; j < SIZE; j++)
        {
            printf("%c ", board[i][j]);
        }

        printf("\n");
    }
}

int validMove(int r1, int c1, int r2, int c2, char player)
{
    if(r1 < 0 || r1 >= 8 || c1 < 0 || c1 >= 8 ||
       r2 < 0 || r2 >= 8 || c2 < 0 || c2 >= 8)
        return 0;

    if(board[r1][c1] != player || board[r2][c2] != '.')
        return 0;

    int direction = (player == 'r') ? 1 : -1;

    // Normal diagonal move
    if(r2 - r1 == direction &&
       abs(c2 - c1) == 1)
        return 1;

    // Capture move
    if(r2 - r1 == 2 * direction &&
       abs(c2 - c1) == 2)
    {
        int midRow = (r1 + r2) / 2;
        int midCol = (c1 + c2) / 2;

        char opponent = (player == 'r') ? 'b' : 'r';

        if(board[midRow][midCol] == opponent)
            return 1;
    }

    return 0;
}

void makeMove(int r1, int c1, int r2, int c2)
{
    board[r2][c2] = board[r1][c1];
    board[r1][c1] = '.';

    // Remove captured piece
    if(abs(r2 - r1) == 2)
    {
        int midRow = (r1 + r2) / 2;
        int midCol = (c1 + c2) / 2;

        board[midRow][midCol] = '.';
    }
}

int countPieces(char player)
{
    int count = 0;

    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
        {
            if(board[i][j] == player)
                count++;
        }
    }

    return count;
}

int main()
{
    initializeBoard();

    char player = 'r';
    int r1, c1, r2, c2;

    while(1)
    {
        displayBoard();

        if(countPieces('r') == 0 ||
           countPieces('b') == 0)
            break;

        printf("\nPlayer %c's turn\n", player);

        printf("Enter source row and column: ");
        if(scanf("%d %d", &r1, &c1) != 2)
            break;

        printf("Enter destination row and column: ");
        if(scanf("%d %d", &r2, &c2) != 2)
            break;

        if(validMove(r1, c1, r2, c2, player))
        {
            makeMove(r1, c1, r2, c2);

            player = (player == 'r') ? 'b' : 'r';
        }
        else
        {
            printf("\nInvalid move! Try again.\n");
        }
    }

    displayBoard();

    printf("\nPlayer %c wins!\n",
           countPieces('r') > 0 ? 'r' : 'b');

    return 0;
}
