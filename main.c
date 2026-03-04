#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "compress.h"
#include "decompress.h"

int main(int argc, char *argv[]){
    int input_pocet = 0;
    int output_pocet = 0;
    int block_size_pocet = 0;
    int max_diff_pocet = 0;
    char *vstupni_soubor = NULL;
    char *vystupni_soubor = NULL;
    int velikost_bloku = 0;
    int max_rozdil = -1;

    if (argc < 2)   //kdyby jsem to tady nemel tak segmentation fault
    {
        printf("Wrong parametrs.\n");
        return 1;
    }
    

    if (strcmp(argv[1], "compress") != 0 && strcmp(argv[1], "decompress") != 0)
    {
        printf("Wrong first parameter, First parameter must compress or decompres.\n");
        return 1;
    }

    if (strcmp(argv[1], "compress") == 0)
    {
        if (argc != 10)
        {
            printf("Wrong count of parametres!\n");
            return 1;
        }
    }

    if (strcmp(argv[1], "decompress") == 0)    
    {
        if (argc != 6)
        {
            printf("Wrong count of parametres!\n");
            return 1;
        }
    }

    for (int i = 2; i < argc; i++)
    {
        if (strcmp(argv[i], "--input") == 0)
        {
            input_pocet ++;
            if (input_pocet > 1)
            {
                printf("Parametr --input provided multiple times\n");
                return 1;
            }
            if (i+1 >= argc)
            {
                printf("Missing value after --input\n");
                return 1;
            }
            if (vstupni_soubor == NULL)
            {
                vstupni_soubor = argv[++i];
            }
        }
        else if (strcmp(argv[i], "--output") == 0)
        {
            output_pocet ++;
            if (output_pocet > 1)
            {
                printf("Parametr --output provided multiple times\n");
                return 1;
            }
            if (i+1 >= argc)
            {
                printf("Missing value after --output\n");
                return 1;
            }
            if (vystupni_soubor == NULL)
            {
                vystupni_soubor = argv[++i];
            }
        }
        else if (strcmp(argv[i], "--block-size") == 0)
        {
            block_size_pocet ++;
            if (block_size_pocet > 1)
            {
                printf("Parametr --block-size provided multiple times\n");
                return 1;
            }
            if (i+1 >= argc)
            {
                printf("Missing value after --block-size\n");
                return 1;
            }
            velikost_bloku = atoi(argv[++i]);
        }
        else if (strcmp(argv[i], "--max-diff") == 0)
        {
            max_diff_pocet ++;
            if (max_diff_pocet > 1)
            {
                printf("Parametr --max-diff provided multiple times\n");
                return 1;
            }
            if (i+1 >= argc)
            {
                printf("Missing value after --max-diff\n");
                return 1;
            }
            max_rozdil = atoi(argv[++i]);
        }  
        else
        {
            printf("Wrong parameter, unknown parameter: %s\n", argv[i]);
            return 1;
        }
    }         
    //po sem

    if (strcmp(argv[1], "compress") == 0)
    {
        if (vstupni_soubor == NULL || vystupni_soubor == NULL || velikost_bloku <= 0 || max_rozdil < 0)
        {
            printf("Wrong parameters.\n");
            return 1;
        }
        return komprese(vstupni_soubor, vystupni_soubor, velikost_bloku, max_rozdil);
    }

    if (strcmp(argv[1], "decompress") == 0)
    {
        if (vstupni_soubor == NULL || vystupni_soubor == NULL)
        {
            printf("Input or output are not provided.\n");
            return 1;
        }
        return dekomprese(vstupni_soubor, vystupni_soubor);
    }
    
    return 0;
}