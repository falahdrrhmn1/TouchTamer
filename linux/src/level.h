#ifndef LEVEL_H
#define LEVEL_H

#include "touchtamer.h"

typedef void (*LevelCallback)(int target, int pct, void *user);

typedef struct Level Level;

Level *level_new(const Config *cfg, LevelCallback cb, void *user);
void level_begin(Level *l, int target);
void level_add(Level *l, int target, double pct);
void level_flush(Level *l, bool force);
void level_free(Level *l);

#endif
