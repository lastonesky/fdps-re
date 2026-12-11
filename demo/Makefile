# demo/Makefile - faithful FDPS title-menu demo with the FD2-proven sokol backend
#   make -C demo          -> demo/fdps_demo (copy into <GAME_DIR> to run)
#   make -C demo clean
CC      ?= cc
GAME_DIR ?= ..
CFLAGS  ?= -O2 -std=gnu11 -Wall -Wextra -DSOKOL_GLCORE
CPPFLAGS ?= -I. -I../vendor_sokol -I../reconstruct
LDLIBS  := -lX11 -lXi -lXcursor -lGL -lasound -ldl -lm -lpthread

RECON := ../reconstruct
# Reuse the exact reconstructed objects that render the golden-verified title.
# Use the full reconstructed object set except game_main (which has its own
# main and pulls in CD/stub chains irrelevant to the title demo).
RECON_OBJS := $(addprefix $(RECON)/,platform.o stubs.o game_save.o game_battle.o \
              game_inventory.o game_common.o game_resource.o game_units.o \
              game_rle.o game_rle_mapped.o game_rle_tiled.o game_render.o \
              game_font.o game_dialogue.o game_input.o game_title.o game_misc.o \
              game_scenes.o game_event.o game_container.o game_cdaudio.o \
              game_teardown.o game_cdinit.o game_cdstatus.o game_map_units.o \
              game_unit_setup.o game_resource_init.o game_palette_ramp.o)

DEMO := host_args.c sokol_impl.c render_sokol.c fdps_demo.c

all: fdps_demo

fdps_demo: $(DEMO)
	$(MAKE) -C $(RECON)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o $@ $(DEMO) $(RECON_OBJS) $(LDLIBS)

run: fdps_demo
	./fdps_demo

# Copy into <GAME_DIR> (default: parent directory) so it can be run there.
install: fdps_demo
	cp fdps_demo $(GAME_DIR)/fdps_demo

clean:
	rm -f fdps_demo

.PHONY: all run clean
