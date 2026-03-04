#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "spolecne.h"
#include "decompress.h"

int dekomprese(const char *vstupni_soubor, const char *vystupni_soubor){
    FILE *vstup = fopen(vstupni_soubor, "rb");
    if (vstup == NULL)
    {
        printf("Cant't open input file.\n");
        return 1;
    }
        
    struct JBK jbk_hlavicka;        //nacitani z binarniho souboru
    fread(jbk_hlavicka.magic, 1, 3, vstup);
    fread(&jbk_hlavicka.J_sirka, 2, 1, vstup);
    fread(&jbk_hlavicka.J_vyska, 2, 1, vstup);
    fread(&jbk_hlavicka.velikost_bloku, 1, 1, vstup);
    fread(&jbk_hlavicka.max_rozdil, 1, 1, vstup);
    fread(&jbk_hlavicka.pocet_sekvenci, 4, 1, vstup);

    if (strncmp(jbk_hlavicka.magic, "JBK", 3) != 0)     //kontrola jestli ma bin. soubor JBK hlavicku
    {
        printf("Error, something is wrong with JBK hlavickou.\n");
        fclose(vstup);
        return 1;
    }

    struct Poradi *sekvence = malloc(jbk_hlavicka.pocet_sekvenci * sizeof(struct Poradi));      //alokace pro sekvence k dekompresi
    if (sekvence == NULL)
    {
        printf("Decompres, wrong allocation of memory (sekvence).\n");
        fclose(vstup);
        return 1;
    }
        
    for (unsigned int i = 0; i < jbk_hlavicka.pocet_sekvenci; i++)      //cteni sekvenci s barvou a uklladani  do pole 
    {
        fread(&sekvence[i].pixel.r, 1, 1, vstup);
        fread(&sekvence[i].pixel.g, 1, 1, vstup);
        fread(&sekvence[i].pixel.b, 1, 1, vstup);
        fread(&sekvence[i].delka, 1, 1, vstup);
    }

    int pocet_pixelu = jbk_hlavicka.J_sirka * jbk_hlavicka.J_vyska;
    struct Pixel *pixely = malloc(pocet_pixelu * sizeof(struct Pixel));     //alokace pro skvence pixelu  k dekompresi
    if (pixely == NULL)
    {
        printf("Wrong allocation of memory.\n");
        free(sekvence);
        fclose(vstup);
        return 1;
    }

    unsigned int pocet_sekvenci = 0;
    for (int by = 0; by < jbk_hlavicka.J_vyska; by += jbk_hlavicka.velikost_bloku)      //prochazi kazdy blok 
    {
        for (int bx = 0; bx < jbk_hlavicka.J_sirka; bx += jbk_hlavicka.velikost_bloku)
        {
            int vyplneno = 0;
            int pocet_v_bloku = jbk_hlavicka.velikost_bloku * jbk_hlavicka.velikost_bloku;

            while (vyplneno < pocet_v_bloku)
            {
                if (pocet_sekvenci >= jbk_hlavicka.pocet_sekvenci) 
                {
                    printf("Not enough sequences.\n");
                    free(sekvence);
                    free(pixely);
                    fclose(vstup);
                    return 1;
                }

                struct Poradi aktualni_sekvence = sekvence[pocet_sekvenci++];

                if (vyplneno + aktualni_sekvence.delka > pocet_v_bloku) 
                {
                    printf("Error, sequence overflowed block.\n");
                    free(sekvence);
                    free(pixely);
                    fclose(vstup);
                    return 1;
                }

                for (int i = 0; i < aktualni_sekvence.delka; i++)
                {
                    int x = vyplneno % jbk_hlavicka.velikost_bloku;
                    int y = vyplneno / jbk_hlavicka.velikost_bloku;

                    int px = bx + x;
                    int py = by + y;

                    pixely[py * jbk_hlavicka.J_sirka + px] = aktualni_sekvence.pixel;
                    vyplneno++;
                }
            }
        }
    }
        
    FILE *vystup = fopen(vystupni_soubor, "wb");
    if (vystup == NULL)
    {
        printf("Cant't open output file.\n");
        free(sekvence);
        free(pixely);
        fclose(vstup);
        return 1;
    }

    struct TGA tga = {0};       //vytvoreni hlavicky ,typ, rozmery, barve a orientaci
    tga.typ_obrazku = 2;
    tga.T_sirka = jbk_hlavicka.J_sirka;
    tga.T_vyska = jbk_hlavicka.J_vyska;
    tga.bity_pixel = 24;
    tga.popis = 0x20;

    unsigned char nula = 0;
    unsigned short nula16 = 0;
    fwrite(&nula, 1, 1, vystup);
    fwrite(&nula, 1, 1, vystup);
    unsigned char typ = 2;
    fwrite(&typ, 1, 1, vystup);
    fwrite(&nula16, 2, 1, vystup);
    fwrite(&nula16, 2, 1, vystup);
    fwrite(&nula, 1, 1, vystup);
    fwrite(&nula16, 2, 1, vystup);
    fwrite(&nula16, 2, 1, vystup);
    fwrite(&tga.T_sirka, 2, 1, vystup);
    fwrite(&tga.T_vyska, 2, 1, vystup);
    unsigned char bity_pixel = 24;
    fwrite(&bity_pixel, 1, 1, vystup);
    unsigned char popis = 0x20;
    fwrite(&popis, 1, 1, vystup);

    for (int i = 0; i < pocet_pixelu; i++)      //zapisovani pixelu do souboru
    {
        unsigned char bgr[3] = {
            pixely[i].b,
            pixely[i].g,
            pixely[i].r
        };
        fwrite(bgr, 1, 3, vystup);
    }

    free(sekvence);
    free(pixely);
    fclose(vstup);
    fclose(vystup);
    
    return 0;
}