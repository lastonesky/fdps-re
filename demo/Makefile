# demo/Makefile - faithful FDPS title-menu demo with the FD2-proven sokol backend
#   make -C demo          -> demo/fdps_demo (copy into <GAME_DIR> to run)
#   make -C demo clean
CC      ?= cc
GAME_DIR ?= ../FDPS
CFLAGS  ?= -O2 -std=gnu11 -Wall -Wextra -DSOKOL_GLCORE
CPPFLAGS ?= -I. -I../vendor_sokol -I../reconstruct
LDLIBS  := -lX11 -lXi -lXcursor -lGL -lasound -ldl -lm -lpthread

RECON := ../reconstruct
# Reuse the exact reconstructed object set that renders the golden-verified
# title: everything from reconstruct/ except game_main.o (which has its own
# main and pulls in CD/stub chains irrelevant to the title demo).
RECON_SRCS := $(notdir $(wildcard $(RECON)/game_*.c)) $(notdir $(wildcard $(RECON)/platform.c)) $(notdir $(wildcard $(RECON)/stubs.c))
RECON_OBJS := $(addprefix $(RECON)/, $(filter-out game_main.o,$(RECON_SRCS:.c=.o)))

DEMO := host_args.c sokol_impl.c render_sokol.c fdps_demo.c

all: fdps_demo

fdps_demo: $(DEMO) $(RECON_OBJS)
	$(MAKE) -C $(RECON)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $(DEMO) $(RECON_OBJS) $(LDLIBS)

run: fdps_demo
	./fdps_demo

# Copy into <GAME_DIR> (default: <REPO>/FDPS) so it can be run there.
install: fdps_demo
	cp fdps_demo $(GAME_DIR)/fdps_demo

# Real front end: runs the reconstructed main() loop, not a hand-arranged demo.
PLAY_SRC := host_args.c sokol_impl.c render_sokol.c fdps_play.c

play: fdps_play

fdps_play: $(PLAY_SRC) $(RECON_OBJS) $(RECON)/game_main.o
	$(MAKE) -C $(RECON)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $(PLAY_SRC) $(RECON_OBJS) $(RECON)/game_main.o $(LDLIBS) -lpthread

install-play: fdps_play
	cp fdps_play $(GAME_DIR)/fdps_re

clean:
	rm -f fdps_demo fdps_play

.PHONY: all run install play install-play clean
