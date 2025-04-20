CC = gcc
CFLAGS = -Wall -I$(CURDIR)/include

DIR_SC      = mySimpleComputer
DIR_MT      = myTerm
DIR_BC      = myBigChars
DIR_RK      = myReadkey
DIR_CONSOLE = console

# Исходники и объекты
SRC_SC      = $(wildcard $(DIR_SC)/*.c)
OBJ_SC      = $(SRC_SC:.c=.o)

SRC_MT      = $(wildcard $(DIR_MT)/*.c)
OBJ_MT      = $(SRC_MT:.c=.o)

SRC_BC      = $(wildcard $(DIR_BC)/*.c)
OBJ_BC      = $(SRC_BC:.c=.o)

SRC_RK      = $(wildcard $(DIR_RK)/*.c)
OBJ_RK      = $(SRC_RK:.c=.o)

# Теперь собираем все .c в console/, включая pr01.c и font.c
SRC_CONSOLE = $(wildcard $(DIR_CONSOLE)/*.c)
OBJ_CONSOLE = $(SRC_CONSOLE:.c=.o)

all: console/pr01

run: console/pr01
	@./console/pr01

# Сборка статических библиотек
libmySimpleComputer.a: $(OBJ_SC)
	@ar rcs include/libmySimpleComputer.a $^

libmyTerm.a: $(OBJ_MT)
	@ar rcs include/libmyTerm.a $^

libmyBigChars.a: $(OBJ_BC)
	@ar rcs include/libmyBigChars.a $^

libmyReadkey.a: $(OBJ_RK)
	@ar rcs include/libmyReadkey.a $^

# Подключаем библиотеки и все объекты console/*.o
console/pr01: libmySimpleComputer.a libmyTerm.a libmyBigChars.a libmyReadkey.a $(OBJ_CONSOLE)
	@$(CC) $(OBJ_CONSOLE) \
	    -Linclude -lmySimpleComputer -lmyTerm -lmyBigChars -lmyReadkey \
	    -o console/pr01

# Правила компиляции для каждого модуля
$(DIR_SC)/%.o: $(DIR_SC)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(DIR_MT)/%.o: $(DIR_MT)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(DIR_BC)/%.o: $(DIR_BC)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(DIR_RK)/%.o: $(DIR_RK)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

$(DIR_CONSOLE)/%.o: $(DIR_CONSOLE)/%.c
	@$(CC) $(CFLAGS) -c $< -o $@

clean:
	@rm -f include/libmySimpleComputer.a \
	          include/libmyTerm.a \
	          include/libmyBigChars.a \
	          include/libmyReadkey.a \
	          console/pr01 \
	          $(OBJ_SC) $(OBJ_MT) $(OBJ_BC) $(OBJ_RK) $(OBJ_CONSOLE)
