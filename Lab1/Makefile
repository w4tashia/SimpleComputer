CC = gcc
CFLAGS = -Wall

# Папка с исходниками
SRC_DIR = console
# Имя исходного файла
SRC = $(SRC_DIR)/test.c
# Имя выходного исполнимого файла
OUT = test

# Правило для компиляции
$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

# Правило для очистки
clean:
	rm -f $(OUT)
