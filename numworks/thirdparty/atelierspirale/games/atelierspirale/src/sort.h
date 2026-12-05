#ifndef ATELIER_SPIRALE_SORT_H
#define ATELIER_SPIRALE_SORT_H
#include "common.h"
enum { LEVELS=25, STACKS=9, PEG=4, WITNESS=52, HISTORY=96 };
typedef struct {
  const char *name;
  uint8_t count,steps,stack[STACKS][PEG],solution[WITNESS];
} Level;
typedef struct {
  uint8_t stack[STACKS][PEG],history[HISTORY],hint_step;
  int level,moves,count;
} Puzzle;
typedef struct { uint16_t best[LEVELS]; uint8_t current; } Progress;
extern const Level levels[LEVELS];
int puzzle_height(const uint8_t *stack);
void puzzle_start(Puzzle *p,int level);
bool puzzle_move(Puzzle *p,int src,int dst);
bool puzzle_undo(Puzzle *p);
bool puzzle_solved(const Puzzle *p);
uint8_t puzzle_hint(const Puzzle *p);
int puzzle_rating(int level,int moves);
void progress_load(Progress *p);
void progress_save(const Progress *p);
#if !PLATFORM_DEVICE
void puzzle_selftest(void);
#endif
#endif
