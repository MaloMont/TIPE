#include <stdio.h>
#include <stdlib.h>

#include "domain_blocks.h"
#include "range_blocks.h"
#include "image_io.h"
#include "linreg.h"

void combiValeursRedim(CanalImage img, int x, int y, int RBsize, double* pixels)
{
    for(int i = 0 ; i < RBsize ; ++i)
        for(int j = 0 ; j < RBsize ; ++j)
        {
            pixels[i + RBsize*j] = (double)(img.data[2 * i + x][2 * j + y] + img.data[2 * i + x][2 * j + 1 + y] 
                                      + img.data[2 * i + 1 + x][2 * j + y] + img.data[2 * i + 1 + x][2 * j + 1 + y]) / 4.;
        }
}

/* ça se voit */
Fonction trouveDB(CanalImage img, RangeBlock cible, int RBsize, int pas)
{
    //printf("searching for RB (%d %d, %d %d)", cible.x, cible.y, cible.x + RBsize, cible.y + RBsize);
    double *valeursRB = valeursZone1D(img, cible.x, cible.y, RBsize);

    int DBsize = 2 * RBsize;
    Fonction fonction = {0, 0, 0, 0};
    double bestEcart = 1000000.;

    double *valeursDB = malloc(RBsize * RBsize * sizeof(double*));
    for(int xDB = 0 ; xDB + DBsize < img.largeur ; xDB += pas)
    {
        for(int yDB = 0 ; yDB + DBsize < img.hauteur ; yDB += pas)
        {
            combiValeursRedim(img, xDB, yDB, RBsize, valeursDB);

            double ecart = bestEcart + 1., pente = 0., y0 = 0.;
            if(linreg(RBsize * RBsize, valeursDB, valeursRB, &pente, &y0, &ecart) != 0)
                printf("WARNING: la régression linéaire a levé une erreur.\n");

            else if(ecart < bestEcart)
            {
                bestEcart = ecart;
                fonction.x = xDB - cible.x;
                fonction.y = yDB - cible.y;
                fonction.pente = pente;
                fonction.y0 = y0;
            }

            if(ecart == 0)
            {
                free(valeursRB);
                free(valeursDB);
                return fonction;
            }
        }
    }

    free(valeursRB);
    free(valeursDB);
    return fonction;
}
