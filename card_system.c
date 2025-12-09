#include "card_system.h"
#include "SafeInput.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

/* === Interna hjälpfunktioner (bara i denna fil) ==================== */

/* Vänta ett visst antal sekunder (fungerar både på Windows och Linux/macOS) */
static void waitSeconds(int seconds) {
    if (seconds <= 0) return;
#ifdef _WIN32
    Sleep((DWORD)seconds * 1000);
#else
    sleep((unsigned int)seconds);
#endif
}

/* Hämtar dagens datum som en sträng "YYYY-MM-DD" i buffer. */
static void getCurrentDate(char *buffer, size_t size) {
    if (!buffer || !size) return;
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (!local) { buffer[0] = '\0'; return; }

    snprintf(buffer, size, "%04d-%02d-%02d",
             local->tm_year + 1900, local->tm_mon + 1, local->tm_mday);
    buffer[size - 1] = '\0';
}

/* Sätter state i ett tomt grundläge */
static void initEmptyState(AppState *state) {
    state->cards = NULL;
    state->count = 0;
    state->capacity = 0;
}

/* === Publika init/städ-funktioner ================================= */

void initAppState(AppState *state) {
    if (!state) return;
    initEmptyState(state);
}

void freeAppState(AppState *state) {
    if (!state) return;
    free(state->cards);
    initEmptyState(state);
}

/* Ser till att det finns plats för minst ett kort till (växer 4,8,16...). */
static int ensureCapacity(AppState *state) {
    if (state->count < state->capacity) return 1;
    size_t newCap = state->capacity ? state->capacity * 2 : 4;
    Card *tmp = realloc(state->cards, newCap * sizeof(Card));
    if (!tmp) { printf("Minnesfel: kunde inte utöka listan med kort.\n"); return 0; }
    state->cards = tmp;
    state->capacity = newCap;
    return 1;
}

/* Letar efter ett kort med visst kortnummer. Returnerar pekare eller NULL. */
static Card *findCard(AppState *state, const char *cardNumber) {
    if (!state || !cardNumber) return NULL;
    for (size_t i = 0; i < state->count; ++i)
        if (strcmp(state->cards[i].cardNumber, cardNumber) == 0)
            return &state->cards[i];
    return NULL;
}

/* === Filhantering ================================================ */

/* Läser in kort från filen CARD_FILE om den finns. Format: nr;hasAccess;datum */
void loadCardsFromFile(AppState *state) {
    if (!state) return;
    FILE *f = fopen(CARD_FILE, "r");
    if (!f) return; /* första körningen – ingen fil än */

    char line[LINE_BUFFER_SIZE];
    while (fgets(line, sizeof(line), f)) {
        char number[CARD_NUMBER_MAX_LEN + 1], date[DATE_MAX_LEN + 1];
        int hasAccess, n = sscanf(line, "%31[^;];%d;%19s", number, &hasAccess, date);
        if (n != 3 || !ensureCapacity(state)) continue;

        Card *c = &state->cards[state->count++];
        strncpy(c->cardNumber, number, CARD_NUMBER_MAX_LEN);
        c->cardNumber[CARD_NUMBER_MAX_LEN] = '\0';
        c->hasAccess = hasAccess ? 1 : 0;
        strncpy(c->dateAdded, date, DATE_MAX_LEN);
        c->dateAdded[DATE_MAX_LEN] = '\0';
    }
    fclose(f);
}

/* Skriver alla kort till fil (hela filen skrivs om). */
void saveCardsToFile(const AppState *state) {
    if (!state) return;
    FILE *f = fopen(CARD_FILE, "w");
    if (!f) { printf("Kunde inte öppna %s för skrivning.\n", CARD_FILE); return; }

    for (size_t i = 0; i < state->count; ++i) {
        const Card *c = &state->cards[i];
        fprintf(f, "%s;%d;%s\n", c->cardNumber, c->hasAccess ? 1 : 0, c->dateAdded);
    }
    fclose(f);
}

/* === Funktioner som motsvarar menyvalen =========================== */

/* Öppnar dörren i 3 sekunder och visar lamp-status enligt uppgiften */
void remoteOpenDoor(void) {
    printf("Door opening...\nCURRENTLY LAMP IS: Green\n");
    waitSeconds(3);
    printf("Door closed.\nCURRENTLY LAMP IS: Red\n");
}

/* Skriver ut alla kort: kortnummer, status (access/nekad) och datum. */
void listAllCards(const AppState *state) {
    if (!state || state->count == 0) { printf("Inga kort i systemet.\n"); return; }

    printf("Kortnummer               | Status      | Datum\n");
    printf("---------------------------------------------------\n");
    for (size_t i = 0; i < state->count; ++i) {
        const Card *c = &state->cards[i];
        printf("%-24s | %-10s | %s\n",
               c->cardNumber,
               c->hasAccess ? "HAS ACCESS" : "NO ACCESS",
               c->dateAdded);
    }
}

/* Menyval för att lägga till eller ta bort access. Skapar kort om det saknas. */
void addOrRemoveAccess(AppState *state) {
    if (!state) return;

    char cardNumber[LINE_BUFFER_SIZE], date[DATE_MAX_LEN + 1];
    int choice;
    printf("Ange kortnummer: ");
    if (!SafeReadLine(cardNumber, sizeof(cardNumber))) { printf("Kunde inte läsa kortnummer.\n"); return; }
    if (!cardNumber[0]) { printf("Kortnummer får inte vara tomt.\n"); return; }

    printf("1. Ge access\n2. Ta bort access\nVal: ");
    if (!SafeReadInt(&choice)) { printf("Ogiltig inmatning.\n"); return; }
    if (choice != 1 && choice != 2) { printf("Val måste vara 1 eller 2.\n"); return; }

    getCurrentDate(date, sizeof(date));
    Card *card = findCard(state, cardNumber);
    if (!card) {
        if (!ensureCapacity(state)) return;
        card = &state->cards[state->count++];
        strncpy(card->cardNumber, cardNumber, CARD_NUMBER_MAX_LEN);
        card->cardNumber[CARD_NUMBER_MAX_LEN] = '\0';
    }

    card->hasAccess = (choice == 1);
    strncpy(card->dateAdded, date, DATE_MAX_LEN);
    card->dateAdded[DATE_MAX_LEN] = '\0';
    saveCardsToFile(state);

    printf("Kort %s har nu status: %s (datum %s)\n",
           card->cardNumber,
           card->hasAccess ? "HAS ACCESS" : "NO ACCESS",
           card->dateAdded);
}

/* Simulerar att man scannar ett kort vid dörren. Visar lampa grön/röd. */
void fakeCardTestScanning(const AppState *state) {
    if (!state) return;

    char cardNumber[LINE_BUFFER_SIZE];
    printf("Scanna kortnummer: ");
    if (!SafeReadLine(cardNumber, sizeof(cardNumber))) { printf("Kunde inte läsa kortnummer.\n"); return; }
    if (!cardNumber[0]) { printf("Kortnummer får inte vara tomt.\n"); return; }

    int found = 0, hasAccess = 0;
    for (size_t i = 0; i < state->count; ++i)
        if (strcmp(state->cards[i].cardNumber, cardNumber) == 0) {
            found = 1;
            hasAccess = state->cards[i].hasAccess;
            break;
        }

    if (found && hasAccess)
        printf("Access godkänd för kort %s\nCURRENTLY LAMP IS: Green\n", cardNumber);
    else
        printf("Access nekad för kort %s\nCURRENTLY LAMP IS: Red\n", cardNumber);
}
