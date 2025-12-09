#ifndef SAFEINPUT_H
#define SAFEINPUT_H

#include <stddef.h>

/* Läser in en rad från stdin till buffer (max size inkl. '\0').
   Tar bort radbrytning på slutet om den finns. Returnerar 1 vid OK, 0 vid EOF/fel. */
int SafeReadLine(char *buffer, size_t size);

/* Läser in ett heltal genom SafeReadLine + strtol.
   Returnerar 1 vid OK, 0 om inmatningen inte är ett "rent" heltal. */
int SafeReadInt(int *value);

#endif /* SAFEINPUT_H */
