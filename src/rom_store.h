#pragma once

#include <stdbool.h>
#include <stdint.h>

/*
 * The Atari ROMs: files in the machine's roms/ folder (emu_rom_read()), named as on the boards.
 */
typedef enum {
    ROM_OS,                     /* atarixl.rom: XL/XE OS, 16 KB */
    ROM_BASIC,                  /* ataribas.rom: Atari BASIC, 8 KB */
    ROM_COUNT
} rom_id_t;

const char *rom_store_name(rom_id_t id);    /* "atarixl.rom" */
uint32_t rom_store_size(rom_id_t id);

/* The whole ROM into buf; false if there's none */
bool rom_store_load(rom_id_t id, uint8_t *buf);

/* The ROM was read from a file in the data folder (the boards: from the SD
 * card, not the flash; on the Pi every ROM is a file)
 */
bool rom_store_from_sd(rom_id_t id);
