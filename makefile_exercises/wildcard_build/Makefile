CC= gcc
CFLAGS= -Wall
SRC= $(wildcard *.c)
OBJ= $(SRC:.c=.o)

calculator: $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o calculator
%.o: %.c
	$(CC) $(CFLAGS) -c $<
clean:
	rm -f *.o calculator
