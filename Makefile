CC = gcc

TARGET = calculator

OBJS = main.o calc.o bst.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

main.o: main.c
	$(CC) -c main.c -o main.o

calc.o: calc.c
	$(CC) -c calc.c -o calc.o

bst.o: bst.c
	$(CC) -c bst.c -o bst.o