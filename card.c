#include <stdio.h>
#include <string.h>
#include "card.h"

// Initialize/Create a Monster Card
void createCard(MonsterCard *card, const char *name, int atk, int def, const char *type) {
    strncpy(card->name, name, MAX_NAME_LEN - 1);
    card->name[MAX_NAME_LEN - 1] = '\0';
    card->atk = atk;
    card->def = def;
    strncpy(card->type, type, MAX_TYPE_LEN - 1);
    card->type[MAX_TYPE_LEN - 1] = '\0';
}

// Display Card Details
void displayCard(MonsterCard card) {
    printf("Name: %-15s | ATK: %-4d | DEF: %-4d | Type: %s\n", card.name, card.atk, card.def, card.type);
}

// Type Bonus Logic (+200 ATK bonus):
// Fire -> Earth -> Thunder -> Water -> Fire
int calculateTypeBonus(MonsterCard attacker, MonsterCard defender) {
    if (strcmp(attacker.type, "Fire") == 0 && strcmp(defender.type, "Earth") == 0) return 200;
    if (strcmp(attacker.type, "Earth") == 0 && strcmp(defender.type, "Thunder") == 0) return 200;
    if (strcmp(attacker.type, "Thunder") == 0 && strcmp(defender.type, "Water") == 0) return 200;
    if (strcmp(attacker.type, "Water") == 0 && strcmp(defender.type, "Fire") == 0) return 200;
    return 0;
}
