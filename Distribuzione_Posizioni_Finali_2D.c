#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>


//Il seguente codice permette di studiare la distribuzione della posizione finale di una particella in cammino aleatorio, o "dell'ubriaco".
#define passi 100
#define rip 10000000



//fa ridere questa struct con un solo elemento, non trovate?
struct Point{ int x; int y;};  
struct Point S;
FILE *fp;


int main(){

  long long int seed, i, j, ercontatore, ercontatore2, g;
  long long int **lamedia;
  double estrazione;
  lamedia = (long long int**)calloc( passi + 1, sizeof( long long int ) );
  for(i = 0; i < passi+1; i++){
    lamedia[i] = (long long int*)calloc(passi+1, sizeof( long long int) ); }

  fp = fopen("3drandom.dat", "w");

  // variabili utili per la generazione di numeri aleatori 
  seed = time(0);
  srand48(seed);
  printf("Benvenuto nel piu' bel simulatore di camminata del nuovo secolo! Corpo di mille balene camminiamo, aaaarrrrgh \n");
 
  //ciclo for esterno fa ripartire il random walk da zero, poco efficiente da migliorare in seguito
  for( g = 0; g < rip; g++){
    S.x = 0;
    S.y = 0;
    //ciclo for interno, simula un random walk
  for(i=0; i<passi; i++){
   
    estrazione=(double) lrand48()/RAND_MAX;
    if (estrazione < 0.25){ S.x = S.x - 1; }
    else if ( estrazione > 0.25 && estrazione < 0.5 ) { S.x = S.x + 1; }
    else if ( estrazione > 0.5 && estrazione < 0.75 ) { S.y = S.y + 1; }
    else if ( estrazione > 0.75) {S.y = S.y - 1; }
  
    
  }
  //la variabile "ercontatore" permette di salvare la posizione finale in un array senza avere elementi i-esimi negativi.
if((S.x%2) != 0 ){
      S.x = S.x - 1; }
  if((S.y%2) != 0 ){
      S.y = S.y - 1; }
  ercontatore = (S.x + passi)/2;
  ercontatore2 = (S.y + passi)/2;
 
  lamedia[ercontatore][ercontatore2] += 1;

  }

  //Stampo i dati
   printf("\n\nTerminato programma, apri gnuplot per osservare i tuoi dati! \n\n");
    for( i = 0; i < passi + 1 ; i++ ) {
	       for( j = 0; j < passi +1 ; j++ ) {
		   if(lamedia[i][j] != 0 ){
		     fprintf(fp,"%lld %lld %lf\n", 2*i-passi, 2*j-passi,(double)lamedia[i][j]/(double)rip);}
		   }}
	  
	     free(lamedia);
	   
	     fclose(fp);

	}
	     
