TARGET = lab8_integrity

CC = gcc
CFLAGS = -Wall

FORMAT = clang-format -i -style=Google

all: format $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET)

format:
	$(FORMAT) main.c
	@echo "Код відформатовано за стандартом Google Style."

clean:
	rm -f $(TARGET) *.tmp
	@echo "Очищення завершено: видалено бінарні та тимчасові файли."
