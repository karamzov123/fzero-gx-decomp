# What a port has to supply

Every C file of the USA build, SDK included, compiles for a host and every module links. The symbols below are the ones no C file
defines there: hardware, firmware memory, the linker, and code that was assembly in the original. A port supplies them, or replaces the
SDK files that use them. The list is measured, not kept by hand:

```sh
python3 tools/consolidate/hostlink.py --undefined   # one copy at a time: it writes build/hostlink/
```

57 symbols on 2026-12-23. The link test uses `-nostdlib`, so the C library's own functions (libm) appear too. This says that the names
resolve, not that the game runs. Run whole, it has only been in the ports that `README.md` lists; what this repository runs itself is under
"What has run on a host".

| Group | Symbols | Used by | What a port does |
|---|---|---|---|
| Hardware registers | `__AIRegs` `__DIRegs` `__DSPRegs` `__DVDRegs` `__EXIRegs` `__MEMRegs` `__PIRegs` `__SIRegs` `__VIRegs` `OSResetPIRegs` | SDK files only (`dolphin/hw_regs.h`) | Replace the SDK file with the platform's own AI, DVD, DSP, EXI, PAD and VI layer. Do not emulate the registers. |
| Graphics FIFO | `GXPortWrite` | The `GX_WRITE_*` macros in `dolphin/gx.h`, which every write to the FIFO goes through | Define `GXPortWrite(bits, size)`: append the low `size` bytes of `bits` to the port's command stream, most significant byte first |
| OS low memory | `__OSActiveThreadQueue` `__OSBusClock` `__OSCoreClock` `__OSCurrentContext` `__OSCurrentThread` `__OSDeviceCode` `__OSFPUContext` `__OSModuleInfoList` `__OSStringTable` `__OSTVMode` `__OSWirelessPadFixMode` `__EXIProbeStartTime` `PADGameChoice` `OSResetRebootFlag` `OS_REBOOT_BOOL` `GameChoice` | SDK files | Ordinary variables: `AT_EXTERN T x AT_ADDRESS(a);` is a plain `extern` on a host, so define each once. `OSResetRebootFlag` and `OS_REBOOT_BOOL` are the same byte. |
| Boot and reset | `BOOT_REGION_START` `BOOT_REGION_END` `OSRebootClearedWord` `OSRebootHotResetCode` | `OS.c`, `OSReboot.c` | Not needed: a port does not reboot into the IPL. |
| Linker symbols | `__ArenaLo` `__ArenaHi` `_stack_addr` `_stack_end` `_ctors` `_dtors` `_rom_copy_info` `_bss_init_info` | `__start.c`, `OS.c`, `OSThread.c`, runtime | The host's loader does this work. Give `OSInit` an arena from the host allocator. |
| Exception vectors | `__DBVECTOR` `__OSDBINTSTART` `__OSDBINTEND` `__OSDBJUMPEND` `__OSEVStart` `__OSEVEnd` `__OSEVSetNumber` `__OSSystemCallVectorStart` `__OSSystemCallVectorEnd` | `OS.c`, `OSSync.c` | Labels inside assembly that is copied to low memory. Not needed. |
| Debugger | `gTRKInterruptVectorTable` `TRKAccessFile` `TRKOpenFile` `TRKCloseFile` `TRKPositionFile` | `src/dol/trk/` | MetroTRK, the devkit debugger. Leave it out. |
| Assembly function | `password_get_console_hash` | `ranking_d.c` | Returns `GQR4 ^ GQR5 ^ GQR6 ^ GQR7` (`src/dol/password_get_console_hash.s`), so its value depends on what the program last wrote to those registers. |
| C library | `sqrtf` `fmaf` | host branches of `msl/math.h` and the fused-multiply helpers | Link libm. |
| Never called | `ADXSTM_GetNumSctIbuf` | `ADXT_GetIbufRemainTime` in `adx_tlk.c`, which the original linker removed | A body that is never reached, or drop the caller. |

