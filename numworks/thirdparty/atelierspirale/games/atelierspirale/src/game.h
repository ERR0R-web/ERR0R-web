#ifndef ATELIER_SPIRALE_GAME_H
#define ATELIER_SPIRALE_GAME_H
#include "sort.h"
#include "gfx.h"
typedef struct { uint16_t strip[SCREEN_W * STRIP_H]; Puzzle puzzle; } GameRam;
extern GameRam *g_ram;
#define g_strip (g_ram->strip)
void app_init(void);
bool app_tick(uint32_t keys);
void app_prepare(void);
void app_draw_strip(void);
int game_run(void);
#if !PLATFORM_DEVICE
void debug_start_level(int n);
void debug_status(void);
bool debug_run_over(void);
bool debug_command(const char *cmd,const char *arg);
#endif
#endif
