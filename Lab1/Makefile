CC = gcc
CFLAGS = -Wall

SRC_DIR = console
SRC = $(SRC_DIR)/test.c
OUT = test

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
