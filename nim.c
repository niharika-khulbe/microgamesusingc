#include <stdio.h>

struct NimGame
{
    int piles[3];
    int currentPlayer;
    int totalObjects;
};

// Initialize the game
void initializeGame(struct NimGame *game)
{
    game->piles[0] = 5;
    game->piles[1] = 3;
    game->piles[2] = 7;

    game->currentPlayer = 1;
    game->totalObjects = 15;
}

// Display the current piles
void displayGame(struct NimGame *game)
{
    int i, j;

    printf("\n========== NIM GAME ==========\n");

    for(i = 0; i < 3; i++)
    {
        printf("Pile %d: ", i + 1);

        for(j = 0; j < game->piles[i]; j++)
        {
            printf("O ");
        }

        printf("(%d)\n", game->piles[i]);
    }

    printf("==============================\n");
}

// Take a move from the current player
void makeMove(struct NimGame *game)
{
    int pile, remove;

    while(1)
    {
        printf("\nPlayer %d's turn\n", game->currentPlayer);

        printf("Choose a pile (1-3): ");
        scanf("%d", &pile);

        if(pile < 1 || pile > 3)
        {
            printf("Invalid pile number! Try again.\n");
            continue;
        }

        if(game->piles[pile - 1] == 0)
        {
            printf("This pile is empty! Choose another pile.\n");
            continue;
        }

        printf("How many objects do you want to remove? ");
        scanf("%d", &remove);

        if(remove <= 0 || remove > game->piles[pile - 1])
        {
            printf("Invalid number of objects! Try again.\n");
            continue;
        }

        break;
    }

    // Update the selected pile
    game->piles[pile - 1] -= remove;

    // Update total remaining objects
    game->totalObjects -= remove;

    printf("\nPlayer %d removed %d object(s) from Pile %d.\n",
           game->currentPlayer, remove, pile);
}

// Check whether the game has ended
int checkWinner(struct NimGame *game)
{
    if(game->totalObjects == 0)
    {
        return game->currentPlayer;
    }

    return 0;
}

// Switch between players
void switchPlayer(struct NimGame *game)
{
    if(game->currentPlayer == 1)
    {
        game->currentPlayer = 2;
    }
    else
    {
        game->currentPlayer = 1;
    }
}

// Main function
int main()
{
    struct NimGame game;
    int loser;

    initializeGame(&game);

    printf("Welcome to Misere Nim!\n");
    printf("The player who removes the last object loses.\n");

    while(1)
    {
        displayGame(&game);

        makeMove(&game);

        loser = checkWinner(&game);

        if(loser != 0)
        {
            displayGame(&game);

            printf("\n========== GAME OVER ==========\n");
            printf("Player %d removed the last object.\n", loser);
            printf("Player %d WINS!\n", 3 - loser);
            printf("===============================\n");

            break;
        }

        switchPlayer(&game);
    }

    return 0;
}