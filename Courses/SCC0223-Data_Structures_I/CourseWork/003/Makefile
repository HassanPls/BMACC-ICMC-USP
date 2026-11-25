CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

TARGET = main
GEN = gerador

OBJS = main.o avl.o usuario.o

all: $(TARGET) $(GEN)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

$(GEN): gerador.c
	$(CC) $(CFLAGS) -o $(GEN) gerador.c

main.o: main.c avl.h usuario.h
	$(CC) $(CFLAGS) -c main.c

avl.o: avl.c avl.h
	$(CC) $(CFLAGS) -c avl.c

usuario.o: usuario.c usuario.h
	$(CC) $(CFLAGS) -c usuario.c

clean:
	rm -f *.o $(TARGET) $(GEN)