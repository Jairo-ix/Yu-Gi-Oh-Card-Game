#ifndef CARD_H
#define CARD_H

#define MAX_NAME_LEN 50
#define MAX_TYPE_LEN 20

// Monster Card Struct
typedef struct {
    char name[MAX_NAME_LEN];
    int atk;
    int def;
    char type[MAX_TYPE_LEN];
} MonsterCard;

// Function Declarations for Cards
void createCard(MonsterCard *card, const char *name, int atk, int def, const char *type);
void displayCard(MonsterCard card);
int calculateTypeBonus(MonsterCard attacker, MonsterCard defender);

#endif 
