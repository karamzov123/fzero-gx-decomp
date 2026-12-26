# File formats

What the reconstructed code shows about the files on the disc. Offsets are in bytes, numbers big-endian unless marked LE. The structs named here
are the reference; which loader reads a file, and what a little-endian or 64-bit machine has to do with it, is in
[PLATFORM_BOUNDARY.md](PLATFORM_BOUNDARY.md#file-formats-and-byte-order).

An "offset" becomes a pointer when the file is loaded, so the structs show a pointer where the file has 32 bits.

## `.lz`

LE. `u32` packed size, `u32` unpacked size, then LZSS data. Unpack with `tools/avlz.py`. `som.c` has the original.

## `.arc`: a folder in one file

`ARCHeader` and `ARCEntry` in `include/dolphin/arc.h`.

| Offset | Type | Meaning |
|---|---|---|
| 0x00 | u32 | 0x55AA382D |
| 0x04 | u32 | offset of the entry table |
| 0x08 | u32 | size of the entry table with its names |
| 0x0C | u32 | offset of the first file |

Each entry has 12 bytes: `u8` 1 for a folder and 0 for a file, 24-bit offset of the name; position of the file, or the parent folder; length of the
file, or the first entry after the folder. The names follow the last entry.

## `.gma`: models

`AvModelEntry`, `AvModel`, `AvTexture` in `include/dol/av_model*.h`, materials in `include/dol/av_material.h`.

A list of named models. Each model starts with `GCMF` and has 0x40 bytes:

| Offset | Type | Meaning |
|---|---|---|
| 0x00 | u32 | `GCMF` |
| 0x04 | u32 | flags: 4 has a matrix for each piece, 8 and 0x10 its vertices are moved by the CPU |
| 0x08 | f32 x 4 | centre and radius of the bounding sphere |
| 0x18 | u16 x 3 | number of texture layers, opaque materials, translucent materials |
| 0x1E | u8 | number of matrices |
| 0x20 | u32 | size of the header with its layers and matrices: the materials start here |
| 0x28 | u8 x 8 | matrix indices |

The texture layers follow (0x20 bytes each: flags, index into the `.tpl`, mip bias, anisotropy), then the matrices, then the
materials, each with its GX display lists. Models that the CPU moves have an `AvSkinList` first.

`.gma` files name their models, and those names are the source of the model constants in the code (`tools/consolidate/model_names.py`).

## `.tpl`: textures

`AvTextureFile` in `include/dol/av_model_archive.h`. This is the studio's own format, not the SDK's `.tpl`.

`s32` count, then 16 bytes for each texture: `u32` GX format and flags, `u32` offset of the image from the start of the file, `u16` width,
`u16` height, `u16` mip levels, `u16` unused. The images are GX tiles.

## `stage/COLI_COURSE*.lz`: courses

`CourseFile` in `include/game/course_data.h`, 0xD8 bytes, and everything it points to. The main parts:

| Offset | Field | Meaning |
|---|---|---|
| 0x08, 0x0C | `segments` | the road, segment by segment, with branches |
| 0x18, 0x1C | `cells` | walls and ground outside the road, by moving part |
| 0x48 to 0x54 | `objects` | placed models, first the plain ones, then the solid ones, then triggers |
| 0x7D | `is_open` | 1 for a stretch that does not lead back to its start |
| 0x80, 0x84 | `fog_curves`, `fog_type` | fog over time |
| 0x90 | `length` | length of a lap |
| 0x94 to 0xA0 | volumes | where effects and triggers act |
| 0xA4, 0xAC | `spawns`, `gates` | |
| 0xBC to 0xD4 | `segment_grid` | which segments are near a point, on a grid |

Fields named `relocated_ptr_*` are offsets that no code of the game follows.

## Motion: `.skl`, `.mta`, `.mal`

`include/game/skeleton.h` and `include/rel/main_rel/motasglist_api.h`.

- `.skl`: a count and then one record of variable length for each joint: name, parent, bone, rest rotation.
- `.mta`: a table of offsets, then motions: for every joint the key counts of its tracks and the keys.
- `.mal`: `MotaFile`, which says which motion follows which, for how long, and how they blend.

## Sound

- `.adx`, `.ahx`: CRI's streams for music and speech; ffmpeg reads them.
- `snd/normal_se/PACK*`: `SndFileHeader` (`include/dol/sasnd.h`), then sections: bank (`SndBank`, `include/sasnd/sasnd.h`), sequences, waves. The European bank
  has a header 0x40 bytes longer.

## Movies

`.sfd`: MPEG-1 video with ADX sound in an MPEG program stream; ffmpeg reads it.

## Memory card

- Game save: `SaveData` (`include/game/save_data.h`). The progress part is scrambled: `game_progress_scramble` in `spline_d.c`.
- Garage: `MachineRecord` (`include/game/machine_record.h`), with four emblems of 64 x 64 pixels.
- Ghost: `GhostHeader` and 1000 position records (`include/game/main_rel/ghost_types.h`).
- Replay: a bit stream, written by the `Encode` functions of `replay.c`.

Each has a CRC over its bytes (`memcard.c`).

## Small tables

| File | Contents |
|---|---|
| `game/cardata.lz` | LE words, 0xB4 bytes for each machine and part: `include/game/machine_parameters.h` |
| `game/*.gmo` | LE offsets and texts |
| `cam/livecam_*.bin` | camera paths: `include/rel/main_rel/live_camera.h` |
| `dlg/*_int*.bin` | 16 `InterviewScript` (`include/game/interview_script.h`) |
| `emblem/*.bin`, `font/*.bin`, `memcard/*.bin` | GX pixels without a header |
