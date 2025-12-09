#include <stdio.h>
#include "card_system.h"
#include "SafeInput.h"

/* Skriver ut huvudmenyn för administrationsprogrammet. */
static void printMenu(void) {
    printf("==== Inpasseringssystem - Admin ====\n");
    printf("1. Remote open door\n");
    printf("2. List all cards in system\n");
    printf("3. Add / remove access\n");
    printf("4. Fake card test scanning\n");
    printf("5. Exit\n");
    printf("Val: ");
}

int main(void) {
    AppState state;
    initAppState(&state);
    loadCardsFromFile(&state);

    int running = 1;
    while (running) {
        int choice;
        printMenu();
        if (!SafeReadInt(&choice)) {
            printf("Ogiltig inmatning, skriv en siffra.\n\n");
            continue;
        }
        printf("\n");
        switch (choice) {
            case 1: remoteOpenDoor(); break;
            case 2: listAllCards(&state); break;
            case 3: addOrRemoveAccess(&state); break;
            case 4: fakeCardTestScanning(&state); break;
            case 5: running = 0; break;
            default: printf("Okänt menyval, försök igen.\n"); break;
        }
        printf("\n");
    }

    saveCardsToFile(&state);
    freeAppState(&state);
    return 0;
}
