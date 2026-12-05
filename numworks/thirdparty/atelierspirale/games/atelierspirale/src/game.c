#include "ui.h"
#define P (g_ram->puzzle)
Screen screen;
Progress progress;
Transfer transfer;
int level,cursor,source,choice,age;
uint8_t suggested;
const char *notice;
static uint32_t previous;

static void show(Screen next) {
  screen=next;
  choice=0;
  notice="";
}
static void start(void) {
  puzzle_start(&P,level);
  cursor=0;
  source=-1;
  suggested=255;
  transfer.life=0;
  show(PLAY);
}
static void finish(void) {
  if (!progress.best[level] || P.moves<progress.best[level]) progress.best[level]=(uint16_t)P.moves;
  if (level==progress.current && level<LEVELS-1) progress.current++;
  progress_save(&progress);
  show(RESULT);
}
void app_init(void) {
  previous=~0u;
  age=0;
  progress_load(&progress);
  level=progress.current;
  suggested=255;
  transfer.life=0;
  show(MENU);
}
static void move(void) {
  if (source<0) {
    if (!puzzle_height(P.stack[cursor])) notice="CETTE VIS EST VIDE";
    else { source=cursor; notice=""; }
    return;
  }
  if (source==cursor) { source=-1; notice=""; return; }
  int a=puzzle_height(P.stack[source]),b=puzzle_height(P.stack[cursor]);
  int color=a?P.stack[source][a-1]:0;
  if (!puzzle_move(&P,source,cursor)) {
    notice=P.moves>=HISTORY?"ANNULE OU RECOMMENCE":"COULEUR OU PLACE INCOMPATIBLE";
    return;
  }
  transfer=(Transfer){source,cursor,a-1,b,color,FLIGHT};
  source=-1;
  suggested=255;
  notice="";
}
bool app_tick(uint32_t keys) {
  uint32_t pressed=keys & ~previous;
  previous=keys;
  if (pressed&K_HOME) return false;
  age=(age+1)%14400;
  int dx=((pressed&K_RIGHT)!=0)-((pressed&K_LEFT)!=0);
  int dy=((pressed&K_DOWN)!=0)-((pressed&K_UP)!=0);
  switch (screen) {
    case MENU:
      level=clampi(level+dx+dy*5,0,LEVELS-1);
      if (pressed&K_BACK || pressed&K_EXE) show(HELP);
      else if ((pressed&K_OK) && level<=progress.current) start();
      break;
    case PLAY:
      if (pressed&K_BACK) { show(PAUSE); break; }
      if (transfer.life) {
        if (!--transfer.life && puzzle_solved(&P)) finish();
        break;
      }
      if (dx) cursor=(cursor+P.count+dx)%P.count;
      if (dy && P.count>5) cursor=cursor>=5?cursor-5:clampi(cursor+5,5,P.count-1);
      if (dx||dy) notice="";
      if (pressed&K_OK) move();
      else if (pressed&K_EXE) {
        source=-1;
        suggested=255;
        notice=puzzle_undo(&P)?"COUP ANNULE":"AUCUN COUP A ANNULER";
      } else if (pressed&K_TOOL) {
        suggested=puzzle_hint(&P);
        source=-1;
        notice=suggested<255?"ORANGE  DEPART    VERT  ARRIVEE":"ANNULE POUR REVENIR AU TRACE GUIDE";
      }
      break;
    case PAUSE:
      choice=(choice+3+dy)%3;
      if (pressed&K_BACK) show(PLAY);
      else if (pressed&K_OK) {
        if (choice==0) show(PLAY);
        else if (choice==1) start();
        else show(MENU);
      }
      break;
    case RESULT:
      if (pressed&K_BACK) show(MENU);
      else if (pressed&K_EXE) start();
      else if (pressed&K_OK) {
        if (level<LEVELS-1) { level++; start(); }
        else show(MENU);
      }
      break;
    case HELP:
      if (pressed&(K_CONFIRM|K_BACK)) show(MENU);
      break;
  }
  return true;
}
#if !PLATFORM_DEVICE
void debug_start_level(int n) { level=clampi(n,0,LEVELS-1); start(); }
void debug_status(void) {
  printf("screen=%d puzzle=%d moves=%d unlock=%u hint=%u rating=%d\n",
         screen,level,P.moves,progress.current,puzzle_hint(&P),puzzle_rating(level,P.moves));
  fflush(stdout);
}
bool debug_run_over(void) { return screen==RESULT; }
static void push(uint32_t key) {
  app_tick(0);
  app_tick(key);
  app_tick(0);
}
static void aim(int n) {
  while (screen==PLAY && cursor!=n) push(K_RIGHT);
}
static void pilot(int count) {
  while (count-- && screen==PLAY) {
    uint8_t hint=puzzle_hint(&P);
    ASSERT(hint<255);
    aim(hint>>4);
    push(K_OK);
    aim(hint&15);
    push(K_OK);
    for (int i=0;i<FLIGHT;i++) app_tick(0);
  }
}
bool debug_command(const char *cmd,const char *arg) {
  int value=arg?atoi(arg):0;
  if (!strcmp(cmd,"expect_state")) ASSERT((int)screen==value);
  else if (!strcmp(cmd,"expect_moves")) ASSERT(P.moves==value);
  else if (!strcmp(cmd,"expect_unlock")) ASSERT(progress.current==value);
  else if (!strcmp(cmd,"expect_hint")) ASSERT(suggested!=255);
  else if (!strcmp(cmd,"replay")) pilot(value);
  else if (!strcmp(cmd,"selftest")) puzzle_selftest();
  else if (!strcmp(cmd,"reload")) progress_load(&progress);
  else return false;
  return true;
}
#endif
