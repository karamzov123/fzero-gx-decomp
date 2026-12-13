# MetroTRK Processor/ppc/Export/targsupp.s (as in zeldaret/tp, CC0): host file
# requests trap to the debugger. Assembled, not compiled: the assembler's
# 16-byte section alignment is the gap before TRKAccessFile in the PAL build.
.include "macros.inc"
.file "targsupp.s"

.section .text, "ax"
.balign 16

.fn TRKAccessFile, global
    twui r0, 0x0
    blr
.endfn TRKAccessFile

.fn TRKOpenFile, global
    twui r0, 0x0
    blr
.endfn TRKOpenFile

.fn TRKCloseFile, global
    twui r0, 0x0
    blr
.endfn TRKCloseFile

.fn TRKPositionFile, global
    twui r0, 0x0
    blr
.endfn TRKPositionFile
