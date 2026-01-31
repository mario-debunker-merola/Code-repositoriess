#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

//Define
#define L 80
#define passiperciclo 2000
#define numcicli 500


//Array Globali
int vicinoplus[L];
int vicinominus[L];
double distanzequadro[passiperciclo][L*L];
double distanzemediequadro[numcicli][passiperciclo];
double distanzemediequadrosuncicli[passiperciclo];
struct reticolo { int presenza[L][L]; int etichetta[L*L]; } reticolo;
struct pos { int x[L*L]; int y[L*L]; } posiniziale, distanze, pos;

//Dichiarazione Funzioni
void startingcondition(void);
void bordo(void);
void StartReticolo(void);
void UpdateReticolo(void);
void DistanzeMedieCiclo(void);

//Variabili Globali
int seed = 53784;
int tempo = 0;
int nparticelle = 0;
int ciclo = 0;
double rho = 0.1;
FILE * rp; 

int main() {
  rp = fopen("datigas.dat","w+");

  if(rp == NULL) {
    printf("ERRORE! IMPOSSIBILE APRIRE IL FILE\n");
    exit(EXIT_FAILURE);
  }
  
  bordo();

  for(rho = 0.1; rho < 0.9; rho += 0.1) {
    printf("Valore di rho => %lf\n",rho);
  for(ciclo = 0; ciclo < numcicli; ciclo++) {
    srand48(seed+ciclo*ciclo);
    //printf("\n\nINIZIO CICLO NUMERO %d\n", ciclo);
  startingcondition();

  StartReticolo();  
  for(int i = 0; i < passiperciclo; i++) {
    UpdateReticolo();
    DistanzeMedieCiclo();
    
  }

  }

  for(tempo = 0; tempo < passiperciclo; tempo++) {
  for(ciclo = 0; ciclo < numcicli; ciclo++){
    distanzemediequadrosuncicli[tempo] += distanzemediequadro[ciclo][tempo];
  }
  }

  for(tempo = 10; tempo < passiperciclo; tempo++){
    distanzemediequadrosuncicli[tempo] = (distanzemediequadrosuncicli[tempo])/(numcicli);
    //printf("distanze medie sul tempo %d => %lf\n", tempo+1, distanzemediequadrosuncicli[tempo]);
    //printf("coeff => %lf\n", (distanzemediequadrosuncicli[tempo]/(4*(tempo+1))) );
    fprintf(rp,"%d %lf\n", tempo+1, (distanzemediequadrosuncicli[tempo]/(4*(tempo+1))) );
  }


  }
}











/////////////////////////////Funzioni//////////////
void startingcondition(void) {
  tempo = 0;
  nparticelle = 0;
    
  for(int i = 0; i < L*L; i ++) {
    posiniziale.x[i] = 0;
    posiniziale.y[i] = 0;
    pos.x[i] = 0;
    pos.y[i] = 0;
    distanze.x[i] = 0;
    distanze.y[i] = 0;
    reticolo.etichetta[i] = i;
  }

  for(int k = 0; k < passiperciclo; k++) {
  for(int i = 0; i < L*L; i ++) {
    distanzequadro[k][i] = 0;
  }
  }

    
  for(int k = 0; k < L; k ++) {
    for(int i = 0; i < L; i ++) {
      reticolo.presenza[k][i] = 0;
    }
  }
}

////////////////////////////////////////////////////
void bordo(void) {
  
  for (int i = 0; i < L; i ++) {
    vicinoplus[i] = i + 1;
    vicinominus[i] = i - 1;
  }
  vicinoplus[L - 1] = 0;
  vicinominus[0] = L - 1;
}

//////////////////////////////////////////////////////
void StartReticolo(void) {
  double random = 0;
  
  for(int k = 0; k < L; k ++) {
    for(int i = 0; i < L; i ++) {
      random = (double) lrand48() / RAND_MAX;
      
      //printf("generatore particelle => %lf\n\n", random);
      
      if(random < rho) {
	reticolo.presenza[i][k] = 1;
	pos.x[ reticolo.etichetta[nparticelle] ] = i;
	pos.y[ reticolo.etichetta[nparticelle] ] = k;
	posiniziale.x[ reticolo.etichetta[nparticelle] ] = i;
	posiniziale.y[ reticolo.etichetta[nparticelle] ] = k;
	//printf("%d %d\n", posiniziale.x[ reticolo.etichetta[nparticelle] ], posiniziale.y[ reticolo.etichetta[nparticelle] ]);
	nparticelle += 1;
      } else {
	reticolo.presenza[i][k] = 0;
      }
    
    }
  }
  
}

