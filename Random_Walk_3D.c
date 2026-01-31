//Salve, questo codice implementa il random walk su tre dimensioni.



#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define steps 100000

struct Point{ int x; int y; int z;};  
struct Point S;
FILE *fp;
int main(){

  int seed, j, i, estrazione;
  seed = time(0);
  srand48(seed);
  printf("Benvenuto nel piu' bel simulatore di camminata del nuovo secolo! Corpo di mille balene camminiamo, aaaarrrrgh \n");

  

  fp = fopen("random.dat", "w+");
  S.x=0;
  S.y=0;
  S.z=0;
  
  j = 0;
  for(i = 0; i < steps; i++){


    estrazione=lrand48()%6;


    fprintf(fp,"%d %d %d %d\n", S.x, S.y, S.z, j);


     if (estrazione==0){S.x=S.x-1;}
    else if (estrazione == 1){S.x=S.x+1;}
    else if (estrazione == 3){S.y=S.y-1;}
    else if (estrazione == 2){S.y=S.y+1;}
    else if (estrazione == 4){S.z=S.z-1;}
    else if (estrazione == 5){S.z=S.z+1;}
    

    j = j + 1;
    
  }
 
 
   fclose(fp);}
