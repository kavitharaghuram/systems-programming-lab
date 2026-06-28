CC = gcc
CFLAGS= -Wall
SRC=$(wildcard *.c)
OBJ=$(SRC:.c=.o)

autoapp: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o autoapp
%.o: %.c
	$(CC) $(CFLAGS) -c $<
clean:
	rm *.o autoapp

