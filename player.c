#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "player.h"

// Stack Functions
void initDeck(DeckStack *deck) {
    deck->top = -1;
}

int isDeckEmpty(DeckStack *deck) {
    return deck->top == -1;
}

int isDeckFull(DeckStack *deck) {
    return deck->top >= MAX_DECK_SIZE - 1;
}

void pushDeck(DeckStack *deck, MonsterCard card) {
    if (!isDeckFull(deck)) {
        deck->cards[++(deck->top)] = card;
    }
}

MonsterCard popDeck(DeckStack *deck) {
    MonsterCard emptyCard = {"", 0, 0, ""};
    if (!isDeckEmpty(deck)) {
        return deck->cards[(deck->top)--];
    }
    return emptyCard;
}

// Queue Functions
void initQueue(CardQueue *q) {
    q->front = 0;
    q->rear = -1;
    q->size = 0;
}

int isQueueEmpty(CardQueue *q) {
    return q->size == 0;
}

int isQueueFull(CardQueue *q) {
    return q->size >= QUEUE_SIZE;
}

void enqueue(CardQueue *q, MonsterCard card) {
    if (!isQueueFull(q)) {
        q->rear = (q->rear + 1) % QUEUE_SIZE;
        q->cards[q->rear] = card;
        q->size++;
    }
}

MonsterCard dequeue(CardQueue *q) {
    MonsterCard emptyCard = {"", 0, 0, ""};
    if (!isQueueEmpty(q)) {
        MonsterCard card = q->cards[q->front];
        q->front = (q->front + 1) % QUEUE_SIZE;
        q->size--;
        return card;
    }
    return emptyCard;
}

// Player Functions
void initPlayer(Player *player, const char *name) {
    strncpy(player->name, name, MAX_NAME_LEN - 1);
    player->name[MAX_NAME_LEN - 1] = '\0';
    player->lifePoints = 8000;
    player->handCount = 0;
    initDeck(&(player->deck));
    initQueue(&(player->attackQueue));
    initQueue(&(player->defenseQueue));

    // Give player 30 default cards
    char buffer[MAX_NAME_LEN];
    const char *types[] = {"Fire", "Earth", "Thunder", "Water"};
    for (int i = 0; i < 30; i++) {
        snprintf(buffer, sizeof(buffer), "Monster_%d_%.35s", i + 1, player->name);
        MonsterCard c;
        createCard(&c, buffer, 1200 + (i * 30) % 800, 1000 + (i * 20) % 700, types[i % 4]);
        pushDeck(&(player->deck), c);
    }
}

void addCardToDeck(Player *player, const char *name, int atk, int def, const char *type) {
    if (!isDeckFull(&(player->deck))) {
        MonsterCard c;
        createCard(&c, name, atk, def, type);
        pushDeck(&(player->deck), c);
        printf("Successfully added %s to %s's deck!\n", name, player->name);
    } else {
        printf("Error: Deck is full (max 30 cards).\n");
    }
}

void drawCards(Player *player, int count) {
    for (int i = 0; i < count; i++) {
        if (player->handCount < MAX_HAND_SIZE && !isDeckEmpty(&(player->deck))) {
            player->hand[player->handCount++] = popDeck(&(player->deck));
        }
    }
}

void displayHand(Player *player) {
    printf("\n--- %s's Hand ---\n", player->name);
    for (int i = 0; i < player->handCount; i++) {
        printf("[%d] ", i + 1);
        displayCard(player->hand[i]);
    }
}

// Helper to remove a card from hand after selection and shift array
MonsterCard playCardFromHand(Player *player, int index) {
    MonsterCard chosen = player->hand[index];
    for (int i = index; i < player->handCount - 1; i++) {
        player->hand[i] = player->hand[i + 1];
    }
    player->handCount--;
    return chosen;
}

// Helper to flush bad input up to newline or EOF
static void flushInputLine(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
}

// Helper to check if a player has no usable cards left anywhere
static int hasNoUsableCards(Player *p) {
    return isDeckEmpty(&(p->deck)) &&
           p->handCount == 0 &&
           isQueueEmpty(&(p->attackQueue)) &&
           isQueueEmpty(&(p->defenseQueue));
}