Two SDK functions link with any answer, and a wrong one shows up late:

- `DVDGetCurrentDiskID` has to give the game code of the region that is running (`GFZE`, `GFZP` or `GFZJ`, then `8P`). `memcard.c` lists only
  the card files with that code. With another region's code the game's own save still loads, but ghosts, emblems and replays are missing.
- `OSGetTime` counts from 2000-01-01 in local time, as the console's clock does. The dates of card files and the clock in the interviews
  come from it.

## Graphics that does not pass through the write macros

On a host every write to the FIFO calls `GXPortWrite`. `tools/consolidate/hostgx.py` puts a recorder there, runs the GX library and
the drawing code of sprites, glyphs, models and performance bars on synthetic data, and decodes the commands; it draws no picture
from them. A port has to handle these apart:

| Where | What it does |
|---|---|
| `av_disp_call_display_list`, `GXCallDisplayList`, `GXSetArray`, `GXLoadTexObj`, `GXCopyDisp`, `GXCopyTex` | Send an address in the command, 32 bits or fewer: a 64-bit pointer does not survive. Models call lists stored in their files. |
| `render_view_draw`, `GXCopyTex` | Menus draw views of 480 and 512 lines; the console's framebuffer has 528 lines, whatever the video mode. Host builds draw them within `efbHeight` lines (`VIEW_LINES`, `car.c`), so a framebuffer as tall as the picture is enough. |
| `GXBeginDisplayList`, `GXEndDisplayList` | Redirect the FIFO with processor interface registers and read the list's size from them (`avdisp.c`, skinned models) |
| `GXInit.c`, `GXFifo.c`, `GXMisc.c`, `GXPerf.c` | Read and write the command, pixel, memory and processor interface registers at 0xCC000000 to 0xCC003FFF |
| `GXPeekARGB`, `GXPeekZ` (`enemy_ctrl_c.c`, `background_c.c`) | Read the frame buffer through the window at 0xC8000000 |
| Display lists, vertex arrays and textures in files | The graphics processor reads them itself, big-endian: the recorder never sees them |

## Declarations that still differ

`hostlink.py --types` lists the symbols that two files declare with different types; `proto_pairs.py` lists prototypes that are written
once for MWCC and once for other compilers. MWCC decides whether a value is narrowed at the call from the prototype in view, so in the
remaining pairs the caller was compiled with a different prototype from the definition's. The host form of a pair follows the
definition; the MWCC form is evidence about the original headers and must stay until one prototype gives both.

The definition can be the wrong side. A definition's own code does not show in which order integer and floating-point parameters are
declared, because they arrive in different registers; the order in which a caller loads them does. Eight pairs that differed only in that
order (`gxutil_set_fog`, `coli_calc_road_frames`, `coli_find_sect_at_distance`, `spline_eval` and four others) went away on 2026-12-24 when
the definition took the caller's order: every other caller still matched. The same holds for `s32` against `u32`: try the callers' type
on the definition before writing a cast or a pair.

## File formats and byte order

Everything here comes from reading the code. The first words of one file per format on the Japanese disc were compared with it, except
where the note says otherwise. Converters for a 64-bit little-endian host are in `tools/consolidate/`: `hostmodel_convert.py` (`.gma`, `.tpl`) and
`hostconv.py` (courses, `.skl`, `.mta`, `.mal`). Staff ghosts are swapped by the test program. The other formats have no converter.

Except where marked LE, files are big-endian, and the game uses them in place through structs. "Swap" means byte order only. "Rebuild"
means the file has 32-bit slots that the loader turns into pointers, so a 64-bit host needs new records, not swapped ones; a 32-bit
little-endian host needs only the swap. Convert each buffer once: some loaders return the same memory again.

