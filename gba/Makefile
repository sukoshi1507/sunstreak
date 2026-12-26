# make assets  re-exports art and music from the browser game;  make  builds sunstreak.gba
CC ?= arm-none-eabi-gcc
ifeq ($(origin CC),default)
CC := $(firstword $(wildcard $(HOME)/.local/share/mise/installs/gcc-arm-none-eabi/*/bin/arm-none-eabi-gcc) arm-none-eabi-gcc)
endif
F = $(D) -Isrc -mcpu=arm7tdmi -mthumb -mthumb-interwork -O2 -fno-strict-aliasing -ffreestanding -fno-common -Wall -Wno-misleading-indentation -Wno-unused-variable -fno-tree-loop-distribute-patterns -fno-builtin
sunstreak.gba: build/game.elf
	python3 tools/fix.py build/game.bin $@
build/game.elf: src/crt0.s src/fast.c src/main.c src/engine.h src/gba.h src/gba.ld src/tour.h src/slide.h src/hydro.h src/tour-ui.h build/tour-art.h build/data.o
	$(CC) $(F) -c src/main.c -o build/main.o
	$(CC) $(F) -O3 -c src/fast.c -o build/fast.o
	$(CC) -mcpu=arm7tdmi -c src/crt0.s -o build/crt0.o
	$(CC) -mcpu=arm7tdmi -mthumb -mthumb-interwork -nostdlib -nostartfiles -Wl,-T,src/gba.ld -Wl,-Map,build/game.map build/crt0.o build/main.o build/fast.o build/data.o -lgcc -o $@
	$(patsubst %gcc,%nm,$(CC)) $@ > build/game.sym
	$(patsubst %gcc,%objcopy,$(CC)) -O binary $@ build/game.bin
build/data.o: build/data.s
	$(CC) -mcpu=arm7tdmi -c build/data.s -o $@
assets:
	mkdir -p build
	node ../build.mjs
	tools/audio.sh
	sh tools/export.sh
	node tools/pack.mjs

build/tour-art.h: tools/tour-art.mjs
	mkdir -p build
	node tools/tour-art.mjs