// Battle & Trading Resolution
void executeBattle(Player *p1, Player *p2) {
    if ((isDeckEmpty(&(p1->deck)) && p1->handCount == 0) ||
        (isDeckEmpty(&(p2->deck)) && p2->handCount == 0)) {
        printf("Players must be created and have cards before battling!\n");
        return;
    }

    // Coin toss for turn order
    int p1First = rand() % 2;
    Player *firstPlayer = p1First ? p1 : p2;
    Player *secondPlayer = p1First ? p2 : p1;
    printf("\n[Coin Toss] %s goes first!\n", firstPlayer->name);

    // Draw initial 5 cards
    drawCards(firstPlayer, 5);
    drawCards(secondPlayer, 5);

    int round = 1;
    int roundsPlayed = 0;

    while (firstPlayer->lifePoints > 0 && secondPlayer->lifePoints > 0) {
        roundsPlayed = round;

        // Clear any leftover cards from previous rounds so each round is unique
        initQueue(&(firstPlayer->attackQueue));
        initQueue(&(firstPlayer->defenseQueue));
        initQueue(&(secondPlayer->attackQueue));
        initQueue(&(secondPlayer->defenseQueue));

        printf("\n================ ROUND %d ================\n", round);
        printf("%s LP: %d | %s LP: %d\n",
               firstPlayer->name, firstPlayer->lifePoints,
               secondPlayer->name, secondPlayer->lifePoints);

        // First Player turn setup (Attack & Defense Queues)
        int choiceAtk1 = 0, choiceDef1 = 0;
        if (firstPlayer->handCount > 0) {
            displayHand(firstPlayer);
            printf("%s, choose card index from hand for ATTACK queue (0 to skip): ", firstPlayer->name);
            if (scanf("%d", &choiceAtk1) != 1) {
                flushInputLine();
                printf("Invalid input, skipping ATTACK queue.\n");
                choiceAtk1 = 0;
            }
            if (choiceAtk1 > 0 && choiceAtk1 <= firstPlayer->handCount) {
                enqueue(&(firstPlayer->attackQueue), playCardFromHand(firstPlayer, choiceAtk1 - 1));
            } else if (choiceAtk1 != 0) {
                printf("Invalid card index, skipping.\n");
            }
        } else {
            printf("\n%s has no cards in hand for ATTACK queue.\n", firstPlayer->name);
        }

        if (firstPlayer->handCount > 0) {
            displayHand(firstPlayer);
            printf("%s, choose card index from hand for DEFENSE queue (0 to skip): ", firstPlayer->name);
            if (scanf("%d", &choiceDef1) != 1) {
                flushInputLine();
                printf("Invalid input, skipping DEFENSE queue.\n");
                choiceDef1 = 0;
            }
            if (choiceDef1 > 0 && choiceDef1 <= firstPlayer->handCount) {
                enqueue(&(firstPlayer->defenseQueue), playCardFromHand(firstPlayer, choiceDef1 - 1));
            } else if (choiceDef1 != 0) {
                printf("Invalid card index, skipping.\n");
            }
        } else {
            printf("\n%s has no cards in hand for DEFENSE queue.\n", firstPlayer->name);
        }

        // Second Player turn setup (Attack & Defense Queues)
        int choiceAtk2 = 0, choiceDef2 = 0;
        if (secondPlayer->handCount > 0) {
            displayHand(secondPlayer);
            printf("%s, choose card index from hand for ATTACK queue (0 to skip): ", secondPlayer->name);
            if (scanf("%d", &choiceAtk2) != 1) {
                flushInputLine();
                printf("Invalid input, skipping ATTACK queue.\n");
                choiceAtk2 = 0;
            }
            if (choiceAtk2 > 0 && choiceAtk2 <= secondPlayer->handCount) {
                enqueue(&(secondPlayer->attackQueue), playCardFromHand(secondPlayer, choiceAtk2 - 1));
            } else if (choiceAtk2 != 0) {
                printf("Invalid card index, skipping.\n");
            }
        } else {
            printf("\n%s has no cards in hand for ATTACK queue.\n", secondPlayer->name);
        }

        if (secondPlayer->handCount > 0) {
            displayHand(secondPlayer);
            printf("%s, choose card index from hand for DEFENSE queue (0 to skip): ", secondPlayer->name);
            if (scanf("%d", &choiceDef2) != 1) {
                flushInputLine();
                printf("Invalid input, skipping DEFENSE queue.\n");
                choiceDef2 = 0;
            }
            if (choiceDef2 > 0 && choiceDef2 <= secondPlayer->handCount) {
                enqueue(&(secondPlayer->defenseQueue), playCardFromHand(secondPlayer, choiceDef2 - 1));
            } else if (choiceDef2 != 0) {
                printf("Invalid card index, skipping.\n");
            }
        } else {
            printf("\n%s has no cards in hand for DEFENSE queue.\n", secondPlayer->name);
        }

        // Each player chooses whether to activate Attack (1) or Defense (2)
        int mode1 = 0, mode2 = 0;
        if (!isQueueEmpty(&(firstPlayer->attackQueue)) || !isQueueEmpty(&(firstPlayer->defenseQueue))) {
            printf("\n%s, choose mode to activate (1 for Attack Queue, 2 for Defense Queue): ", firstPlayer->name);
            if (scanf("%d", &mode1) != 1) {
                flushInputLine();
                mode1 = 0;
            }
        }
        if (!isQueueEmpty(&(secondPlayer->attackQueue)) || !isQueueEmpty(&(secondPlayer->defenseQueue))) {
            printf("%s, choose mode to activate (1 for Attack Queue, 2 for Defense Queue): ", secondPlayer->name);
            if (scanf("%d", &mode2) != 1) {
                flushInputLine();
                mode2 = 0;
            }
        }

        // Dequeue matching 
        MonsterCard c1, c2;
        int hasC1 = 0, hasC2 = 0;

        if (mode1 == 1 && !isQueueEmpty(&(firstPlayer->attackQueue))) {
            c1 = dequeue(&(firstPlayer->attackQueue));
            hasC1 = 1;
        } else if (mode1 == 2 && !isQueueEmpty(&(firstPlayer->defenseQueue))) {
            c1 = dequeue(&(firstPlayer->defenseQueue));
            hasC1 = 1;
        }

        if (mode2 == 1 && !isQueueEmpty(&(secondPlayer->attackQueue))) {
            c2 = dequeue(&(secondPlayer->attackQueue));
            hasC2 = 1;
        } else if (mode2 == 2 && !isQueueEmpty(&(secondPlayer->defenseQueue))) {
            c2 = dequeue(&(secondPlayer->defenseQueue));
            hasC2 = 1;
        }

        // Resolve Battle & Apply Type Bonuses
        if (hasC1 && hasC2) {
            printf("\n[Battle] %s activates %s (%s) vs %s activates %s (%s)\n",
                   firstPlayer->name, c1.name, (mode1 == 1) ? "ATK" : "DEF",
                   secondPlayer->name, c2.name, (mode2 == 1) ? "ATK" : "DEF");

            if (mode1 == 1 && mode2 == 2) {
                int bonus = calculateTypeBonus(c1, c2);
                int finalAtk = c1.atk + bonus;
                int damage = finalAtk - c2.def;
                if (damage > 0) {
                    secondPlayer->lifePoints -= damage;
                    printf("Result: Attack succeeds! %s takes %d damage.\n", secondPlayer->name, damage);
                } else {
                    printf("Result: Defense holds! No Life Points lost.\n");
                }
            } else if (mode2 == 1 && mode1 == 2) {
                int bonus = calculateTypeBonus(c2, c1);
                int finalAtk = c2.atk + bonus;
                int damage = finalAtk - c1.def;
                if (damage > 0) {
                    firstPlayer->lifePoints -= damage;
                    printf("Result: Attack succeeds! %s takes %d damage.\n", firstPlayer->name, damage);
                } else {
                    printf("Result: Defense holds! No Life Points lost.\n");
                }
            } else if (mode1 == 2 && mode2 == 2) {
                printf("Result: Both players activated Defense! No Life Points lost.\n");
            } else if (mode1 == 1 && mode2 == 1) {
                int total1 = c1.atk + calculateTypeBonus(c1, c2);
                int total2 = c2.atk + calculateTypeBonus(c2, c1);
                if (total1 > total2) {
                    int diff = total1 - total2;
                    secondPlayer->lifePoints -= diff;
                    printf("Result: %s wins the clash (%d vs %d)! %s loses %d LP.\n",
                           firstPlayer->name, total1, total2, secondPlayer->name, diff);
                } else if (total2 > total1) {
                    int diff = total2 - total1;
                    firstPlayer->lifePoints -= diff;
                    printf("Result: %s wins the clash (%d vs %d)! %s loses %d LP.\n",
                           secondPlayer->name, total2, total1, firstPlayer->name, diff);
                } else {
                    printf("Result: Equal ATK (%d vs %d)! Neither player loses LP.\n", total1, total2);
                }
            }

            printf("Updated LP -> %s: %d | %s: %d\n",
                   firstPlayer->name, firstPlayer->lifePoints,
                   secondPlayer->name, secondPlayer->lifePoints);

            if (firstPlayer->lifePoints <= 0 || secondPlayer->lifePoints <= 0) {
                break;
            }
        } else if (hasC1 && !hasC2) {
            if (mode1 == 1 && c1.atk > 0) {
                secondPlayer->lifePoints -= c1.atk;
                printf("\n[Direct Attack] %s has no active card! %s attacks directly with %s for %d damage!\n",
                       secondPlayer->name, firstPlayer->name, c1.name, c1.atk);
                printf("Updated LP -> %s: %d | %s: %d\n",
                       firstPlayer->name, firstPlayer->lifePoints,
                       secondPlayer->name, secondPlayer->lifePoints);
                if (firstPlayer->lifePoints <= 0 || secondPlayer->lifePoints <= 0) {
                    break;
                }
            } else {
                printf("\n[Battle] %s activated %s in %s mode while %s had no active card. No LP lost.\n",
                       firstPlayer->name, c1.name, (mode1 == 1) ? "ATK" : "DEF", secondPlayer->name);
            }
        } else if (hasC2 && !hasC1) {
            if (mode2 == 1 && c2.atk > 0) {
                firstPlayer->lifePoints -= c2.atk;
                printf("\n[Direct Attack] %s has no active card! %s attacks directly with %s for %d damage!\n",
                       firstPlayer->name, secondPlayer->name, c2.name, c2.atk);
                printf("Updated LP -> %s: %d | %s: %d\n",
                       firstPlayer->name, firstPlayer->lifePoints,
                       secondPlayer->name, secondPlayer->lifePoints);
                if (firstPlayer->lifePoints <= 0 || secondPlayer->lifePoints <= 0) {
                    break;
                }
            } else {
                printf("\n[Battle] %s activated %s in %s mode while %s had no active card. No LP lost.\n",
                       secondPlayer->name, c2.name, (mode2 == 1) ? "ATK" : "DEF", firstPlayer->name);
            }
        } else {
            printf("\n[Battle] Neither player had an active card to engage this round.\n");
        }

        // Refill hands back to 5 cards when possible
        if (firstPlayer->handCount < MAX_HAND_SIZE) {
            drawCards(firstPlayer, MAX_HAND_SIZE - firstPlayer->handCount);
        }
        if (secondPlayer->handCount < MAX_HAND_SIZE) {
            drawCards(secondPlayer, MAX_HAND_SIZE - secondPlayer->handCount);
        }

        // Stop if either player has no usable cards remaining
        if (hasNoUsableCards(firstPlayer) || hasNoUsableCards(secondPlayer)) {
            printf("\nA player has no usable cards remaining! Ending battle.\n");
            break;
        }

        round++;
    }

    // Declare Winner
    printf("\n================ GAME OVER ================\n");
    printf("Final Stats After %d Rounds:\n", roundsPlayed);
    printf("%s Final LP: %d\n", p1->name, p1->lifePoints);
    printf("%s Final LP: %d\n", p2->name, p2->lifePoints);

    if (p1->lifePoints > p2->lifePoints) {
        printf("Winner: %s!\n", p1->name);
    } else if (p2->lifePoints > p1->lifePoints) {
        printf("Winner: %s!\n", p2->name);
    } else {
        printf("The game ends in a Draw!\n");
    }
}

