CC = gcc
CFLAGS = -Wall -Iinclude
DIR = mySimpleComputer
HEADER = include/mySimpleComputer.h

all: build

build: console/pr01

run: console/pr01
	@ ./console/pr01 

libmySimpleComputer.a: $(DIR)/memory.o $(DIR)/registers.o $(DIR)/accumulator_icounter.o $(DIR)/commands.o $(DIR)/output.o
	@ ar rcs include/libmySimpleComputer.a $(DIR)/memory.o $(DIR)/registers.o $(DIR)/accumulator_icounter.o $(DIR)/commands.o $(DIR)/output.o

console/pr01: libmySimpleComputer.a console/pr01.o
	@ $(CC) console/pr01.o -Linclude -lmySimpleComputer -o  console/pr01

%.0: %.c
	@ $(CC) $(CFLAGS) $(DIR)/%.c -o $(DIR)/%.o

clean:
	@ rm -f inlcude/libmySimpleComputer.a console/pr01 console/pr01.o $(DIR)/memory.o $(DIR)/registers.o $(DIR)/accumulator_icounter.o $(DIR)/commands.o $(DIR)/output.o 