| Format | Loader | Contents | Host work | One place? |
|---|---|---|---|---|
| `.lz` | `som.c`, `sample/_prolog.c` | LE sizes, then LZSS bytes | None | |
| `.arc` | `ARCInitHandle` (`arc.c`); `load_find_in_archives`, `load_extend_archive` (`load.c`) | `ARCHeader`, `ARCEntry`: offsets, no pointers | Swap | No. `load.c` reads the header and entries again from ARAM, and the entry type as a byte where `arc.c` tests a word. |
| `.gma` models | `av_disp_init_model_archive`, `av_disp_init_model` (`avdisp.c`) | `AvModelEntry`, `AvModel`, `AvTexture`, `AvMaterial`, skin data, GX display lists | Rebuild. The code finds the textures behind each `AvModel` with `sizeof`, so the new headers need their 64-bit size. Vertices and display lists stay big-endian for the graphics layer, except in models that the CPU moves (`flags & 0x18`): their vertices, skin sources and index lists are swapped, but not the vertex colour, which the code reads as four bytes | Yes, but `av_load_single_model` enters at the second function |
| `.tpl` textures | `av_load_texture_list*` (`avload.c`); `bitmap_load_common` (`bitmap.c`); `face_load` (`face.c`); colour variants in `rob.c` | Count, 16-byte entries with offsets, GX pixel tiles | Swap the table; the graphics layer decodes the pixels | No: four readers |
| `stage/COLI_COURSE*.lz` | `stcoli_load` (`stcoli.c`) | `CourseFile` and all it points to, nodes nested | Rebuild the whole graph | Yes, after `som_decode_mem` |
| `.skl` skeletons | `skl_init` (`motasglist_b.c`) | Count, then variable-length joints | Swap | Nearly: `rob.c` and `background.c` read the count first |
| `.mta` motions | `offset_table_relocate` (`game_b.c`), from `motasglist*.c` and `rob.c` | Offset table, motions with `u16` and `f32` keys used in place | Rebuild the table, swap the keys | Yes |
| `.mal` motion lists | `motasglist_create` (`motasglist.c`) | `MotaFile`: offsets copied to native structs | Swap | Yes |
| `.ltt` in `lip/*.lip.arc` (seen on the European disc by name only) | `rob_load_talk` (`rob.c`) | Count, words with 3-bit and 29-bit fields | Swap, and the bit-field order is reversed | Yes |
| `.fmi` vehicle setup | `car.c`, `sel_static_disp_d.c` | Raw bytes copied over the start of `Car` and `CarPart` | Swap field by field | No: two copies |
| `game/cardata.lz` | `main_load_car_data` (`_prolog.c`) | LE words, 0xB4 per machine | Byte order is handled. The table lives at the fixed address 0x23800000 through `mmu_map_range`, and `MachineParameterRecord` starts with a pointer | Yes: point `CAR_DATA` (`game/machine_parameters.h`; besides it only the loader knows the address) at the loaded block |
| `game/*.gmo` texts | `bg_win_set_string_table` (`bg_win.c`) | LE offsets, strings | None | |
| `enemy_line/line*.bin` | `enemy_ctrl_init` (`enemy_ctrl.c`) | Bytes | None | |
| `cam/livecam_*.bin` | `live_camera_load_data` (`live_camera.c`) | Three record arrays, no pointers | Swap | Yes |
| `dlg/*_int*.bin` | `interview_load_scripts` (`interview.c`) | 16 `InterviewScript`, last field an offset made a pointer | Rebuild | Yes |
| `emblem/*.bin`, `font/*.bin`, `memcard/*.bin` | `emblem.c`, `font.c`, `memcard.c` | Raw GX pixels, no header | Graphics layer | |
| `snd/normal_se/PACK*` | `SndLoad*` (`sasnd_core.c`) | `SndFileHeader`, `SndBank`: offsets; sequences and waves | Swap by section; the bank is read as long as it is loaded | At load, one step per section |
| `.adx`, `.ahx`, `.sfd` | `src/dol/adx`, `src/dol/ahx`, `movie_module` | Streams | None: read through `byte_order.h` or bytewise | |
| `movie/*.txt` | `movie.c` | Text | None | |
| `*_ghost/*`, card file 2 | `ghost_decode_file` (`ghost.c`) | `GhostHeader`, 1000 `GhostRec`, no pointers | Swap, and back when saving | Yes, each way |
| Replay, card file 5 | `replay.c` | Bit stream written byte by byte | None | |
| `operation/op_fzc_*.bin` (not on the Japanese or European disc) | `operation_menu_init` (`title/operation.c`) | Memory images of `CarBody`, `CarProgress`, 4 `TrackQuery`, `CurveCache` | Leave out, or rebuild field by field. Without the files `operation_watch_main` copies from NULL. | Yes |

