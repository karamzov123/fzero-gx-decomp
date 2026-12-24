# What a port has to supply

Every C file of the USA build, SDK included, compiles for a host and every module links. The symbols below are the ones no C file
defines there: hardware, firmware memory, the linker, and code that was assembly in the original. A port supplies them, or replaces the
SDK files that use them. The list is measured, not kept by hand:

```sh
python3 tools/consolidate/hostlink.py --undefined   # one copy at a time: it writes build/hostlink/
```

58 symbols on 2026-12-23. The link test uses `-nostdlib`, so the C library's own functions (libm) appear too. This says that the names
resolve, not that the game runs: nobody has run a host build.

| Group | Symbols | Used by | What a port does |
|---|---|---|---|
| Hardware registers | `__AIRegs` `__DIRegs` `__DSPRegs` `__DVDRegs` `__EXIRegs` `__MEMRegs` `__PIRegs` `__SIRegs` `__VIRegs` `OSResetPIRegs` | SDK files only (`dolphin/hw_regs.h`) | Replace the SDK file with the platform's own AI, DVD, DSP, EXI, PAD and VI layer. Do not emulate the registers. |
| Graphics FIFO | `GXWGFifo` `__GXWGFifo` | `dolphin/gx.h` `GX_WRITE_*`, `gxutil.c`, `avdisp.c`, `psvec_fifo.h`, `perfdraw.c` | Send the `GX_WRITE_*` macros to the port's command stream. This is the one boundary that game code reaches through inline functions. |
| OS low memory | `__OSActiveThreadQueue` `__OSBusClock` `__OSCoreClock` `__OSCurrentContext` `__OSCurrentThread` `__OSDeviceCode` `__OSFPUContext` `__OSModuleInfoList` `__OSStringTable` `__OSTVMode` `__OSWirelessPadFixMode` `__EXIProbeStartTime` `PADGameChoice` `OSResetRebootFlag` `OS_REBOOT_BOOL` `GameChoice` | SDK files | Ordinary variables: `AT_EXTERN T x AT_ADDRESS(a);` is a plain `extern` on a host, so define each once. `OSResetRebootFlag` and `OS_REBOOT_BOOL` are the same byte. |
| Boot and reset | `BOOT_REGION_START` `BOOT_REGION_END` `OSRebootClearedWord` `OSRebootHotResetCode` | `OS.c`, `OSReboot.c` | Not needed: a port does not reboot into the IPL. |
| Linker symbols | `__ArenaLo` `__ArenaHi` `_stack_addr` `_stack_end` `_ctors` `_dtors` `_rom_copy_info` `_bss_init_info` | `__start.c`, `OS.c`, `OSThread.c`, runtime | The host's loader does this work. Give `OSInit` an arena from the host allocator. |
| Exception vectors | `__DBVECTOR` `__OSDBINTSTART` `__OSDBINTEND` `__OSDBJUMPEND` `__OSEVStart` `__OSEVEnd` `__OSEVSetNumber` `__OSSystemCallVectorStart` `__OSSystemCallVectorEnd` | `OS.c`, `OSSync.c` | Labels inside assembly that is copied to low memory. Not needed. |
| Debugger | `gTRKInterruptVectorTable` `TRKAccessFile` `TRKOpenFile` `TRKCloseFile` `TRKPositionFile` | `src/dol/trk/` | MetroTRK, the devkit debugger. Leave it out. |
| Assembly function | `password_get_console_hash` | `ranking_d.c` | Returns `GQR4 ^ GQR5 ^ GQR6 ^ GQR7` (`src/dol/password_get_console_hash.s`), so its value depends on what the program last wrote to those registers. |
| C library | `sqrtf` `fmaf` | host branches of `msl/math.h` and the fused-multiply helpers | Link libm. |
| Never called | `ADXSTM_GetNumSctIbuf` | `ADXT_GetIbufRemainTime` in `adx_tlk.c`, which the original linker removed | A body that is never reached, or drop the caller. |

## Declarations that still differ

`hostlink.py --types` lists the symbols that two files declare with different types; `proto_pairs.py` lists prototypes that are written
once for MWCC and once for other compilers. MWCC decides whether a value is narrowed at the call from the prototype in view, so in the
remaining pairs the caller was compiled with a different prototype from the definition's. The host form of a pair follows the
definition; the MWCC form is evidence about the original headers and must stay until one prototype gives both.

## Faults of the original game that a port has to guard

These are in the retail code, so the matching source keeps them. The GameCube survives them; another machine may crash or hang.

| Function | Fault | What a port does |
|---|---|---|
| `accessory_create_for_rob` (`accessory.c`) | Uses the accessory after the pool returned NULL | Skip when the pool is full |
| `car_load_data` (`car.c`) | `texture` is unset when no texture file was found | Start it at NULL and test it |
| `memcard_draw` (`memcard.c`) | With both slots selected it reads `memcard_slots[2]` and follows `work` untested | Test the slot and `work` |
| `sample_lz_decode_impl` (`sample/_prolog.c`) | Returns the address of its own local | Return the value |
| `sfmpv_DecodeOneUnit` (`sfd_mpv.c`) | `chunk` is unset on the slice path | Clear it first |
| `SndReleaseVoice` (`sasnd_voice.c`) | Divides by a release count that can be 0; PowerPC does not trap | Use 1 for 0, as the PAL build does |
| `SndExecSeqCommand` (`sasnd_core.c`) | Writes `seq[127]` when all 16 players are busy | Drop the command |
| `axrna_get_voice_address` (`ax_rna.c`) | Reads two halfwords as one word; little endian gets a wrong position and `axrna_update_play` loops forever | Build the word from both halves |
| `ahx_synth.c` | Relies on float to integer conversion saturating | Clamp before converting |
| `spline_init` (`spline.c`) | Reads past its arrays when it gets two keys | Handle fewer than three keys apart |
| `mathutil_quat_from_two_vecs` (`mathutil_quat.c`) | Exactly opposite vectors give a wrong rotation, because the axis is not perpendicular to them | Take any perpendicular axis |
