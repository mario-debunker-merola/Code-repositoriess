#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

struct Point{ int x; int y;};  
struct Point S;
FILE *fp;
int main(){

  int seed,j, estrazione, y;
  seed = time(0);
  srand48(seed);
  printf("Benvenuto nel piu' bel simulatore di camminata del nuovo secolo! Corpo di mille balene camminiamo, aaaarrrrgh \n");

  

  fp = fopen("random.dat", "w+");
  S.x=0;
  S.y=0;
  j = 0;
  for(y=0; y<100000; y++){
    estrazione=lrand48()%4;
    if (estrazione==0){S.x=S.x-1;}
    else if (estrazione == 2){S.x=S.x+1;}
    else if (estrazione == 3){S.y=S.y-1;}
    else if (estrazione == 1){S.y=S.y+1;}
    fprintf(fp,"%d %d %d\n", S.x, S.y, j);

    j = j + 1;
    
  }
 
 
   fclose(fp);}
