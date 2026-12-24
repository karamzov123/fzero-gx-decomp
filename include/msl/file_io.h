#ifndef MSL_FILE_IO_H
#define MSL_FILE_IO_H

#include "types.h"
#include "msl/file.h"

/* The stdio functions on FILE, and the library's own under them. */
long ftell(FILE *file);
int fseek(FILE *file, long offset, int file_mode);
FILE *__find_unopened_file(void);
void __init_file(FILE *file, FileMode mode, char *buf, size_t size);
void __prep_buffer(FILE *file);
int __load_buffer(FILE *file, size_t *bytes_loaded, int alignment);
int __flush_buffer(FILE *file, size_t *bytes_flushed);
int setvbuf(FILE *file, char *buffer, int mode, size_t size);
size_t fread(void *dst, size_t size, size_t count, FILE *file);
size_t fwrite(const void *ptr, size_t size, size_t count, FILE *file);
int fclose(FILE *file);
int fflush(FILE *file);
FILE *fopen(const char *name, const char *mode);
int fwide(FILE *file, int mode);
void __close_all(void);
s32 __flush_all(void);
s32 __flush_line_buffered_output_files(void);

#endif
