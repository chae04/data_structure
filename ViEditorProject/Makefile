CC = gcc

TARGET = viva

OBJS = viva.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS) -lncurses

viva.o: viva.c
	$(CC) -c viva.c -o viva.o

clean:
ifeq ($(OS),Windows_NT)
	del /f viva.o viva
	del /f viva.exe
else
	rm -f viva.o viva
	rm -f viva.exe
endif