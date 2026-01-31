#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>


//Il seguente codice permette di studiare la distribuzione della posizione finale di una particella in cammino aleatorio, o "dell'ubriaco".
#define passi 10000
#define rip 10000.



//fa ridere questa struct con un solo elemento, non trovate?
struct Point{ int x;};  
struct Point S;
FILE *fp;


int main(){

  int seed, y, ercontatore;
  double *lamedia, estrazione;

  // variabili utili per la generazione di numeri aleatori 
  seed = time(0);
  srand48(seed);
  printf("Benvenuto nel piu' bel simulatore di camminata del nuovo secolo! Corpo di mille balene camminiamo, aaaarrrrgh \n");

  
  //inizializzo il file per salvare i dati da studiare e l'array che li contiene
  fp = fopen("random.dat", "w+");
  lamedia = calloc(passi, sizeof(double));
  if(lamedia == NULL){
    printf("ERROREEEEEEEEEEEEEEEEEEEEEEEEEEEEE\n");
    exit(EXIT_FAILURE); }

  //ciclo for esterno fa ripartire il random walk da zero, poco efficiente da migliorare in seguito
  for(int g = 0; g < rip; g++){
    S.x = 0;
    //ciclo for interno, simula un random walk
  for(y=0; y<passi; y++){
   
    estrazione=(double) lrand48()/RAND_MAX;
    if (estrazione < 0.5){S.x=S.x-1;}
    else (estrazione > 0.5){S.x=S.x+1;}
  
    
  }
  //la variabile "ercontatore" permette di salvare la posizione finale in un array senza avere elementi i-esimi negativi.
  ercontatore = (S.x + passi)/2.; 
 lamedia[ercontatore]++;
  }

  //Stampo i dati
  printf("\n\nTerminato programma \n\n");
  for(int k = 0; k<passi; k++) {
    fprintf(fp," %lf %d\n", lamedia[k], 2*k - passi);
    printf("Ho finito %lf volte in posizione: %d\n", lamedia[k], 2*k - passi);
  }
  //Liberate la calloc mi raccomando, chiudete i file di testo
  free(lamedia);
  fclose(fp);
}
