#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define rip 2000
#define L 2*rip

int main(){
  FILE *fp;
  int seed;
  int i, j, regola;
  char C[L], CP[L];
  seed = time(0);
  srand48(seed);
  fp = fopen("life.dat","w+");
  for( i = 0; i < L; i++){
    
    C[i] = 0;
    CP[i] = 0;}
 
  
  C[(int)L/2] = 1;
  printf("Prego, inserisci una tra le regola 90 e 150 del *mitico* Wolfram per decidere come far evolvere i nostri automi\nRegola:");
  scanf("%d", &regola);

  //Inizio i cicli di evoluzione del mio automa
  for (i = 0; i < rip ; i++ ){

    
  for( j = 0; j < L ; j++){

    //Stampo sul file solo i siti con le cellule vive
     if( CP[j] == 1 ){
      fprintf(fp,"%d %d\n", j - (int)L/2, i);}
     
     //Non tengo conto del bordo, ma e' semplice implementare delle condizioni periodiche
     if( j != 0 && j != L-1){

       //Scelgo la regola con cui far evolvere il mio automa
       if( regola == 150 ) {
	 CP[j] = (C[j-1] ^ C[j+1]) ^ C[j];}
       else if ( regola == 90 ) {
	 CP[j] = C[j-1] ^ C[j+1]; }

       //Messaggio di errore
       else { printf("Dai ma che regola hai messo\n");}
	 
     }
  }

  //Ricomincio l'iterazione
  for( j = 0; j < L; j ++){
    C[j] = CP[j]; }
  }


  

  printf("Bene, ora che e' tutto pronto puoi andare ad osservare i risultati su gnuplot!\n");
  fclose(fp);
}
