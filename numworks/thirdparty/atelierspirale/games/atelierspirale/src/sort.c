#include <stddef.h>
#include "sort.h"
#include "platform.h"

int puzzle_height(const uint8_t *stack) {
  int n=0;
  while (n<PEG && stack[n]) n++;
  return n;
}
void puzzle_start(Puzzle *p,int level) {
  memset(p,0,sizeof *p);
  p->level=clampi(level,0,LEVELS-1);
  p->count=levels[p->level].count;
  memcpy(p->stack,levels[p->level].stack,sizeof p->stack);
}
bool puzzle_move(Puzzle *p,int src,int dst) {
  if ((unsigned)src>=(unsigned)p->count || (unsigned)dst>=(unsigned)p->count || src==dst || p->moves>=HISTORY) return false;
  int a=puzzle_height(p->stack[src]),b=puzzle_height(p->stack[dst]);
  if (!a || b==PEG || (b && p->stack[dst][b-1]!=p->stack[src][a-1])) return false;
  p->stack[dst][b]=p->stack[src][a-1];
  p->stack[src][a-1]=0;
  p->history[p->moves++]=(uint8_t)(src*16+dst);
  const Level *l=&levels[p->level];
  if (p->hint_step<l->steps && p->moves==p->hint_step+1 && p->history[p->moves-1]==l->solution[p->hint_step])
    p->hint_step++;
  return true;
}
bool puzzle_undo(Puzzle *p) {
  if (!p->moves) return false;
  int code=p->history[--p->moves],from=code>>4,to=code&15;
  int a=puzzle_height(p->stack[from]),b=puzzle_height(p->stack[to]);
  p->stack[from][a]=p->stack[to][b-1];
  p->stack[to][b-1]=0;
  if (p->hint_step>p->moves) p->hint_step=(uint8_t)p->moves;
  return true;
}
bool puzzle_solved(const Puzzle *p) {
  for (int i=0;i<p->count;i++) {
    int length=puzzle_height(p->stack[i]);
    if (length==0) continue;
    if (length!=PEG) return false;
    for (int j=1;j<PEG;j++) if (p->stack[i][j]!=p->stack[i][0]) return false;
  }
  return true;
}
uint8_t puzzle_hint(const Puzzle *p) {
  const Level *level=&levels[p->level];
  return p->hint_step==p->moves && p->hint_step<level->steps?level->solution[p->hint_step]:255;
}
int puzzle_rating(int level,int moves) {
  if (moves<=0) return 0;
  int target=levels[level].steps;
  return moves<=target?3:moves<=target+6?2:1;
}
#ifndef SAVE_LITE
typedef struct { uint32_t version; Progress progress; uint32_t sum; } Save;
static uint32_t digest(const Save *s) {
  const uint8_t *b=(const uint8_t *)s;
  uint32_t h=2166136261u;
  for (unsigned i=0;i<offsetof(Save,sum);i++) h=(h^b[i])*16777619u;
  return h;
}
#endif
void progress_load(Progress *p) {
  memset(p,0,sizeof *p);
#ifndef SAVE_LITE
  Save s;
  if (!platform_file_load(GAME_SLUG ".sav",&s,sizeof s) || s.version!=0x31495053u ||
      s.sum!=digest(&s) || s.progress.current>=LEVELS) return;
  for (int i=0;i<LEVELS;i++) if (s.progress.best[i]>HISTORY) return;
  *p=s.progress;
#endif
}
void progress_save(const Progress *p) {
#ifndef SAVE_LITE
  Save s;
  memset(&s,0,sizeof s);
  s.version=0x31495053u;
  memcpy(&s.progress,p,sizeof *p);
  s.sum=digest(&s);
  platform_file_save(GAME_SLUG ".sav",&s,sizeof s);
#else
  (void)p;
#endif
}
#if !PLATFORM_DEVICE
void puzzle_selftest(void) {
  for (int i=0;i<LEVELS;i++) {
    Puzzle p;
    puzzle_start(&p,i);
    ASSERT(!puzzle_solved(&p) && p.count>=5 && p.count<=STACKS);
    ASSERT(!puzzle_move(&p,0,0) && !puzzle_move(&p,0,STACKS) && !puzzle_undo(&p));
    uint8_t original[STACKS][PEG];
    memcpy(original,p.stack,sizeof original);
    const Level *l=&levels[i];
    ASSERT(l->steps<=WITNESS && l->steps>=1);
    for (int n=0;n<l->steps;n++) {
      uint8_t code=puzzle_hint(&p);
      ASSERT(code==l->solution[n]);
      ASSERT(puzzle_move(&p,code>>4,code&15));
    }
    ASSERT(puzzle_solved(&p) && puzzle_rating(i,p.moves)==3);
    while (p.moves) ASSERT(puzzle_undo(&p));
    ASSERT(!memcmp(original,p.stack,sizeof original));
  }
  puts("All 25 solutions and reverse moves PASS");
}
#endif
