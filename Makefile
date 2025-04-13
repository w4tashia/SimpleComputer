CC = gcc
CFLAGS = -Wall -I$(CURDIR)/include
DIR_SC = mySimpleComputer
DIR_MT = myTerm
DIR_BC = myBigChars
DIR_CONSOLE = console
HEADER_SC = include/mySimpleComputer.h
HEADER_MT = include/myTerm.h
HEADER_BC = include/myBigChars.h

SRC_SC = $(wildcard $(DIR_SC)/*.c)
OBJ_SC = $(SRC_SC:.c=.o)

SRC_MT = $(wildcard $(DIR_MT)/*.c)
OBJ_MT = $(SRC_MT:.c=.o)

SRC_BC = $(wildcard $(DIR_BC)/*.c)
OBJ_BC = $(SRC_BC:.c=.o)

SRC_CONSOLE = $(wildcard $(DIR_CONSOLE)/font.c)
OBJ_CONSOLE = $(SRC_CONSOLE:.c=.o)

all: build

build: console/pr01

run: console/pr01
	@./console/pr01 

libmySimpleComputer.a: $(OBJ_SC)
	@ar rcs include/libmySimpleComputer.a $^

libmyTerm.a: $(OBJ_MT)
	@ar rcs include/libmyTerm.a $^

libmyBigChars.a: $(OBJ_BC)
	@ar rcs include/libmyBigChars.a $^

console/pr01: libmySimpleComputer.a libmyTerm.a libmyBigChars.a $(OBJ_CONSOLE) console/pr01.o
	@$(CC) console/pr01.o $(OBJ_CONSOLE) -Linclude -lmySimpleComputer -lmyTerm -lmyBigChars -o console/pr01

$(DIR_SC)/%.o: $(DIR_SC)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(DIR_MT)/%.o: $(DIR_MT)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(DIR_BC)/%.o: $(DIR_BC)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(DIR_CONSOLE)/%.o: $(DIR_CONSOLE)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f include/libmySimpleComputer.a include/libmyTerm.a include/libmyBigChars.a console/pr01 console/pr01.o $(OBJ_SC) $(OBJ_MT) $(OBJ_BC) $(OBJ_CONSOLE)