Memory card files (`memcard.c`): the checksum is a CRC over the file's bytes, so convert after the check on loading and before the
checksum on saving. The game save is `SaveData` (`game/save_data.h`); `game_progress_unscramble` works on bytes but takes its seed
from the word at 0x60, so read that word as big-endian there and swap `GameProgress` after it; the reverse holds in `game_progress_scramble`. The garage file holds `MachineRecord`s
(`game/machine_record.h`). Neither has pointers. The game's own cards stay readable only if a port keeps the big-endian file.

Steering wheels: `LGOpen` (`lg.c`) hands out a pointer as a `u32`, and `ranking.c` keeps it in a 32-bit field. A port should replace
this library and the `force_effect_*` functions together.

## What has run on a host

`python3 tools/consolidate/hostrun.py` compiles pieces of the game with gcc and sanitizers for 64-bit little-endian Linux and calls them
from a test program. Nothing has run on another system. Some areas need the Japanese disc image and ffmpeg.
It fails on a sanitizer report that `hostrun.py` does not list, and on a known fault that shows itself differently or not at all.
`hostmodel.py` and `hostgx.py` in the same folder do this for the two graphics rows.

| Piece | Compared with | Result |
|---|---|---|
| Math, matrix, quaternion and spline code | The host's math library | Right, except the faults listed below |
| `sprintf`, `sscanf` for integers and words | The host's C library | Right; `%a` cuts digits where glibc rounds |
| LZ, file loader, queue into auxiliary memory | `tools/avlz.py`, disc files through a stand-in disc | Same bytes |
| Archive lookup (`arc.c`) | An archive built in host byte order | Right; a disc archive is refused, as the table above says |
| THP bit reader, inverse DCT, colour rows | Reference formulas | Right |
| ADX and AHX decoders | ffmpeg, one retail file each | Right within rounding |
| MPEG-1 decoder, movie frame to texture | ffmpeg on one retail movie, the GX tile layout | Right within rounding |
| Replay record, pack, read and play back | What was recorded | Right |
| Card checksum, ghost positions, staff ghosts | Known values, the ghosts' own goal times | Right, except the packing of 0 |
| Collision helpers | Numeric references | Right |
| Courses: `stcoli_load`, segment lookup, sweeps against road, walls and ground, enemy lines | The original files, and what must hold for any course | Right, except the search of the nearest segment, listed below |
| Skeletons, motions, motion lists | Poses worked out from the original files | Right, except the short motions listed below |
| Models and textures (`hostmodel.py`): load, skin, walk with the drawing code | The original files of every disc image present | Right, except the mip level listed below |
| GX library, sprites, glyphs, models, performance bars (`hostgx.py`) | A recorder behind `GXPortWrite`: registers and vertices | Right, except the faults listed below; no picture was made |

These programs never run start-up, the main loop, any game mode, a renderer behind the graphics commands, the drawing code outside those rows,
splitting `.sfd` files, the sound driver, memory card access, pad input. Those have run in the ports only.

## Faults of the original game that a port has to guard

