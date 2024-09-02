CC = gcc

TARGET = viva

OBJS = viva.c

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

viva.o: viva.c
	$(CC) -c viva.c -o viva.o