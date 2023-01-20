LIBS=-lm  #-lSDL2
CC=gcc
LD=gcc
SRCS=$(wildcard ../src/*.c)
SRC_FILES:= $(filter-out ../src/liste_mot.c, $(SRC_FILES))
OBJS = $(SRCS:../src/%.c=../object/%.o)
CFLAGS = -W -Wall -Wno-implicit-fallthrough -Wunused-result -O3 #-Werror


test: $(OBJS)
	$(CC) -o $@ tests.c $(OBJS) -g $(LIBS) `pkg-config sdl2 --libs`
#`pkg-config sdl2 --libs` 

../object/%.o: ../src/%.c
	$(CC) -o $@ -c $< $(CFLAGS) $(LIBS) `pkg-config sdl2 --cflags`
#`pkg-config sdl2 --cflags` 

clean:
	rm test ../object/*.o