These are in the retail code, so the matching source keeps them. The GameCube survives them; another machine may crash or hang.
The source already handles some for a host build, and they are not in the table: locals that are read before they are set (`HOST_INIT` in
`must_match.h`), negative distances that the console converts to an unsigned 0 (`CLAMPED_U32`, same header),
`memcard_draw`'s read of a third card slot (`SLOT_OVERWRITES`), the seventh step of two window loops, and the address of a
local that `sample_lz_decode_impl` returns. Added on 2026-12-25, most of them after comparing the source with the fault classes that the Switch
port documents: the size of the drawing-node buffer (`_prolog.c`), texels that the CPU writes (`sel_b.c`, `memcard.c`), setup files shorter
than their copy (`archive_copy_file`), staff times for cup 0 (`ghost.c`), machine number 50 (`car_get_file_name`), 16 vertices copied from shorter
arrays (`avline.c`), two locals read as one array (`phys.c`), the fixed address of the reset area (`reset.c`), a full accessory pool, a release count of 0 and
17 sequences at once (`sasnd`), and sound slots without a car, whose number 0xFF indexed tables of 30 (`sound.c`). Added on 2026-12-27 after a
player's report: a portrait of the race order that stayed wrong when its place changed in the frame after an update (`face.c`), and one that crashed
the end of a cup: `OSResizeAlloc` takes a `Cell` to be as long as the header before a block, which is so only with 32-bit pointers (`heap.c`).
Four more only show with changed game files: a course with fewer segments than the table of joins expects (`stcoli.c`), a model that names a
texture its list doesn't have (`avsupport.c`), colours of a
car that are larger than the ones they replace (`car.c`), and a car whose position is not a number, which the console draws at entry 0 (`ord_tbl.c`).
Added on 2026-12-28, credited to the PS3 (`TheMrIron2/fzgx-ps3`) and Switch (`Thaolia/FZeroGX-nx`) ports: stopping an ADX stream under `ADXCRS_Lock` so title music is not lost after a movie (`adx_tlk.c`), zeroing host game heap allocations (`heap.c`) and clamping/zeroing `avline_add_buffered` (`avline.c`) for online determinism, true-aspect rotating menu machines (`car.c`), and first-boot logo duration (`title.c`).

Not in the table because no single function has the fault:

- **Values kept between loads of a module.** A module's data is fresh each time the console loads it. A port that links the modules
  in has to restore `.data` and clear `.bss` before each `_prolog`.
- **Memory budgets.** Heap sizes are those of a 24 MB machine. Structs with pointers are larger on 64 bits, so give the heaps more room.
- **Fused multiply-add.** PowerPC fuses many products and sums. Replays and ghosts repeat inputs, so a port that wants them to stay in step has
  to build with `fmaf` where the original fuses.
- **Memory that the graphics chip reads.** Textures that the CPU fills are in the chip's big-endian order on every machine. Vertices of
  models that the CPU moves (`accessory.c`, `bg_san.c`, `cloth.c`) are ordinary floats in the host's order: the graphics layer has to know which is which.
- **Records with unset members.** Some local records are copied whole after only part of them was set. Nothing reads the rest, but two
  machines that compare memory byte for byte will differ.
- **Address 0.** On the console, reading through NULL gives the first bytes of memory instead of a crash.

