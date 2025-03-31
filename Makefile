CC = gcc
CFLAGS = -Wall -Iinclude
DIR_SC = mySimpleComputer
DIR_MT = myTerm
HEADER_SC = include/mySimpleComputer.h
HEADER_MT = include/myTerm.h

SRC_SC = $(wildcard $(DIR_SC)/*.c)
OBJ_SC = $(SRC_SC:.c=.o)

SRC_MT = $(wildcard $(DIR_MT)/*.c)
OBJ_MT = $(SRC_MT:.c=.o)

all: build

build: console/pr01

run: console/pr01
	@ ./console/pr01 

libmySimpleComputer.a: $(OBJ_SC)
	@ ar rcs include/libmySimpleComputer.a $^

# libmyTerm.a: $(OBJ_MT)   libmyTerm.a
#   @ ar rcs include/libmyTerm.a $^  -lmyTerm

console/pr01: libmySimpleComputer.a console/pr01.o
	@ $(CC) console/pr01.o -Linclude -lmySimpleComputer -o console/pr01

$(DIR_SC)/%.o: $(DIR_SC)/%.c
	@ $(CC) $(CFLAGS) -c $< -o $@

$(DIR_MT)/%.o: $(DIR_MT)/%.c
	@ $(CC) $(CFLAGS) -c $< -o $@

console/%.o: console/%.c
	@ $(CC) $(CFLAGS) -c $< -o $@

clean:
	@ rm -f include/libmySimpleComputer.a console/pr01 console/pr01.o $(OBJ_SC) $(OBJ_MT)
# include/libmyTerm.a