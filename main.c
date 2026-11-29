#include <stdlib.h>
#include <stdio.h>

#include "image_io.h"
#include "blocks.h"
#include "decompression.h"
#include "IFS.h"

Fonction* trouveIFS(CanalImage img, const int RBsize, int *nbRB, int pas)
{
    printf("trouveIFS.\n");
    RangeBlock *rangeBlocks = trouveRBs(img, RBsize, nbRB);
    Fonction *ifs = malloc((*nbRB) * sizeof(Fonction));
    double* ecarts = malloc((*nbRB) * sizeof(double));
    for(int i = 0; i < (*nbRB); i++)
        ecarts[i] = 100000;

    for(int yDB = 0; yDB < img.hauteur - RBsize*2 ; yDB += pas)
    {
        if(yDB % (pas*50) == 0)
            printf("ligne %d sur %d\n", yDB, img.hauteur - RBsize*2);
        for(int xDB = 0 ; xDB < img.largeur - RBsize*2 ; xDB += pas)
        {
                
            testDB(img, rangeBlocks, xDB, yDB, RBsize, ifs, *nbRB, ecarts);
        }
    }

    free(rangeBlocks);

    return ifs;
}

IFS compresseImage(const char* fichierEntree, int pas, int RBsize)
{
    Image img = chargeCarre(fichierEntree, RBsize);
    
    int nbFonctions;
    int nbCanaux = 3;

    IFS ifs = {img.largeur, img.hauteur, 0, nbCanaux, RBsize, malloc(nbCanaux * sizeof(Fonction*))};

    CanalImage canal = extraitCanal(img, CANAL_ROUGE);
    ifs.fs[0] = trouveIFS(canal, RBsize, &nbFonctions, pas);
    freeCanalImage(&canal);

    canal = extraitCanal(img, CANAL_VERT);
    ifs.fs[1] = trouveIFS(canal, RBsize, &nbFonctions, pas);
    freeCanalImage(&canal);

    canal = extraitCanal(img, CANAL_BLEU);
    ifs.fs[2] = trouveIFS(canal, RBsize, &nbFonctions, pas);
    freeCanalImage(&canal);

    ifs.nbFonctions = nbFonctions;

    freeImage(&img);

    return ifs;
}

int main()
{
    int compression = 1;
    printf("compresser ? (1 pour oui, 0 pour non)\n> ");
    scanf("%d", &compression);

    char fichierIFS[100];
    printf("fichier de stockage au format ifs (par exemple out.ifs) :\n> ");
    scanf("%s", fichierIFS);

    if(compression == 1)
    {
        char fichierEntree[100];
        printf("image à compresser :\n> ");
        scanf("%s", fichierEntree);
        

        int pas = 1;
        printf("pas pour la recherche de domain blocks :\n> ");
        scanf("%d", &pas);

        int RBsize = 10;
        printf("taille pour les range blocks :\n> ");
        scanf("%d", &RBsize);

        printf("début de la compression...\n");

        IFS ifs = compresseImage(fichierEntree, pas, RBsize);
        encodeIFS(fichierIFS, ifs);

        freeIFS(ifs);
    }


    printf("\n==================\n");
    printf("=  décompression =\n");
    printf("==================\n");

    int nbIter = 200;
    printf("nbIter :\n> ");
    scanf("%d", &nbIter);

    double scale = 1;
    printf("facteur d'agrandissement :\n> ");
    scanf("%lf", &scale);

    char fichierSortie[100];
    printf("image de sortie pour la décompression (en .bmp):\n> ");
    scanf("%s", fichierSortie);

    printf("début de la décopression...\n");

    IFS alt = decodeIFS(fichierIFS, scale);

    Image reconstruite = decompresseImage(alt.fs, alt.RBsize, alt.largeur, alt.hauteur, alt.nbCanaux, nbIter);
    sauveFichier(reconstruite, fichierSortie);

    freeImage(&reconstruite);
    freeIFS(alt);

    printf("fin.\n");
}
