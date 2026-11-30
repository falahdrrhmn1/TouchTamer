#ifndef HUD_H
#define HUD_H

#include "touchtamer.h"

typedef struct Hud Hud;

Hud *hud_new(const Config *cfg);
void hud_show(Hud *hud, const char *title, int pct);
void hud_free(Hud *hud);

#endif
