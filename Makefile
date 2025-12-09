CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
OBJ     = main.o card_system.o SafeInput.o

all: main

main: $(OBJ)
	$(CC) $(CFLAGS) -o main $(OBJ)

main.o: main.c card_system.h SafeInput.h
	$(CC) $(CFLAGS) -c main.c

card_system.o: card_system.c card_system.h SafeInput.h
	$(CC) $(CFLAGS) -c card_system.c

SafeInput.o: SafeInput.c SafeInput.h
	$(CC) $(CFLAGS) -c SafeInput.c

clean:
	rm -f $(OBJ) main
