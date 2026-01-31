#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define dim 8
#define MAX_ITER 20000
#define rip 10
#define morerip 1000

int creareticolo(double c);
void controllo(long long int** vec);
int cambiogiu(long long int** maccio);
int cambiod(long long int** maccio);

/*
int estesoN(long long int** maccio);
int estesoWE(long long int** maccio);
*/
int estesoTOT(long long int** maccio);

struct C { int nclust;};
struct C clust;

int a, b, i, j,k, m, t, check, cambiatore, flag, godo, totale1, totale2, totale, T, termina;
double dens, dens_media, probabilita;


int main(){
int seed = time(0);
long long int **reticolo;
 srand48(seed);

 for ( m = 0; m < morerip; m++){
   dens = 0;
   dens_media = 0;
   t = 0;
   probabilita = 0;
 while ( probabilita <= 0.5 ){
 dens = dens + 0.01;
 clust.nclust = 0;
 t++; 
 for( k = 0; k < rip; k++){

  
  reticolo = (long long int**)calloc( dim, sizeof(long long int));

  for(a = 0; a < dim; a++){

    reticolo[a] = (long long int*)calloc(dim, sizeof(long long int)); } 
  for(a = 0; a < dim; a++){
    
   for(b = 0; b < dim; b++){
     check = creareticolo(dens);
     if (check == 0){
       reticolo[a][b] = 0; }
     else {
       reticolo[a][b] = 1; } 
    
     
  
    }
    
  }

  //Stampo il primo reticolo  
  controllo(reticolo);
  /*   for(a = 0; a < dim; a++){
     printf("\n");
   for(b = 0; b < dim; b++){
     printf("%lld\t", reticolo[a][b]);
    }
   printf("\n\n");
  }
  */
   //Stampo il reticolo finale, nel quale verranno evidenziati i cluster connessi  
  // printf("\n\t\t\tRETICOLO NUOVO\n");

   
   j = 0;
  do {
     j++;
     cambiatore = 0;
   cambiatore += cambiogiu(reticolo);
   cambiatore += cambiod(reticolo);
  } while( (cambiatore != 0) && (j < MAX_ITER));
  //printf("\nCi ho messo %d passi\n", cambiatore);
  //Vediamo i cluster connessi

  totale = estesoTOT(reticolo);
  //Stampo la griglia finale  
  /* for(a = 0; a < dim; a++){
     printf("\n");

     for(b = 0; b < dim; b++){
     printf("%lld\t", reticolo[a][b]);

     }
     
   printf("\n\n");
   } 
   printf("Ho un totale di %d cluster esteso che tocca tutti e 4 i punti cardinali.\n", totale); */
  free(reticolo);
 }

 
 probabilita =(double) clust.nclust/rip;
 printf("Probabilita del ciclo %d = %lf. Valore di densita = %lf\n\n\n", t, probabilita, dens);
 
 if( probabilita >= 0.5 ) {
   printf("Ho trovato il mio valore di denscrit = %lf\n\n\n", dens); } 
 }
 dens_media += dens;}
 printf("Dopo %d ripetizioni il mio valore di densita' critico e' %lf\n",m, (double) dens_media/morerip); 
}


/////////////////////////////////////////////////
//crea reticolo genera aleatoriamente delle celle funzionanti e non
int creareticolo(double c){
  int i;
  double estrazione;
 

  estrazione = (double)lrand48()/RAND_MAX;
  //printf("estrazione = %lf\n\n", estrazione);
  if(estrazione < c ){
    i = 0; }
  else {
    i = 1; }

  //printf("Ecco i = %d\n\n", i);
  return i; }


/////////////////////////////////////////////////
//Qui etichetto le mie celle rotte
//Sto aggiungendo degli uno per dividere le particelle rotte, dal valore positivo, da quelle funzionanti, di valore 0

void controllo(long long int **vec){

  for(a = 0; a < dim; a++){
    for(b = 0; b < dim; b++){
      
      if( vec[a][b] == 0 ){
	vec[a][b] = (a+1) + dim*(b+1);
      }
      else {
	vec[a][b] = 0; }
    }
  }
}
//////////////////////////////////////////////////
//Queste due funzioni servono a rinominare i cluster connessi sotto stesse etichette
int cambiogiu(long long int **maccio){

  for( a = 0; a < dim; a ++){
     for(b = 0; b < dim; b++){
       if( maccio[a][b] != 0 ){
	 if( (a + 1) != dim ){ 
	 if( maccio[a][b] < maccio[a+1][b] && maccio[a+1][b] != 0) {
	   maccio[a+1][b] = maccio[a][b];
	   flag = 1;}
	 else if (maccio [a][b] > maccio[a+1][b] && maccio[a+1][b]!=0){
         maccio[a][b] = maccio[a+1][b];
	 flag = 1;}
	 } } } }
  return flag;
}

//////////////////////////////////////////////////
int cambiod(long long int **maccio){

  for( a = 0; a < dim; a ++){
     for(b = 0; b < dim; b++){
       if( maccio[a][b] != 0 ){
	 if( (b + 1) != dim ){ 
	 if( maccio[a][b] < maccio[a][b+1] && maccio[a][b+1] != 0) {
	   maccio[a][b+1] = maccio[a][b];
	   godo = 1;
	 }
	 else if (maccio[a][b] > maccio[a][b+1] && maccio[a][b+1] != 0) {
	   maccio[a][b] = maccio[a][b+1];
	   godo = 1;}
	 } } } }
 return godo;

}	

/////////////////////////////////////////////
int estesoTOT(long long int **maccio){
  int sicuro, sicuro2, est;
  sicuro = 0;
  sicuro2 = 0;
  est = 0;
  T = 0;
  totale1 = 0;
  totale2 = 0;
    for (a = 0; a < dim; a++){
      for(b = 0; b < dim; b++){
	if(maccio[0][a] != 0 && maccio [a][0] != 0){
	if( maccio[0][a] == maccio[dim-1][b] && maccio[0][a] != sicuro ){
	  // printf("Ho un cluster esteso! Il suo valore e' %lld\n", maccio[0][a]);
	  sicuro = maccio[0][a];
	  // printf ("sicuro = %d\n", sicuro);
	  totale1++;}
	if( maccio[a][0] == maccio[b][dim-1] && maccio[a][0] != sicuro2 ) {
	  //printf("Ho un cluster esteso! Il suo valore e' %lld\n", maccio[a][0]);
	  sicuro2 = maccio[a][0];
	  // printf ("sicuro2 = %d\n", sicuro2);
	  totale2++;}
	}
	if( (sicuro == sicuro2) && (sicuro + sicuro2) != 0 && est != sicuro){
	  //printf("Ho un cluster enorme, e' %d\n", sicuro);
	  est = sicuro;
	  T++;}
      }
	  
      
    
    }
    if ( totale1 != 0 || totale2 != 0 || T != 0 ){
      clust.nclust = clust.nclust + 1; }
    return T;
}
