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

//nacteni a alokovace matice + kontrola spravnosti formatu
int nacti_bitmapu(const char *nazev_souboru, Bitmapa *bmp){
  FILE *soubor = fopen(nazev_souboru, "r");
  if(soubor == NULL){
  return 1;
  }

  if(fscanf(soubor, "%d %d", &bmp->radek, &bmp->sloupec) != 2 || bmp->radek <= 0 || bmp->sloupec <= 0){
   fclose(soubor);
  return 1;
  }

  size_t velikost_matice = (size_t)bmp->radek * bmp->sloupec;
  bmp->data = malloc(velikost_matice * sizeof(int));
  if(bmp->data == NULL){
  fclose(soubor);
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

void najdi_hline(const Bitmapa *bmp){
  int max_delka = 0;
  Bod start = {0, 0};
  Bod konec = {0, 0};

  for(int r = 0; r < bmp->radek; r++){
    int aktualni_delka = 0;
    Bod aktualni_start = {r, 0};

    for(int c = 0; c < bmp->sloupec; c++){
      int pixel = bmp->data[r * bmp->sloupec + c];

      if(pixel == 1){
        if(aktualni_delka == 0){
          aktualni_start.radek = r;
          aktualni_start.sloupec = c;
        }
        aktualni_delka++;

        if(aktualni_delka > max_delka){
          max_delka = aktualni_delka;
          start = aktualni_start;
          konec.radek = r;
          konec.sloupec = c;
        }
      }
      else{
        aktualni_delka = 0;
      }
    }
  }

    if(max_delka == 0){
      printf("Not found\n");
    }
    else{
      printf("%d %d %d %d\n", start.radek, start.sloupec, konec.radek, konec.sloupec);
    }
  }

void najdi_vline(const Bitmapa *bmp){
  int max_delka = 0;
  Bod start = {0, 0};
  Bod konec = {0, 0};

  for(int r = 0; r < bmp->radek; r++){
    for(int c = 0; c < bmp->sloupec; c++){
      if(bmp->data[r * bmp->sloupec + c] == 1 && (r == 0 || bmp->data[(r - 1) * bmp->sloupec + c] == 0)){

        int sup = r;
        while(sup < bmp->radek && bmp->data[sup * bmp->sloupec + c] == 1){
          sup++;
        }
        int delka = sup - r;

        if(delka > max_delka){
          max_delka = delka;
          start.radek = r;
          start.sloupec = c;
          konec.radek = sup - 1;
          konec.sloupec = c;
        }
      }
    }
  }

  if(max_delka == 0){
    printf("Not found\n");
  }
  else{
    printf("%d %d %d %d\n", start.radek, start.sloupec, konec.radek, konec.sloupec);
  }
}

void najdi_ctverec(const Bitmapa *bmp){
  int max_strana = 0;
  Bod start = {0, 0};
  Bod konec = {0, 0};

  for(int r = 0; r < bmp->radek; r++){
    if(bmp->radek - r <= max_strana) break;

    for(int c = 0; c < bmp->sloupec; c++){
      if(bmp->sloupec - c <= max_strana) break;
      if(bmp->data[r * bmp->sloupec + c] == 0) continue;

      int vpravo = 0;
      while(c + vpravo < bmp->sloupec && bmp->data[r * bmp->sloupec + (c + vpravo)] == 1){
        vpravo++;
      }
      int dolu = 0;
      while(c + dolu < bmp->sloupec && bmp->data[r * bmp->sloupec + (c + dolu)] == 1){
        dolu++;
      }

      int max_mozna = (vpravo < dolu) ? vpravo : dolu;

      for(int len = max_mozna; len > max_strana; len--){
        int r2 = r + len - 1;
        int c2 = c + len - 1;
        int je_platny = 1;

        for(int j = c; j <= c2; j++){
          if(bmp->data[r * bmp->sloupec + j] == 0 || bmp->data[r2 * bmp->sloupec + j] == 0){
            je_platny = 0;
            break;
          }
        }

        if(je_platny == 1){
          for(int i = r; i <= r2; i++){
            if(bmp->data[i * bmp->sloupec + c] == 0 || bmp->data[i * bmp->sloupec + c2] == 0){
              je_platny = 0;
              break;
            }
          }
        }

        if(je_platny == 1){
          max_strana = len;
          start.radek = r;
          start.sloupec = c;
          konec.radek = r2;
          konec.sloupec = c2;
          break;
        }
      }
    }
  }

  if(max_strana == 0){
    printf("Not found\n");
  }
  else{
    printf("%d %d %d %d\n", start.radek, start.sloupec, konec.radek, konec.sloupec);
  }
}


int main(int argc, char *argv[]){
  if(validuj_argument(argc, argv) != 0){
    return 1;
  }

  if(argc == 2) return 0;
 
  Bitmapa bmp = {0,0,NULL};
  if (nacti_bitmapu(argv[2], &bmp) != 0){
        fprintf(stderr, "Invalid\n");
        return 1;
    }

  if(strcmp(argv[1], "test") == 0){
      printf("Valid\n");
  }
  if(strcmp(argv[1], "hline") == 0){
    najdi_hline(&bmp);
  }
  if(strcmp(argv[1], "vline") == 0){
    najdi_vline(&bmp);
  }
  if(strcmp(argv[1], "square") == 0){
    najdi_ctverec(&bmp);
  }

  free(bmp.data);
  return 0;
}
