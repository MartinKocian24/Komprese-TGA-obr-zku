#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "spolecne.h"
#include "compress.h"

int komprese(const char *vstupni_soubor, const char *vystupni_soubor, int velikost_bloku, int max_rozdil){
        
    FILE *vstup = fopen(vstupni_soubor, "rb");
    if (vstup == NULL)
    {
        printf("Cant't open input file.\n");
        return 1;
    }

    struct TGA hlavicka;            //cteni hlavicky
    fread(&hlavicka.id_delka, 1, 1, vstup);
    fread(&hlavicka.typ_barev, 1, 1, vstup);
    fread(&hlavicka.typ_obrazku, 1, 1, vstup);
    fread(&hlavicka.zacatek_barev, 2, 1, vstup);
    fread(&hlavicka.delka_barev, 2, 1, vstup);
    fread(&hlavicka.hloubka_barev, 1, 1, vstup);
    fread(&hlavicka.x_zacatak, 2, 1, vstup);
    fread(&hlavicka.y_origin, 2, 1, vstup);
    fread(&hlavicka.T_sirka, 2, 1, vstup);
    fread(&hlavicka.T_vyska, 2, 1, vstup);
    fread(&hlavicka.bity_pixel, 1, 1, vstup);
    fread(&hlavicka.popis, 1, 1, vstup);

    if (hlavicka.typ_obrazku != 2 || hlavicka.bity_pixel != 24)        
    {
        printf("Wrong TGA format\n");
        fclose(vstup);
        return 1;
    }

    if (hlavicka.id_delka > 0)      //cteni dat na spravnem miste
    {
        fseek(vstup, hlavicka.id_delka, SEEK_CUR);
    }

    if (hlavicka.T_vyska % velikost_bloku != 0 || hlavicka.T_sirka % velikost_bloku != 0)
    {
        printf("Error, height and width must be a multiiple of block size.\n");
        fclose(vstup);
        return 1;
    }

    int pocet_pixelu = hlavicka.T_sirka * hlavicka.T_vyska;
    struct Pixel *pixely = malloc(pocet_pixelu * sizeof(struct Pixel));     //alokace pro pixely
    if (pixely == NULL)
    {
        printf("Wrong allocation of memory.\n");
        fclose(vstup);
        return 1;
    }

    for (int i = 0; i < pocet_pixelu; i++)      //nacita pixely z TGA
    {
        unsigned char bgr[3];
        if (fread(bgr, 1, 3, vstup) != 3)
        {
            printf("Can't read pixels from input file.\n");
            free(pixely);
            fclose(vstup);
            return 1;
        }

        pixely[i].r = bgr[2];
        pixely[i].g = bgr[1];
        pixely[i].b = bgr[0];
    }

    if ((hlavicka.popis & 0x20) == 0)       //otoceni
    {
        for (int y = 0; y < hlavicka.T_vyska / 2; y++)
        {
            for (int x = 0; x < hlavicka.T_sirka; x++)
            {
                int vrch = y * hlavicka.T_sirka + x;
                int spodek = (hlavicka.T_vyska - 1 - y) * hlavicka.T_sirka + x;

                struct Pixel prohozeni = pixely[vrch];
                pixely[vrch] = pixely[spodek];
                pixely[spodek] = prohozeni;
            }   
        }
    }
        
    struct Poradi *sekvence = malloc(pocet_pixelu * sizeof(struct Poradi));     //alokuje bloky stejne barvy
    if (sekvence == NULL) 
    {
        printf("Wrong allocation of memory for sequences.\n");
        free(pixely);
        fclose(vstup);
        return 1;
    }

    int pocet_sekvenci = 0;

    for (int by = 0; by < hlavicka.T_vyska; by += velikost_bloku)           //prochazi bloky, zjistuje ktere pixely jsou stejne a uklada je do sekvence
    {
        for (int bx = 0; bx < hlavicka.T_sirka; bx += velikost_bloku)
        {
            struct Pixel prvni_pixel;
            int pocet = 0;
            int prvni = 1;

            for (int y = 0; y < velikost_bloku; y++)
            {
                for (int x = 0; x < velikost_bloku; x++)
                {
                    int px = bx + x;
                    int py = by + y;
                    int i = (py * hlavicka.T_sirka) + px;
                    struct Pixel p = pixely[i];

                    if (prvni) 
                    {
                        prvni_pixel = p; 
                        pocet = 1;
                        prvni = 0;
                    }
                    else if (pixel_diff(p, prvni_pixel) <= max_rozdil)
                    {
                        if (pocet == 255) 
                        {
                            sekvence[pocet_sekvenci].pixel = prvni_pixel;
                            sekvence[pocet_sekvenci].delka = pocet;
                            pocet_sekvenci++;
                            prvni_pixel = p;
                            pocet = 1;
                        } 
                        else 
                        {
                            pocet++;
                        }
                    } 
                    else
                    {
                        sekvence[pocet_sekvenci].pixel = prvni_pixel;
                        sekvence[pocet_sekvenci].delka = pocet;
                        prvni_pixel = p;
                        pocet = 1;
                        pocet_sekvenci ++;
                    }
                }
            }
            sekvence[pocet_sekvenci].pixel = prvni_pixel;
            sekvence[pocet_sekvenci].delka = pocet;
            pocet_sekvenci ++;
        }
    }

    FILE *vystup = fopen(vystupni_soubor, "wb");        //soubor pro bin zapis
    if (vystup == NULL)
    {
        printf("Cant't open output file.\n");
        return 1;
    }

    struct JBK out;         //informace o obrazku a komresi a  
    memcpy(out.magic, "JBK", 3);
    out.J_sirka = hlavicka.T_sirka;
    out.J_vyska = hlavicka.T_vyska;
    out.velikost_bloku = velikost_bloku;
    out.max_rozdil = max_rozdil;
    out.pocet_sekvenci = pocet_sekvenci;

    fwrite(out.magic, 1, 3, vystup);
    fwrite(&out.J_sirka, 2, 1, vystup);
    fwrite(&out.J_vyska, 2, 1, vystup);
    fwrite(&out.velikost_bloku, 1, 1, vystup);
    fwrite(&out.max_rozdil, 1, 1, vystup);
    fwrite(&out.pocet_sekvenci, 4, 1, vystup);

    for (int i = 0; i < pocet_sekvenci; i++)        //zapisovani sekvenci pixelu pro pozdejsi dekompresi
    {
        fwrite(&sekvence[i].pixel.r, 1, 1, vystup);
        fwrite(&sekvence[i].pixel.g, 1, 1, vystup);
        fwrite(&sekvence[i].pixel.b, 1, 1, vystup);
        fwrite(&sekvence[i].delka, 1, 1, vystup);
    }

    int puvodni_byty = hlavicka.T_sirka * hlavicka.T_vyska * 3;
    int zakomprimovane_byty = 13 + (pocet_sekvenci * 4);
    float podil = (zakomprimovane_byty * 100.0) / puvodni_byty;

    printf("Count of bytes of all pixels of the original image: %d bytes.\n", puvodni_byty);
    printf("Count of compressed bytes in the output file: %d bytes.\n", zakomprimovane_byty);
    printf("Percentage average between original bytes and compressed bytes: %.1f %%\n", podil);

    free(sekvence);
    free(pixely);
    fclose(vstup);
    fclose(vystup);

    return 0;
}