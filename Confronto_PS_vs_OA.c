#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#define g 9.81
#define L 1

//STRUCT
struct Point {double x; double y;};

//VARIABILI GLOBALI
double TotalTime, t, dt, w2;
double *diff;
FILE *fp;
int steps;

struct Point OA;
struct Point PS;

//DICHIARAZIONE FUNZIONI
struct Point oscillatorRK (struct Point OA);
struct Point pendulumRK (struct Point PS);
double confronto (struct Point OA, struct Point PS);



int main(int argc, char *argv[]){

  //Check Argomenti
  if(argc != 6) {
    printf("Questo programma richiede i seguenti argomenti al main, in ordine:\nTempo Totale di Integrazione\nIntervallo di tempo discretizzato\nPosizione Iniziale\nVelocità Iniziale\nOmega quadro\n");
    exit(EXIT_FAILURE);
  }

  
  //Inizializzazione Argomenti
  TotalTime = atof (argv[1]);
  dt = atof (argv[2]);

  OA.x = atof (argv[3]);
  OA.y = atof (argv[4]);
  PS.x = atof (argv[3]);
  PS.y = atof (argv[4]);

  w2 = atof (argv[5]);

  t = 0.0;
  steps = (int) (TotalTime/dt + 0.5 );

  //Check File
  fp = fopen("confronto_posizioni.dat","w+");
  if(fp == NULL) {
    printf("LA CATASTROFE DI MANFREDONIA È ARRIVATA! IL FILE 'confronto_posizioni.dat' NON PUÒ ESSERE APERTO!!");
  }

  //Check Condizioni Iniziali
  printf("Condizioni Iniziali:\nTempo Totale = %lf, Intervallo di tempo dt = %lf, w2 = %lf\nPosIniz = %lf, VelIniz = %lf\n\nInizio l'integrazione numerica del pendolo e dell'oscillatore:\n", TotalTime, dt, w2, OA.x, PS.y);

  //Algoritmo di integrazione e confronto
  for(int i = 0; i <= steps; i++) {
    diff = (double *) malloc(steps * sizeof(double));
    diff[i] = confronto(OA, PS);
    //printf("Diff di traiettoria: %lf\n", diff[i]);

    fprintf(fp, "%lf %lf %lf %lf\n", t, OA.x, PS.x, diff[i]); 
	    
    OA = oscillatorRK(OA);

    PS = pendulumRK(PS);

    
  }
  fclose(fp);

  printf("Integrazione avvenuta con successo!\n");

}







///////////////////////////FUNZIONI//////////////////////////////////////

struct Point oscillatorRK (struct Point OA) {
    double DeltaX, DeltaV, xtemp;
    
    DeltaX = OA.y*dt;
    DeltaV = -w2*OA.x*dt;
    xtemp = OA.x;
    
    OA.x = OA.x + OA.y*dt + 0.5*DeltaV*dt;
    OA.y = OA.y - w2*(xtemp + 0.5*DeltaX)*dt;
    
    t += dt;

    return(OA);
  }


////////////////////////////////////////////////////////

 struct Point pendulumRK (struct Point PS) {
    double Deltalfa, Deltaomega, atemp;

    Deltalfa = PS.y*dt;
    Deltaomega = -(g/L)*sin(PS.x)*dt;
    atemp = PS.x;

    PS.x = PS.x + PS.y*dt + 0.5*Deltaomega*dt;
    PS.y = PS.y - (g/L)*sin(atemp + 0.5*Deltalfa)*dt;
    t += dt;

    return(PS);
}


////////////////////////////////////////////////////////

double confronto (struct Point OA, struct Point PS) {

  return( (OA.x - PS.x) ); 
}

////////////////////////////////////////////////////////////////////////
