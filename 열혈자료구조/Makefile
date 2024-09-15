# 컴파일할 파일
TARGET = app
SRC = DLinkedList.c ArrayBaseStack.c ALGraphKruskal.c PriorityQueue.c UsefulHeap.c

# 컴파일러 및 옵션
CC = gcc

# 기본 규칙: 타겟 파일을 생성
$(TARGET): $(SRC)
	$(CC) -o $(TARGET) $(SRC)

# 'make clean' 명령어로 타겟 파일을 삭제
clean:
	rm -f $(TARGET)