#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"

#define MAX_DECK_SIZE 30
#define MAX_HAND_SIZE 5
#define QUEUE_SIZE 30

// Stack implementation for the Deck
typedef struct {
    MonsterCard cards[MAX_DECK_SIZE];
    int top;
} DeckStack;

// Queue implementation for Attack/Defense modes
typedef struct {
    MonsterCard cards[QUEUE_SIZE];
    int front;
    int rear;
    int size;
} CardQueue;

// Player Structure
typedef struct {
    char name[MAX_NAME_LEN];
    int lifePoints;
    DeckStack deck;
    MonsterCard hand[MAX_HAND_SIZE];
    int handCount;
    CardQueue attackQueue;
    CardQueue defenseQueue;
} Player;

// Function Declarations for Player and Battle Management
void initDeck(DeckStack *deck);
int isDeckEmpty(DeckStack *deck);
int isDeckFull(DeckStack *deck);
void pushDeck(DeckStack *deck, MonsterCard card);
MonsterCard popDeck(DeckStack *deck);

void initQueue(CardQueue *q);
int isQueueEmpty(CardQueue *q);
int isQueueFull(CardQueue *q);
void enqueue(CardQueue *q, MonsterCard card);
MonsterCard dequeue(CardQueue *q);

void initPlayer(Player *player, const char *name);
void addCardToDeck(Player *player, const char *name, int atk, int def, const char *type);
void drawCards(Player *player, int count);
void displayHand(Player *player);
int readInt(void);
MonsterCard playCardFromHand(Player *player, int index);

void executeBattle(Player *p1, Player *p2);
void cardTrading(Player *p1, Player *p2);

#endif
