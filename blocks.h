#ifndef BLOCKS_H
#define BLOCKS_H

#include "image_io.h"
#include "IFS.h"

typedef struct
{
    int x, y;
} RangeBlock;

RangeBlock* trouveRBs(CanalImage img, int size, int* nbRB);

void testDB(CanalImage img, RangeBlock* rangeBlocks, int xDB, int yDB, int RBsize, Fonction* ifs, int nbRB, double* ecarts);

#endif