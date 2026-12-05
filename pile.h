#ifndef PILE_H
#define PILE_H
#include "structures.h"

void pile_init(Pile *p);
int empiler(Pile *p, int numero);
int depiler(Pile *p);
void pile_vider(Pile *p);

#endif
