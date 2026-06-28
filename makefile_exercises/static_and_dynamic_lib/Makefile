CC= gcc
CFLAGS= -Wall -fPIC
OBJ= shift_encoding.o shift_decoding.o
SRC= shift_encoding.c shift_decoding.c

all: encodec libencodec.so libencodec.a
%.o: %.c
	$(CC) $(CFLAGS) -c $<
libencodec.so: $(OBJ)
	$(CC) $(CFLAGS) -shared -o libencodec.so $(OBJ)
libencodec.a: $(OBJ)
	ar rcs libencodec.a $(OBJ)
main.o: main.c
	$(CC) $(CFLAGS) -c main.c
encodec: main.o libencodec.so
	$(CC) $(CFLAGS) main.o -L. -lencodec -Wl, -rpath=. -o encodec
clean:
	rm *.o *.so *.txt encodec
