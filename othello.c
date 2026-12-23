
#include <stdio.h>

#define SIZE 8

char board[SIZE][SIZE];

int dr[] = {-1,-1,-1,0,0,1,1,1};
int dc[] = {-1,0,1,-1,1,-1,0,1};

void initializeBoard()
{
    for(int i = 0; i < SIZE; i++)
    {
        for(int j = 0; j < SIZE; j++)
            board[i][j] = '.';
    }

    board[3][3] = 'W';
    board[3][4] = 'B';
    board[4][3] = 'B';
    board[4][4] = 'W';
}

void displayBoard()
{
    printf("\n   0 1 2 3 4 5 6 7\n");

    for(int i = 0; i < SIZE; i++)
    {
        printf("%d  ", i);

        for(int j = 0; j < SIZE; j++)
            printf("%c ", board[i][j]);

        printf("\n");
    }
}

int validMove(int row, int col, char player)
{
    if(row < 0 || row >= SIZE ||
       col < 0 || col >= SIZE ||
       board[row][col] != '.')
        return 0;

    char opponent = (player == 'B') ? 'W' : 'B';

    for(int d = 0; d < 8; d++)
    {
        int r = row + dr[d];
        int c = col + dc[d];
        int foundOpponent = 0;

        while(r >= 0 && r < SIZE &&
              c >= 0 && c < SIZE &&
              board[r][c] == opponent)
        {
            foundOpponent = 1;
            r += dr[d];
            c += dc[d];
        }

        if(foundOpponent &&
           r >= 0 && r < SIZE &&
           c >= 0 && c < SIZE &&
           board[r][c] == player)
            return 1;
    }

    return 0;
}

void makeMove(int row, int col, char player)
{
    char opponent = (player == 'B') ? 'W' : 'B';

    board[row][col] = player;

    for(int d = 0; d < 8; d++)
    {
        int r = row + dr[d];
        int c = col + dc[d];

        int positions[SIZE];
        int count = 0;

        while(r >= 0 && r < SIZE &&
              c >= 0 && c < SIZE &&
              board[r][c] == opponent)
        {
            positions[count++] = r * SIZE + c;

            r += dr[d];
            c += dc[d];
        }

        if(count > 0 &&
           r >= 0 && r < SIZE &&
           c >= 0 && c < SIZE &&
           board[r][c] == player)
        {
            for(int i = 0; i < count; i++)
            {
                int pos = positions[i];

                board[pos / SIZE][pos % SIZE] = player;
            }
        }
    }
}

int countPieces(char player)
{
    int count = 0;

    for(int i = 0; i < SIZE; i++)
        for(int j = 0; j < SIZE; j++)
            if(board[i][j] == player)
                count++;

    return count;
}

int hasValidMove(char player)
{
    for(int i = 0; i < SIZE; i++)
        for(int j = 0; j < SIZE; j++)
            if(validMove(i, j, player))
                return 1;

    return 0;
}

int main()
{
    initializeBoard();

    char player = 'B';
    int row, col;
    int consecutivePasses = 0;

    while(consecutivePasses < 2)
    {
        displayBoard();

        printf("\nBlack: %d  White: %d\n",
               countPieces('B'), countPieces('W'));

        if(!hasValidMove(player))
        {
            printf("\nPlayer %c has no valid move. Passing turn.\n",
                   player);

            consecutivePasses++;
            player = (player == 'B') ? 'W' : 'B';

            continue;
        }

        consecutivePasses = 0;

        printf("\nPlayer %c's turn\n", player);
        printf("Enter row and column: ");

        if(scanf("%d %d", &row, &col) != 2)
            break;

        if(validMove(row, col, player))
        {
            makeMove(row, col, player);

            player = (player == 'B') ? 'W' : 'B';
        }
        else
        {
            printf("\nInvalid move! Try again.\n");
        }
    }

    displayBoard();

    int black = countPieces('B');
    int white = countPieces('W');

    printf("\nFinal Score:\n");
    printf("Black: %d\nWhite: %d\n", black, white);

    if(black > white)
        printf("Black wins!\n");
    else if(white > black)
        printf("White wins!\n");
    else
        printf("It's a draw!\n");

    return 0;
}
