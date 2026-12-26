# How the game is put together

A guide for reading the source. Names of files come from strings in the game where it has them; other files are named after what they hold, or
after a neighbour with a letter added (`car_test_b.c`), so a name is a hint and not a promise.

## From power-on to the first screen

1. `src/dol/__start.c` runs the C runtime and calls `main` in `src/dol/av/game_main.c`.
2. `game_main_init` starts the SDK (OS, disc, video, pads), the engine's memory and graphics (`av_system_*`), the disc error screen and
   the start picture.
3. `game_main_run_sample_rel` loads `fze.sample.rel`, a small module at a random distance from the end of memory. It returns the
   entry point of the main module, which it decrypts and unpacks from `enemy_line/line__.bin` (`src/rel/sample/_prolog.c`).
4. `_prolog` in `src/rel/main_rel/_prolog.c` sets up every system of the game, then stays in the main loop and never returns.

Fault screens are set up on the way: `disc_error_*` for the disc, `prog.c` for the progressive-scan question, `reset.c` for the reset button.

## One frame

The loop at the end of `_prolog` does this, in order:

| Step | Function |
|---|---|
| start the frame, clear the drawing lists | `av_frame_begin`, `sprite_clear_buffer`, `ord_tbl_reset` |
| check disc, pads, memory card, reset button | `disc_error_check`, `pad_update`, `memcard_update`, `reset_exec` |
| continue loading in the background | `load_update` |
| run and draw the current mode | `mode_update` |
| draw what was queued by depth | `DrawOrdSys` (`ord_tbl.c`) |
| sound | `sound_system_update` |
| screen effects, 2D, show the picture | `screen_effect_*`, `sprite_*`, `av_frame_*` |

## Modes and modules

`mode.c` holds two tables: `mode_table` (18 modes) and `submode_table` (about 200 submodes). `mode_next` and `mode_next_submode` ask for a
change. Each entry has functions to start, run, draw and end it. The race is part of the main module; most other modes are modules
that `rel_loader.c` loads from `fze.<name>.rel` when the mode starts and drops when it ends. A module fills `rel_loader_mode_main` and the other
function pointers from its own `_prolog`.

| Module (`src/rel/`) | Mode | What it is |
|---|---|---|
| `main_rel` | `MD_GAME` | the race and everything shared |
| `title` | `MD_TITLE` | title, attract races, rankings, licence card and operation pages |
| `sel` | `MD_SEL` | mode, machine, course and player selection, records |
| `customize` | `MD_CUSTOMIZE` | garage, shop, emblem editor |
| `option` | `MD_OPTION` | options, controller setup, memory card manager |
| `story` | `MD_STORY` | story mode: missions and their scripts |
| `replay` | `MD_REPLAY` | watching a replay |
| `profile` | `MD_PROFILE` | pilot and machine profiles |
| `pilotpoint` | `MD_PILOTPOINT` | points after a Grand Prix, buying machines |
| `interview`, `winning` | `MD_INTERVIEW`, `MD_WINNING` | after a won Grand Prix |
| `movie`, `movie_module` | `MD_MOVIE` | movies, and CRI's Sofdec player |
| `car_colchg` | `MD_CARCOLCHG` | machine colours |
| `sample` | | the start-up loader |

## The executable (`src/dol/`)

| Folder | Contents |
|---|---|
| `av` | the studio's engine: frame, memory, models (`avdisp`, `avmaterial`, `avload`), matrix math (`mathutil`), render state cache (`gxcache`), disc errors |
| `sasnd` | the studio's sound driver: voices, sequences, reverb |
| `adx`, `ahx` | CRI's streamed music and speech |
| `os`, `gx`, `dvd`, `card`, `pad`, `si`, `exi`, `vi`, `ai`, `ax`, `axart`, `axfx`, `ar`, `dsp`, `mtx`, `thp`, `mix`, `perf`, `db`, `base` | Nintendo's SDK |
| `lg` | Logitech's steering wheel library |
| `runtime`, `trk`, `odemuexi2`, `amcstubs`, `odenotstub` | Metrowerks' C library and debugger |

## The main module (`src/rel/main_rel/`)

| Area | Files |
|---|---|
| Flow | `_prolog.c` start and loop, `mode.c`, `rel_loader.c`, `relocation.c`, `_prolog_c.c` timers, `_prolog_d.c` events, `reset.c`, `prog.c` |
| Input | `_prolog_b.c` pads, `rumble.c`, `ranking.c` steering wheel force, `bg_win_b.c` button codes |
| Memory and files | `alloc.c` heaps, `load.c` loading queue and auxiliary memory, `som.c` LZ, `archive.c`, `mdlload.c` |
| Race | `game.c` race modes and rules, `sel_static*.c` player and result data shared with the menus, `bg_win_c.c` result banners, `get_line.c` start line |
| Machines | `car.c` state, loading, drawing; `coli_b.c` driving physics; `machine_table.c` parameters; `burner.c` exhaust; `sel_static_disp_d.c` built machines |
| Opponents | `enemy_ctrl.c`, `enemy_ctrl_d.c` |
| Course | `stcoli.c` loads it, `coli.c` collision, `screen_effect_b.c` draws it, `background*.c` scenery; one `bg_*` group of functions for each location |
| Characters | `rob.c`, `motasglist.c` and `motasglist_b.c` motions and skeletons, `accessory.c` and `cloth.c` hair and clothes, `face.c` |
| Camera | `camera.c`, `camera_b.c` in a race, `camera_c.c` free camera, `live_camera.c` replays and menus, `frustum.c` |
| Effects | `effect.c`, `effect_car.c`, `ptclput.c`, `screen_effect.c`, `shadowmap.c`, `light.c`, `spline_c.c` |
| 2D | `sprite.c`, `font.c`, `bitmap.c`, `avline.c`, `driver_b.c` shapes, `enemy_ctrl_b.c` the race display |
| Sound | `sound.c` |
| Saving | `memcard.c`, `custom_memcard.c`, `rep_memcard.c`, `spline_d.c` game progress, `ghost.c`, `replay.c`, `ranking_d.c` passwords |
| Debugging | `print.c`, `driver.c`, `car_test.c`, `accessory_b.c`, `phys.c` |

## Conventions

- `include/game/` holds the types that several files share, `include/rel/<module>/*_api.h` the functions of one file.
- `f32`, `s16`, `u8` and so on are in `include/types.h`. An angle is an `s16`: 0x10000 is a full turn.
- `mathutilData->mtxA` and `mtxB` are the current matrix and the camera matrix, kept in the processor's locked cache; `mathutil_mtxA_*` works on the
  first.
- `VERSION_SELECT(usa, pal, jpn)` and `#if VERSION == ...` mark the differences between regions.
- `#ifdef __MWERKS__` separates what the original compiler gets from what every other compiler gets.
- `_stripped` functions stand in for lost code (`LOST_CODE.md`).

Names in old notes, pull requests and other projects may be the ones from before the naming work, such as `fn_1_A8F40`:
[history/old_names.tsv](history/old_names.tsv) lists module, old name and current name.
