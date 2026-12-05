#ifndef ATELIER_SPIRALE_UI_H
#define ATELIER_SPIRALE_UI_H
#include "game.h"
typedef enum { MENU, PLAY, PAUSE, RESULT, HELP } Screen;
typedef struct { int from,to,y0,y1,color,life; } Transfer;
enum { FLIGHT=16 };
extern Screen screen;
extern Progress progress;
extern Transfer transfer;
extern int level,cursor,source,choice,age;
extern uint8_t suggested;
extern const char *notice;
#endif
