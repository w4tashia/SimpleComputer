CC = gcc
CFLAGS = -Wall


SRC_DIR = console

SRC = $(SRC_DIR)/test.c

OUT = test


OBJ = $(SRC:.c=.o)


$(OBJ): $(SRC)
	$(CC) $(CFLAGS) -c $(SRC) -o $(OBJ)


$(OUT): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(OUT)

clean:
	rm -f $(OUT) $(OBJ)
