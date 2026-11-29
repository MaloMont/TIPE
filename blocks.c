#include <stdio.h>
#include <stdlib.h>

#include "blocks.h"
#include "image_io.h"
#include "linreg.h"

double* combiValeursRedim(CanalImage img, int x, int y, int RBsize)
{
    double* pixels = malloc(RBsize * RBsize * sizeof(double*));
    for(int i = 0 ; i < RBsize ; ++i)
        for(int j = 0 ; j < RBsize ; ++j)
        {
            pixels[i + RBsize*j] = (double)(img.data[2 * i + x][2 * j + y] + img.data[2 * i + x][2 * j + 1 + y] 
                                      + img.data[2 * i + 1 + x][2 * j + y] + img.data[2 * i + 1 + x][2 * j + 1 + y]) / 4.;
        }
    return pixels;
}

// Pour une image dont les dimensions sont des multiples de size
RangeBlock* trouveRBs(CanalImage img, int size, int *nbRB)
{
    int nbParLigne = img.largeur / size, nbParColonne = img.hauteur / size;
    *nbRB = nbParLigne * nbParColonne;
    RangeBlock *partition = malloc(nbParLigne * nbParColonne * sizeof(RangeBlock));

    printf("taille : %d x %d.\n", img.largeur, img.hauteur);
    printf("range blocks :\n");
    for(int i = 0 ; i < nbParLigne ; ++i)
    {
        for(int j = 0 ; j < nbParColonne ; ++j)
        {
            partition[i + nbParLigne * j].x = i * size;
            partition[i + nbParLigne * j].y = j * size;
        }
    }

    return partition;
}

/* ça se voit */
void testDB(CanalImage img, RangeBlock* rangeBlocks, int xDB, int yDB, int RBsize, Fonction* ifs, int nbRB, double* ecarts)
{
    double *valeursDB = combiValeursRedim(img, xDB, yDB, RBsize);

    double* valeursRB = malloc(RBsize * RBsize * sizeof(double));
    for(int i = 0 ; i < nbRB ; i++)
    {
        if(ecarts[i] != 0)
        {
            valeursZone1D(img, rangeBlocks[i].x, rangeBlocks[i].y, RBsize, valeursRB);
            double ecart = ecarts[i] + 1., pente = 0., y0 = 0.;
            if(linreg(RBsize * RBsize, valeursDB, valeursRB, &pente, &y0, &ecart) != 0)
                printf("WARNING: la régression linéaire a levé une erreur.\n");
            else if(ecart < ecarts[i])
            {
                ecarts[i] = ecart;
                ifs[i].x = xDB - rangeBlocks[i].x;
                ifs[i].y = yDB - rangeBlocks[i].y;
                ifs[i].pente = pente;
                ifs[i].y0 = y0;
            }
            else if(ecart == ecarts[i] && ifs[i].pente != 0)//ça signifie que le DB est identique à un autre déjà étudié
                i = nbRB;
        }
    }

    free(valeursRB);
    free(valeursDB);
}
