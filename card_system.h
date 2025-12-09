#ifndef CARD_SYSTEM_H
#define CARD_SYSTEM_H

#include <stddef.h>

/* Filnamn där vi sparar alla kort */
#define CARD_FILE           "cards.txt"

/* Maxlängder på strängar (utan '\0') */
#define CARD_NUMBER_MAX_LEN 31
#define DATE_MAX_LEN        19
#define LINE_BUFFER_SIZE    256

/* Beskriver ett kort i systemet.
   cardNumber  - själva kortnumret (t.ex. "1212").
   hasAccess   - 1 om kortet har access, 0 om det är nekat.
   dateAdded   - datum då kortet senast skapades/ändrades (YYYY-MM-DD). */
typedef struct {
    char  cardNumber[CARD_NUMBER_MAX_LEN + 1];
    int   hasAccess;
    char  dateAdded[DATE_MAX_LEN + 1];
} Card;

/* All "state" för programmet samlas här.
   cards    - dynamisk array med alla kort.
   count    - hur många kort som faktiskt används.
   capacity - hur mycket minne vi har allokerat. */
typedef struct {
    Card   *cards;
    size_t  count;
    size_t  capacity;
} AppState;

/* Initierar state till tomt läge och frigör vid avslut */
void initAppState(AppState *state);
void freeAppState(AppState *state);

/* Läser/skriv alla kort från/till fil (hela filen skrivs om vid sparning) */
void loadCardsFromFile(AppState *state);
void saveCardsToFile(const AppState *state);

/* Funktioner som motsvarar menyvalen */
void remoteOpenDoor(void);                 /* Simulerar dörr + grön/röd lampa */
void listAllCards(const AppState *state);  /* Skriver ut alla kort i systemet */
void addOrRemoveAccess(AppState *state);   /* Lägg till / ta bort access      */
void fakeCardTestScanning(const AppState *state); /* Fake scanning + lampa   */

#endif /* CARD_SYSTEM_H */