// Card Trading (Bonus)
void cardTrading(Player *p1, Player *p2) {
    if (isDeckEmpty(&(p1->deck)) || isDeckEmpty(&(p2->deck))) {
        printf("Both players must have cards in their decks before trading.\n");
        return;
    }

    int count1 = p1->deck.top + 1;
    int count2 = p2->deck.top + 1;

    printf("\n=== CARD TRADING (EXTRA CREDIT) ===\n");
    printf("--- %s's Deck (%d cards) ---\n", p1->name, count1);
    for (int i = 0; i < count1; i++) {
        printf("[%d] ", i + 1);
        displayCard(p1->deck.cards[i]);
    }

    printf("\n--- %s's Deck (%d cards) ---\n", p2->name, count2);
    for (int i = 0; i < count2; i++) {
        printf("[%d] ", i + 1);
        displayCard(p2->deck.cards[i]);
    }

    int idx1 = 0, idx2 = 0;
    printf("\n%s, select card index to trade (1-%d): ", p1->name, count1);
    if (scanf("%d", &idx1) != 1 || idx1 < 1 || idx1 > count1) {
        flushInputLine();
        printf("Invalid card selection for %s. Trade cancelled.\n", p1->name);
        return;
    }

    printf("%s, select card index to trade (1-%d): ", p2->name, count2);
    if (scanf("%d", &idx2) != 1 || idx2 < 1 || idx2 > count2) {
        flushInputLine();
        printf("Invalid card selection for %s. Trade cancelled.\n", p2->name);
        return;
    }

    MonsterCard temp = p1->deck.cards[idx1 - 1];
    p1->deck.cards[idx1 - 1] = p2->deck.cards[idx2 - 1];
    p2->deck.cards[idx2 - 1] = temp;

    printf("\nTrade complete! %s traded card #%d for %s's card #%d.\n",
           p1->name, idx1, p2->name, idx2);
    printf("Deck sizes remain unchanged (%s: %d cards, %s: %d cards).\n",
           p1->name, count1, p2->name, count2);
}