//////////////////////////////////////////////////////
void UpdateReticolo(void) {
  double random = 0;
  int particell = 0;

  for(particell = 0; particell < nparticelle; particell++) {

    if( reticolo.presenza[ pos.x[ particell ] ][ pos.y[ particell ] ] == 1 ) {
	random = (double) lrand48() / RAND_MAX;
	//printf("random = %lf\n", random);

	if( (0 < random) && (random < 0.25) ) {
	    
	  if (reticolo.presenza[vicinoplus[ pos.x[particell] ]][ pos.y[particell] ] != 1)  {
	  reticolo.presenza[ vicinoplus[ pos.x[particell] ] ] [ pos.y[particell] ] = 1;
	  reticolo.presenza[ pos.x[particell] ][ pos.y[particell] ] = 0;
	  pos.x[ particell ] = vicinoplus[ pos.x[ particell ] ];
	  distanze.x[ reticolo.etichetta[particell]  ] ++;
	}
			    
    } else if ( ( 0.25 < random) && (random < 0.50) ) {
	      
      if ( (reticolo.presenza[ pos.x[particell] ][vicinominus[ pos.y[particell] ]] != 1) ) {
	reticolo.presenza[ pos.x[particell] ][vicinominus[ pos.y[particell] ]] = 1;
	reticolo.presenza[ pos.x[particell] ][ pos.y[particell] ] = 0;
	pos.y[ particell ] = vicinominus[ pos.y[ particell ] ];
	distanze.y[ reticolo.etichetta[particell] ] --;
      }

    } else if(  (0.50 < random) && (random < 0.75) ) {
      if (reticolo.presenza[ pos.x[particell] ][vicinoplus[ pos.y[particell] ]] != 1) {
      reticolo.presenza[ pos.x[particell] ][vicinoplus[ pos.y[particell] ]] = 1;
      reticolo.presenza[ pos.x[particell] ][ pos.y[particell] ] = 0;
      pos.y[ particell ] = vicinoplus[ pos.y[ particell ] ];
      distanze.y[ reticolo.etichetta[particell] ] ++;
    }

  } else if  ( (0.75 < random) && (random <= 1) ) {
    if (reticolo.presenza[vicinominus[ pos.x[particell] ]][ pos.y[particell] ] != 1) {
      reticolo.presenza[vicinominus[ pos.x[particell] ]][ pos.y[particell] ] = 1;
      reticolo.presenza[ pos.x[particell] ][ pos.y[particell] ] = 0;
      pos.x[ particell ] = vicinominus[ pos.x[ particell ] ];
      distanze.x[ reticolo.etichetta[particell] ] --;
    }
  }


      }
  }

  tempo += 1;
}

///////////////////////////////////////////////////////

void DistanzeMedieCiclo (void) {
  int particell = 0;
  double sumtemp = 0;
  
  for(particell = 0; particell < nparticelle; particell++) {
    distanzequadro[tempo][particell] = ( distanze.x[ reticolo.etichetta[particell] ] ) * ( distanze.x[ reticolo.etichetta[particell] ] ) + ( distanze.y[ reticolo.etichetta[particell] ] ) * ( distanze.y[ reticolo.etichetta[particell] ] );
    // printf(" Distanze al tempo %d => %lf \n", tempo, distanzequadro[tempo][particell]);
    // printf("Posizione particella %d => %d %d\n", particell, pos.x[ particell ], pos.y[ particell ]);
  }


  for(particell = 0; particell < nparticelle; particell++) {
    sumtemp += distanzequadro[tempo][particell];
  }
  distanzemediequadro[ciclo][tempo] = (sumtemp)/(nparticelle);
  // printf("Posizione Media al tempo %d delle due partic => %lf\n", tempo, ( distanzequadro[tempo][0]+distanzequadro[tempo][1] )/2 );
  //printf("Posizione Media al tempo %d nel modo gene => %lf\n\n", tempo, distanzemediequadro[ciclo][tempo]);



}
