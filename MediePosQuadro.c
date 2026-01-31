#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define passi 10000
struct Point{ int x;};  
struct Point S;
FILE *fp;
int main(){

  int seed,j, estrazione, y;
  double *lamedia, quadro;
  seed = time(0);
  srand48(seed);
  printf("Benvenuto nel piu' bel simulatore di camminata del nuovo secolo! Corpo di mille balene camminiamo, aaaarrrrgh \n");

  

  fp = fopen("random.dat", "w+");
  lamedia = calloc(passi, sizeof(double));
  if(lamedia == NULL){
    printf("errore, ricontrolla\n");
    exit(EXIT_FAILURE); }

  for(int h = 0; h < passi; h++) {
    lamedia[h] = 0.;
   }
   printf("\t\tannullamento completato\n");
  for(int g = 0; g < 10000; g++){
    S.x = 0;
    j = 0;
  for(y=0; y<passi; y++){
     quadro = S.x * S.x;
    lamedia[y] += quadro;
    estrazione=lrand48()%2;
    if (estrazione==0){S.x=S.x-1;}
    else if (estrazione == 1){S.x=S.x+1;}
   
  
   
   

    j = j + 1;
    
  } }
  printf("*************************RESOCONTO FINALE***************************\n\n");
  for( int f = 0; f<passi; f++){
    fprintf(fp,"%lf %d\n",lamedia[f]/10000., f); }
  free(lamedia);
   fclose(fp);}
