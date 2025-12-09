#include "SafeInput.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Enkel, säker inläsning av text. Ser till att vi inte skriver utanför buffer
   och rensar bort resten av raden om den är för lång. */
int SafeReadLine(char *buffer, size_t size) {
    if (!buffer || size == 0) return 0;
    char *result = fgets(buffer, (int)size, stdin);
    if (!result) return 0;

    size_t len = strlen(buffer);
    if (len && buffer[len - 1] == '\n') buffer[len - 1] = '\0';
    else { int ch; while ((ch = getchar()) != '\n' && ch != EOF) {} } /* töm rad */
    return 1;
}

/* Läser in ett heltal på ett säkert sätt. Om användaren skriver något
   som inte bara är siffror returnerar vi 0. */
int SafeReadInt(int *value) {
    if (!value) return 0;
    char line[64], *endptr;
    if (!SafeReadLine(line, sizeof(line)) || line[0] == '\0') return 0;

    long temp = strtol(line, &endptr, 10);
    if (*endptr != '\0') return 0;  /* inte bara siffror */
    *value = (int)temp;
    return 1;
}
