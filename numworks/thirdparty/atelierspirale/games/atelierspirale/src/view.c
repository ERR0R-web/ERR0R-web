#include "ui.h"
#define P (g_ram->puzzle)
#define RGB(r,g,b) ((uint16_t)(((r)>>3)<<11 | ((g)>>2)<<5 | ((b)>>3)))
enum { GAP=14 };
typedef struct { uint16_t shadow,base,shimmer; } Ring;
static const Ring rings[]={
  {0,0,0},{RGB(153,81,91),RGB(218,128,112),RGB(255,185,142)},
  {RGB(69,117,127),RGB(113,169,160),RGB(168,222,190)},
  {RGB(123,97,145),RGB(176,143,197),RGB(219,192,226)},
  {RGB(153,111,85),RGB(220,169,100),RGB(251,218,156)},
  {RGB(78,100,152),RGB(126,156,219),RGB(181,203,251)},
  {RGB(140,90,133),RGB(207,133,173),RGB(246,178,205)},
  {RGB(85,109,95),RGB(148,179,128),RGB(211,224,156)}
};
static const uint16_t ink=RGB(250,237,221),muted=RGB(184,199,211),night=RGB(25,35,54),
  gold=RGB(251,205,141),jade=RGB(157,226,194),slate=RGB(58,79,103),steel=RGB(126,154,166);
