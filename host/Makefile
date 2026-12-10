# host/Makefile - 最小 FDPS C+Sokol host
#   make -C host          # 编译 fdpshost
#   make -C host clean
CC      ?= cc
CFLAGS  ?= -O2 -std=gnu11 -Wall -Wextra -DSOKOL_GLCORE
CPPFLAGS ?= -I. -Ivendor/sokol
LDFLAGS ?=
LDLIBS  := -lX11 -lXi -lXcursor -lGL -lasound -ldl -lm -lpthread

SRC := sokol_impl.c sokol_main.c fdps_res.c fdps_battle.c fdps_game.c

all: fdpshost

fdpshost: $(SRC)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $(SRC) $(LDFLAGS) $(LDLIBS) -lz

headless: fdps_res.c fdps_battle.c fdps_game.c fdps_headless.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -o fdps_headless fdps_res.c fdps_battle.c fdps_game.c fdps_headless.c -lm -lz

clean:
	rm -f fdpshost fdps_headless

.PHONY: all headless clean
