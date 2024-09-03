CC = gcc

TARGET = viva

OBJS = viva.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

viva.o: viva.c
	$(CC) -c viva.c -o viva.o

clean:
	rm -f $(OBJS) $(TARGET)