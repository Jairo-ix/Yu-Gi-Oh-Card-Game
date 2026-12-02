#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "card.h"
#include "player.h"

int main() {
    srand((unsigned int)time(NULL));

    Player player1, player2;
    int playersCreated = 0;
    int choice;

    do {
        printf("\n========== YU-GI-OH! CARD BATTLE ==========\n");
        printf("1. Create Players\n");
        printf("2. Add Cards to Player\n");
        printf("3. Battle Other Player\n");
        printf("4. Trade Cards\n");
        printf("5. Quit Game\n");
        printf("Choose an option: ");

        if (scanf("%d", &choice) != 1) {
            int ch; // clear invalid characters from the input buffer
            while ((ch = getchar()) != '\n' && ch != EOF); // clear buffer
            printf("Invalid input. Please enter a number.\n");
            continue;
        }

        switch (choice) {
            case 1:
                initPlayer(&player1, "Yugi");
                initPlayer(&player2, "Kaiba");
                playersCreated = 1;
                printf("\nPlayers Yugi and Kaiba successfully created with 30-card decks and 8000 LP!\n");
                break;

            case 2:
                if (!playersCreated) {
                    printf("\nPlease create players first (Option 1).\n");
                    break;
                }
                {
                    char name[MAX_NAME_LEN], type[MAX_TYPE_LEN];
                    int atk, def, targetPlayer;

                    printf("Select Player (1 for Yugi, 2 for Kaiba): ");
                    if (scanf("%d", &targetPlayer) != 1) {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {}
                        printf("Invalid input. Please enter a number.\n");
                        break;
                    }
                    if (targetPlayer != 1 && targetPlayer != 2) {
                        printf("Invalid player selection. Choose 1 for Yugi or 2 for Kaiba.\n");
                        break;
                    }

                    printf("Enter Card Name: ");
                    if (scanf("%49s", name) != 1) {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {}
                        printf("Invalid input for card name.\n");
                        break;
                    }
                    {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {}
                    }

                    printf("Enter ATK: ");
                    if (scanf("%d", &atk) != 1) {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {}
                        printf("Invalid input. Please enter a number.\n");
                        break;
                    }

                    printf("Enter DEF: ");
                    if (scanf("%d", &def) != 1) {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {}
                        printf("Invalid input. Please enter a number.\n");
                        break;
                    }

                    printf("Enter Type (Fire/Earth/Thunder/Water): ");
                    if (scanf("%19s", type) != 1) {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {}
                        printf("Invalid input for card type.\n");
                        break;
                    }
                    {
                        int ch;
                        while ((ch = getchar()) != '\n' && ch != EOF) {}
                    }

                    if (targetPlayer == 1) {
                        addCardToDeck(&player1, name, atk, def, type);
                    } else {
                        addCardToDeck(&player2, name, atk, def, type);
                    }
                }
                break;

            case 3:
                if (!playersCreated) {
                    printf("\nPlease create players first (Option 1).\n");
                    break;
                }
                executeBattle(&player1, &player2);
                break;

            case 4:
                if (!playersCreated) {
                    printf("\nPlease create players first (Option 1).\n");
                    break;
                }
                cardTrading(&player1, &player2);
                break;

            case 5:
                printf("\nExiting game. Thanks for playing!\n");
                break;

            default:
                printf("\nInvalid option. Please choose between 1 and 5.\n");
        }
    } while (choice != 5);

    return 0;
}
