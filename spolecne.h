#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

struct TGA
{
    unsigned char id_delka;
    unsigned char typ_barev;
    unsigned char typ_obrazku;
    unsigned short zacatek_barev;
    unsigned short delka_barev;
    unsigned char hloubka_barev;
    unsigned short x_zacatak;
    unsigned short y_origin;
    unsigned short T_sirka;
    unsigned short T_vyska;
    unsigned char bity_pixel;
    unsigned char popis;
};

struct JBK
{
    char magic[3];
    unsigned short J_sirka;
    unsigned short J_vyska;
    unsigned char velikost_bloku;
    unsigned char max_rozdil;
    unsigned int pocet_sekvenci;
};

struct Pixel
{
    unsigned char r;
    unsigned char g;
    unsigned char b;
};

struct Poradi
{
    struct Pixel pixel;
    unsigned char delka;
};

static inline int pixel_diff(struct Pixel a, struct Pixel b)
{
    return abs(a.r - b.r) + abs(a.g - b.g) + abs(a.b - b.b);
}