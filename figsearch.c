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
      fprintf(stderr, "Invalid\n");
      return 1;
    }
    fprintf(stdout,"Napoveda: ve stejnem adresar vytvorte soubor obrazel.txt\n");
    return 0;
  }

  if (argc == 3){
    if(strcmp(argv[1], "test") != 0 && strcmp(argv[1], "hline") != 0 && strcmp(argv[1], "vline") != 0 && strcmp(argv[1], "square") != 0){
      fprintf(stderr, "Invalid\n");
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
  fprintf(stderr, "Invalid\n");
  return 1;
  }

  if(fscanf(soubor", "%d %d", &bmp->radek, &bmp->sloupec) != 2 || bmp->radek <= 0 || bmp->sloupec <= 0){
   fclose(soubor);
  fprintf(stderr, "Invalid\n");
  return 1;
  }

  size_t velikost_matice = (size_t)bmp->radek * bmp->sloupec;
  bmp->data = malloc(velikost_matice * sizeof(int));
  if(bmp->data == NULL){
  fclose(soubor);
  fprintf(stderr, "Invalid\n");
  return 1;
}
for (size_t i = 0; i < velikost_matice; i++) {
    if (fscanf(soubor, "%d", &bmp->data[i]) != 1 || (bmp->data[i] != 0 && bmp->data[i] != 1)) {
        free(bmp->data);
        fclose(soubor);
        return 1;
    }
}

char navic;
if (fscanf(soubor, " %c", &navic) == 1) {
    free(bmp->data);
    fclose(soubor);
    return 1;
}

fclose(soubor);
  return 0;
}

int main(int argc, char *argv[]){
  if(validuj_argument(argc, argv) != 0){
    return 1;
  }

  if(argc == 2) return 0;
 
  Bitmapa bmp = {0,0,NULL};
  if (nacti_bitmapu(argv[2], &bmp) != 0) {
        fprintf(stderr, "Invalid\n");
        return 1;
    }

  if (strcmp(argv[1], "test") == 0) {
      printf("Valid\n");
  }

  free(bmp.data);

  return 0;
}
