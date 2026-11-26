#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct {
  int radek;
  int sloupec;
} Bod;

typedef struct {
  int radek;
  int sloupec;
  int *data;
} Bitmapa;

//validace argumentu pred zjistenim pozadavku hledani
int validuj_argument(int argc, char *argv[]){
  if(argc == 2){
    if(strcmp(argv[1], "--help") != 0){
      fprintf(stderr, "Neplatny pocet argumentu.\n");
      return 1;
    }
    fprintf(stdout,"Napoveda: ve stejnem adresar vytvorte soubor obrazel.txt\n");
    return 0;
  }

  if (argc == 3){
    if(strcmp(argv[1], "test") != 0 && strcmp(argv[1], "hline") != 0 && strcmp(argv[1], "vline") != 0 && strcmp(argv[1], "square") != 0){
      fprintf(stderr, "Neplatny cil vyhledani\n");
      return 1;
    }
    return 0;
  }


  fprintf(stderr, "Neplatny pocet argumentu\n");
  return 1;
}

int nacti_bitmapu(const char *nazev_souboru, Bitmapa *bmp){
  FILE *soubor = fopen(nazev_souboru, "r");
  if(soubor == NULL){
  fprintf(stderr, "Soubor se nepodarilo otevrit\n");
  return 1;
  }

  if(fscanf(soubor", "%d %d", &bmp->radek, &bmp->sloupec) != 2 || bmp->radek <= 0 || bmp->sloupec <= 0){
   fclose(soubor);
  fprintf(stderr, "Neplatny rozmer matice\n");
  return 1;
  }

  size_t velikost_matice = (size_t)bmp->radek * bmp->sloupec;
  bmp->data = malloc(velikost_matice * sizeof(int));
  if(bmp->data == NULL){
  fclose(soubor);
  fprintf(stderr, "Nedostatek pameti\n");
  return 1;
}

  return 0;
}

int main(){


  return 0;
}
