# Faithful reconstruction tree (compile/link verification, not a game).
CC      ?= cc
CFLAGS  ?= -O0 -g -std=gnu11 -Wall -Wextra -pthread
LDFLAGS ?= -pthread
# Prefer project venv python (has numpy) for golden image comparison.
PY      := $(if $(wildcard ../.venv/bin/python),../.venv/bin/python,python3)
OBJS    := platform.o stubs.o game_save.o game_battle.o game_inventory.o \
           game_common.o game_resource.o game_units.o game_rle.o game_rle_mapped.o \
           game_rle_tiled.o game_render.o game_font.o game_dialogue.o game_audio.o game_event_ui.o game_chapter_opcodes.o game_vm_helpers.o game_input.o game_title.o \
           game_misc.o game_scenes.o game_field_loop.o game_event.o game_event_conditions.o game_interaction.o game_main.o game_container.o game_cdaudio.o game_teardown.o game_cdinit.o game_cdstatus.o game_map_units.o game_unit_setup.o game_resource_init.o game_palette_ramp.o game_map_load.o game_map_scroll.o game_effect.o game_tile_flags.o game_cod_events.o game_palette_transform.o game_map_draw.o game_map_dispatch.o game_chapter.o game_batch1.o game_batch2.o game_batch3.o game_batch4.o game_chapter_vm.o game_load.o main_entry.o
CHECK_OBJS := platform.o stubs.o game_save.o game_battle.o game_inventory.o \
             game_common.o game_resource.o game_units.o game_rle.o game_rle_mapped.o \
             game_rle_tiled.o game_render.o game_font.o game_dialogue.o game_audio.o game_event_ui.o game_chapter_opcodes.o game_vm_helpers.o game_chapter_vm.o game_event.o game_event_conditions.o game_input.o game_scenes.o game_container.o \
             game_cdaudio.o game_teardown.o game_cdinit.o game_cdstatus.o game_map_units.o game_unit_setup.o game_resource_init.o game_palette_ramp.o game_map_load.o game_map_scroll.o game_effect.o game_tile_flags.o game_cod_events.o game_palette_transform.o game_map_draw.o game_map_dispatch.o game_chapter.o game_field_loop.o game_misc.o game_interaction.o game_batch1.o game_batch2.o game_batch3.o game_batch4.o game_load.o check.o

all: fdps_recon

# Scene replay harness (drives reconstructed functions, exports framebuffer)
HARNESS_OBJS := $(filter-out check.o title_probe.o main.o,$(CHECK_OBJS))
scene_harness: $(HARNESS_OBJS) scene_harness.o
	$(CC) $(CFLAGS) -o $@ $(HARNESS_OBJS) scene_harness.o -lm

fdps_recon: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS) -lm

check: $(CHECK_OBJS)
	$(CC) $(CFLAGS) -o fdps_recon_check $(CHECK_OBJS) -lm
	./fdps_recon_check

fdps_rle_check: platform.o game_rle.o rle_check.o
	$(CC) $(CFLAGS) -o $@ $^ -lm

rle-verify: fdps_rle_check
	python3 ../tools/fdps_rle_verify.py

container_check: platform.o stubs.o game_rle.o game_rle_mapped.o game_rle_tiled.o \
                 game_render.o game_container.o container_check.o
	$(CC) $(CFLAGS) -o $@ $^ -lm

title_probe: $(filter-out game_main.o main_entry.o,$(OBJS)) title_probe.o
	$(CC) $(CFLAGS) -o $@ $^ -lm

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

# Scene replay harness: drive reconstructed functions + runtime ticker.
harness-golden: scene_harness
	mkdir -p shots
	FDPS_GAME_DIR=../FDPS ./scene_harness title
	$(PY) ../tools/fdps_shot.py shots/title
	$(PY) ../tools/fdps_golden.py compare --scene title

# Field scene replay: scene 32 / camera (48,120) is a 95.8% pixel match to the
# golden field_spawn. Reports the remaining diff (one NPC sprite); not part of
# `verify` because it is not yet byte-exact.
field-golden: scene_harness
	mkdir -p shots
	FDPS_GAME_DIR=../FDPS ./scene_harness field_spawn
	$(PY) ../tools/fdps_shot.py shots/field_spawn
	-$(PY) ../tools/fdps_golden.py compare --scene field_spawn  # reports diff; not a gate yet

%.o: %.c fdps_orig.h
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(OBJS) check.o container_check.o title_probe.o \
	      fdps_recon fdps_recon_check container_check title_probe

.PHONY: all check rle-verify container-verify golden golden-selftest title-probe title-golden harness-golden field-golden scene_harness clean