static void value(int x,int y,int n,uint16_t c,int size) {
  char text[13];
  gfx_fmt_int(text,n);
  gfx_text(x,y,text,c,size);
}
static void box(int x,int y,int w,int h,uint16_t c) {
  gfx_fill(x+4,y+4,w,h,RGB(14,22,35));
  gfx_fill(x,y,w,h,night);
  gfx_frame(x,y,w,h,1,c);
}
static void ellipse(int x,int y,int w,int h,uint16_t c) {
  int first=g_sy-y;
  if (first < -h) first=-h;
  for (int dy=first;dy<=h && y+dy<g_sy+STRIP_H;dy++) {
    int t=w;
    while (t*t*h*h+dy*dy*w*w>w*w*h*h) t--;
    gfx_fill(x-t,y+dy,2*t+1,1,c);
  }
}
static void background(void) {
  gfx_vgrad(0,0,320,240,RGB(35,51,73),RGB(61,82,102));
  for (int i=0;i<38;i++) {
    int x=(i*53+5)%319,y=(i*37+7)%239;
    gfx_fill(x,y,1,2+(i%3),slate);
  }
  for (int i=0;i<9;i++) {
    int y=27+i*24;
    gfx_fill(0,y,320,1,slate);
  }
}
static void footer(const char *text) {
  gfx_fill(0,215,320,25,night);
  gfx_text_c(160,226,text,ink,1);
}
static void menu(void) {
  background();
  gfx_text_sh(15,12,"ATELIER",ink,4);
  gfx_text_sh(15,49,"SPIRALE",ink,4);
  gfx_sprite(SPR_DECK,9,94);
  bool open=level<=progress.current;
  box(132,96,168,101,open?jade:gold);
  gfx_text(145,108,levels[level].name,ink,2);
  gfx_text(148,137,open?"NIVEAU":"VERROUILLE",open?jade:gold,1);
  value(219,137,level+1,ink,1);
  if (progress.best[level]) {
    gfx_text(148,156,"RECORD",muted,1);
    value(219,156,progress.best[level],ink,1);
    for (int i=0;i<3;i++) {
      int x=150+i*17;
      ellipse(x,178,4,4,i<puzzle_rating(level,progress.best[level])?gold:slate);
    }
  } else gfx_text(148,165,open?"OK POUR COMMENCER":"TERMINE LE PRECEDENT",muted,1);
  footer("FLECHES  NIVEAU   OK  JOUER   EXE  REGLES");
}
static int px(int peg) {
  if (P.count<=5) return (peg+1)*320/(P.count+1);
  int count=peg<5?5:P.count-5,index=peg<5?peg:peg-5;
  return (index+1)*320/(count+1);
}
static int py(int peg) {
  return P.count<=5?167:peg<5?105:201;
}
static void draw_ring(int x,int y,int color) {
  const Ring *r=&rings[color];
  ellipse(x,y+5,18,6,r->shadow);
  gfx_fill(x-18,y,37,5,r->base);
  ellipse(x,y-1,18,6,r->base);
  ellipse(x,y-3,14,4,r->shimmer);
  ellipse(x,y-3,5,3,steel);
  gfx_fill(x-16,y+5,34,2,r->shadow);
  char digit[2]={(char)('0'+color),0};
  gfx_text(x-2,y+2,digit,night,1);
}
static void peg(int id) {
  int x=px(id),y=py(id);
  uint16_t tint=source==id?gold:cursor==id?jade:steel;
  if (suggested!=255) {
    if (id==suggested>>4) tint=gold;
    if (id==(suggested&15)) tint=jade;
  }
  ellipse(x,y+2,24,7,night);
  ellipse(x,y,22,5,tint);
  ellipse(x,y-2,18,3,slate);
  gfx_fill(x-4,y-67,8,66,steel);
  gfx_fill(x-2,y-67,2,64,ink);
  for (int i=0;i<9;i++) gfx_fill(x-3,y-65+7*i,7,1,slate);
  int count=puzzle_height(P.stack[id]);
  if (transfer.life && transfer.to==id) count--;
  for (int i=0;i<count;i++) draw_ring(x,y-9-i*GAP,P.stack[id][i]);
  if (cursor==id || source==id || (suggested<255 && (id==suggested>>4 || id==(suggested&15)))) {
    gfx_fill(x-11,y+9,23,2,tint);
    gfx_fill(x-2,y+6,5,3,tint);
  }
}
static void play(void) {
  background();
  gfx_fill(0,0,320,26,night);
  gfx_text(9,8,levels[P.level].name,ink,1);
  gfx_text(150,8,"COUPS",muted,1);
  value(188,8,P.moves,jade,1);
  gfx_text(238,8,"CIBLE",muted,1);
  value(279,8,levels[P.level].steps,gold,1);
  for (int i=0;i<P.count;i++) peg(i);
  if (transfer.life) {
    int t=FLIGHT-transfer.life;
    int x0=px(transfer.from),x1=px(transfer.to);
    int y0=py(transfer.from)-9-GAP*transfer.y0,y1=py(transfer.to)-9-GAP*transfer.y1;
    int x=x0+(x1-x0)*t/FLIGHT;
    int y=y0+(y1-y0)*t/FLIGHT-2*t*(FLIGHT-t)/5;
    draw_ring(x,y,transfer.color);
  }
  footer(*notice?notice:"OK  DEPLACER    EXE  ANNULER    OUTILS  AIDE");
}
static void popup(void) {
  background();
  box(25,42,270,156,jade);
  if (screen==PAUSE) {
    static const char *names[]={"REPRENDRE","RECOMMENCER","MENU PRINCIPAL"};
    gfx_text_c(160,56,"PAUSE",ink,3);
    for (int i=0;i<3;i++) {
      if (choice==i) gfx_fill(63,91+i*23,194,17,slate);
      gfx_text_c(160,96+i*23,names[i],choice==i?gold:muted,1);
    }
    gfx_text_c(160,176,"OK  CONFIRMER    HOME QUITTER",muted,1);
  } else {
    gfx_text_c(160,59,level==LEVELS-1?"ATELIER TERMINE":"TRI REUSSI",jade,2);
    for (int i=0;i<3;i++) {
      int x=125+i*35;
      bool earned=i<puzzle_rating(level,P.moves);
      ellipse(x,100,12,10,earned?gold:slate);
      ellipse(x,98,8,6,earned?ink:steel);
    }
    gfx_text(54,130,"COUPS",muted,1);
    value(53,144,P.moves,jade,2);
    gfx_text(218,130,"RECORD",muted,1);
    value(218,144,progress.best[level],gold,2);
    gfx_text_c(160,177,level==LEVELS-1?"OK  MENU    EXE  REJOUER":"OK  SUIVANT    EXE  REJOUER",ink,1);
  }
}
static void help(void) {
  static const char *const rules[]={
    "CHOISIS UNE VIS AVEC LES FLECHES.",
    "OK PREND L ANNEAU DU HAUT.",
    "OK REPOSE SUR UNE VIS VIDE OU",
    "SUR UN ANNEAU DE MEME COULEUR.",
    "CHAQUE VIS FINIT VIDE OU MONOCOULEUR.",
    "EXE ANNULE. OUTILS MONTRE UNE PISTE.",
    "RETOUR PAUSE OU REPRISE. HOME QUITTE."
  };
  background();
  box(15,15,290,194,jade);
  gfx_text_c(160,29,"MODE D EMPLOI",ink,2);
  for (int i=0;i<7;i++) gfx_text_c(160,59+i*20,rules[i],muted,1);
  footer("OK / RETOUR");
}
void app_prepare(void) {}
void app_draw_strip(void) {
  switch (screen) {
    case MENU: menu(); break;
    case PLAY: play(); break;
    case PAUSE:
    case RESULT: popup(); break;
    case HELP: help(); break;
  }
}
