# sdlxl to-do

## Roadmap (2026-12-30)

- [x] Add `.CAS` cassette support. (Done 2026-12-30: `.CAS` `"FUJI"`/`"data"` chunk reader served via SIO `$60` (`C:`) in `esp32xl/sio.c`, exposed as `Cassette` drive in `sdlxl`.)
- [x] Add copy-protected `.ATX` / `.PRO` disk image support. (Done 2026-12-30: `.ATX` VAPI and `.PRO` APE ProSystem parsers with phantom/duplicate sectors, weak/fuzzy bits, CRC/RNF/deleted-DAM FDC status reporting in `esp32xl/disk.c` + `sio.c`, accepted in `sdlxl`.)
- [x] Add NTSC high-res artifact colouring. (Done 2026-12-30: `xl_artifact_t` Blue/brown and Brown/blue NTSC hires chroma artifacting in `esp32xl/gtia.c`; live `Artifacts` setup choice in `sdlxl`.)
