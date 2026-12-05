/* What the game needs from the machine. Two implementations:
 * platform_eadk.c (calculator) and platform_pc.c (headless script simulator). */
#ifndef PLATFORM_H
#define PLATFORM_H
#include <stdbool.h>
#include <stdint.h>

void platform_begin(void);       /* first thing in main (Home guard on the calculator) */
int platform_end(void);          /* last thing in main: `return platform_end();` */
void platform_init(void);
uint32_t platform_millis(void);
uint32_t platform_seed(void);
/* Held keys, plus any key tapped since the previous call. */
uint32_t platform_keys(void);
void platform_frame_begin(void);
void platform_strip(int y, int h, const uint16_t *pixels);
void platform_frame_end(void);

/* Small named files in the calculator's storage (HIGHSCORES.md): the high-score table and the input log. The lite
 * build (SAVE_LITE) never touches storage: both calls fail there, and the game keeps its records for the session.
 * platform_file_load fails unless the file exists and holds exactly `len` bytes. */
bool platform_file_save(const char *name, const void *data, uint32_t len);
bool platform_file_load(const char *name, void *data, uint32_t len);

/* Shared main loop (main.c): one rendered frame plus the logic ticks it owes.
 * Returns false when the game wants to quit. */
bool loop_step(void);

#if !PLATFORM_DEVICE
/* Simulator only: damages a stored file, so a script can check that a bad file is ignored. */
void platform_pc_corrupt(const char *name);
#endif
#endif
