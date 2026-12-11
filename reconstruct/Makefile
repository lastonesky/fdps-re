# Faithful reconstruction tree (compile/link verification, not a game).
CC      ?= cc
CFLAGS  ?= -O0 -g -std=gnu11 -Wall -Wextra
# Prefer project venv python (has numpy) for golden image comparison.
PY      := $(if $(wildcard ../.venv/bin/python),../.venv/bin/python,python3)
OBJS    := platform.o stubs.o game_save.o game_battle.o game_inventory.o \
           game_common.o game_resource.o game_units.o game_rle.o game_rle_mapped.o \
           game_rle_tiled.o game_render.o game_font.o game_dialogue.o game_input.o game_title.o \
           game_misc.o game_scenes.o game_event.o game_main.o game_container.o game_cdaudio.o game_teardown.o game_cdinit.o game_cdstatus.o game_map_units.o game_unit_setup.o game_resource_init.o game_palette_ramp.o game_map_load.o game_map_scroll.o game_effect.o game_tile_flags.o game_cod_events.o game_palette_transform.o game_map_draw.o game_map_dispatch.o game_chapter.o game_batch1.o
CHECK_OBJS := platform.o stubs.o game_save.o game_battle.o game_inventory.o \
             game_common.o game_resource.o game_units.o game_rle.o game_rle_mapped.o \
             game_rle_tiled.o game_render.o game_font.o game_dialogue.o game_input.o game_container.o \
             game_cdaudio.o game_teardown.o game_cdinit.o game_cdstatus.o game_map_units.o game_unit_setup.o game_resource_init.o game_palette_ramp.o game_map_load.o game_map_scroll.o game_effect.o game_tile_flags.o game_cod_events.o game_palette_transform.o game_map_draw.o game_map_dispatch.o game_chapter.o game_misc.o game_batch1.o check.o

all: fdps_recon

fdps_recon: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

check: $(CHECK_OBJS)
	$(CC) $(CFLAGS) -o fdps_recon_check $(CHECK_OBJS)
	./fdps_recon_check

fdps_rle_check: platform.o game_rle.o rle_check.o
	$(CC) $(CFLAGS) -o $@ $^

rle-verify: fdps_rle_check
	python3 ../tools/fdps_rle_verify.py

container_check: platform.o stubs.o game_rle.o game_rle_mapped.o game_rle_tiled.o \
                 game_render.o game_container.o container_check.o
	$(CC) $(CFLAGS) -o $@ $^

title_probe: $(filter-out game_main.o,$(OBJS)) title_probe.o
	$(CC) $(CFLAGS) -o $@ $^

container-verify: container_check
	python3 ../tools/fdps_container_verify.py all --cel-pixels 1 --saf-pixels 1 --fon-pixels 8

golden:
	python3 ../tools/fdps_golden.py report

golden-selftest:
	python3 ../tools/fdps_golden.py selftest

title-golden: title_probe
	mkdir -p shots
	./title_probe
	$(PY) ../tools/fdps_shot.py shots/title
	$(PY) ../tools/fdps_golden.py compare --scene title

%.o: %.c fdps_orig.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) check.o container_check.o title_probe.o \
	      fdps_recon fdps_recon_check container_check title_probe

.PHONY: all check rle-verify container-verify golden golden-selftest title-probe title-golden clean
