LIBS=-lm  #-lSDL2
CC=gcc
LD=gcc
BIN = exe
SRCS=$(wildcard src/*.c)
SRC_FILES:= $(filter-out src/liste_mot.c, $(SRC_FILES))
OBJS = $(SRCS:src/%.c=object/%.o)
CFLAGS = -W -Wall -Wno-implicit-fallthrough -Wunused-result -O3 #-Werror

all: $(BIN)
	doxygen Doxyfile

$(BIN): $(OBJS)
	$(CC) -o $@ main.c $(OBJS) -g $(LIBS) `pkg-config sdl2 --libs`
#`pkg-config sdl2 --libs` 

object/%.o: src/%.c
	$(CC) -o $@ -c $< $(CFLAGS) $(LIBS) `pkg-config sdl2 --cflags`
#`pkg-config sdl2 --cflags` 

test: $(OBJS)
	$(CC) -o $@ tests/tests.c $(OBJS) -g $(LIBS) `pkg-config sdl2 --libs`
#`pkg-config sdl2 --libs` 

docs: 
	doxygen Doxyfile

clean_docs:
	rm -r -f doc/*

clean:
	rm -f exe *.o object/*.o *.out tests/test

clean_data:
	rm -f data/*

clean_all:
	rm -f $(BIN) *.o object/*.o *.out data/* doc/*

# CFLAGS= -g -Wall -Werror
# liste_mot.o: 
# 	gcc -c src/liste_mot.c -o object/liste_mot.o $(CFLAGS)

# parse_cmd.o:
# 	gcc -c src/parse_cmd.c -o object/parse_cmd.o $(CFLAGS)

# arbre.o: 
# 	gcc -c src/arbre.c -o object/arbre.o $(CFLAGS)

# parse_files.o: 
# 	gcc -c src/parse_files.c -o object/parse_files.o $(CFLAGS)

# exe: parse_cmd.o liste_mot.o arbre.o parse_files.o
# 	gcc object/parse_cmd.o object/liste_mot.o object/arbre.o object/parse_files.o main.c -o exe $(CFLAGS)