| Function | Fault | What a port does |
|---|---|---|
| `car_load_data` (`car.c`) | Uses `texture` when no texture file was found; a host build starts it at NULL | Test it |
| `av_disp_draw_model_translucent` (`avdisp.c`) | On a skinned model it draws the opaque materials' strips with the translucent materials. No shipped model on the discs looked at has both kinds and is skinned | Step over the opaque materials' strips first |
| `av_disp_draw_effective_material` (`avdisp.c`) | When the draw callback skips a material, the next one draws the skipped one's strips. No callback the game installs skips a material of a skinned model | Advance `list` on that path too |
| `av_material_setup` (`avmaterial.c`) | With both a multiply and an add colour, a material that has exactly one stage more than the one before it loses the multiply colour: the add branch notes its stage in `multiplyStage` | Note it in `addStage` |
| `av_material_append_texture_layers` (`avmaterial.c`) | A layer without a texture object also drops the layers after it | Advance `index` and `source` on that path |
| `gxutil_set_fog` (`gxutil.c`) | Set while fog is off, it turns fog on, and `gxutil_set_fog_enable(0)` and `gxutil_set_material_fog_enable(0)` then do nothing | Note the fog kind in `fog_reg` |
| `gxutil_get_vertex_size` (`gxutil.c`) | Counts 4 bytes for the fourth texture coordinate of vertex format 1, which has 8; the game asks only for format 0 | Correct the size table |
| `TEXSprPut_Sub` (`font.c`) | Colour plus added colour wraps above 255; `sprite_draw_quad` limits it. The console's picture shows the wrap (a new record name reaches it) | Optional: limit it to 255, which changes that picture |
| `ghost_store_selected`, `ghost_disp_decode_selected`, `ghost_decode_file`, `ghost_read_selected` (`ghost.c`) | Use `frame_num`, `car` and the part numbers of a ghost file untested, and print `name` as a string | When a ghost is loaded, reject `frame_num` of 0 or above `GHOST_MAX_FRAMES` and unknown cars or parts, and terminate `name` |
| `ahx_synth.c` | Relies on float to integer conversion saturating | Clamp before converting |
| `spline_init` (`spline.c`) | Reads past its arrays when it gets two keys | Handle fewer than three keys apart |
| `mathutil_quat_from_two_vecs` (`mathutil_quat.c`) | Exactly opposite vectors give a wrong rotation, because the axis is not perpendicular to them | Take any perpendicular axis |
| `ghost_pack_float` (`ghost.c`) | Handles sizes from 2^-15 to below 65536. Outside that the 5-bit exponent wraps: the value comes back wrong, and for 0 and many others the result is wider than the 21 bits that `ghost_pack_pos` gives it and changes the neighbouring coordinate | Clamp the exponent |
| `ReplayInfoEncode` (`replay.c`) | `done` has 4 entries but is read for every racer, and set to 1 when a racer with its byte at 0 finishes as leader or with a controller. Racers 4 to 27 use the bytes of `active`, `controller_kinds` and `wheel_steering`, 28 and 29 those of `buffer`. On the GameCube byte 28 is the top of the address and never 0, so racer 28 is only skipped; byte 29 depends on the address. On a little-endian machine racers 28 and 29 can overwrite the low bytes of `buffer` | Use `done` for the first four racers only |
| `av_load_init_tex_obj` (`avload.c`) | Limits the last mip level to the number of levels, not to one less, so a texture with a single level is given a second one; only CMPR and I4 textures subtract one. One layer of one character model is affected | After the format switch, limit it to `maxLod - 1` |
| `av_disp_calc_vtx_num` (`avdisp.c`) | For models that the CPU moves it takes the skin header for the first material, and for each of them it multiplies the size of a vertex by the length of the index list. Only debug displays use the count | Start behind the header and count the vertices of the strips |
| `coli_find_nearest_sect` (`coli.c`) | On a stretch with branches it counts from branch 1 but starts at the record of the middle line, so the last branch is never looked at and a point on it can get a distant segment | Optional, because it changes the segment that an airborne car gets, and so the play: look at every record, 0 to `checkpoint_count - 1`. Starting at the record of branch 1 is worse: the middle line is then left out |
| `skl_aim_joint_at` (`motasglist_b.c`) | Measures the direction from the third column of the joint's matrix, its z axis, instead of its position; near the origin the aim is off by a few degrees, farther out it is wrong. `rob.c` calls it only with bit 0x10000000 of the rob's flags, which no code sets | Take the position |
| `skl_set_motion` (`motasglist_b.c`) | Seven motions on the Japanese disc hold fewer joints than they say: four are only a header, and `goroh_face.mta` has three with some of the joints (0, 1 and 7; the game falls back to 0). The names or the next motion behind them are read as tracks | The file does not give the real count: stop at the offset of what follows, and give the remaining joints no tracks |
