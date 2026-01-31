#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define GM 39.478
#define dt 0.001
#define mua 0.003
#define mub 0.00517
//struct
struct Point {double x0; double deltaX; double y0; double deltaY; double xnew;double ynew;double v0x; double v0y; double deltaVx; double deltaVy; double vNewX; double vNewY;double dx; double dy; double x0b; double deltaXb; double y0b; double deltaYb; double xnewb;double ynewb;double v0xb; double v0yb; double deltaVxb; double deltaVyb; double vNewXb; double vNewYb;};

//funzione
void pianeti(struct Point Pn);


//variabili globali :(
FILE *p, *pf;
double d, power, T, db, powerb, distanza, alza, alzab;
int steps;
int t;
struct Point Pn;
int main(){
  printf("Inserire il tempo di integrazione in anni:\n");
  scanf("%d", &t);
  //aggiungere controllo, se vogliamo, dell'effettivo intero

  //condizioni iniziali prese da file sul moodle
  Pn.x0 = 5;
  Pn.y0 = 0.;
  Pn.v0x = 0.;
  Pn.v0y = -1.5;
  Pn.x0b = 15.21;
  Pn.y0b = 0.;
  Pn.v0xb = 0.;
  Pn.v0yb = -1;

  //calcolo steps
  steps = t/dt;
  T = 0.0;
  p = fopen("orbite.dat","w+");
  pf = fopen("orbiteb.dat","w+");
  printf("Anni:%d\nPassetto:%lf\nSteps:%d\n", t, dt, steps);
  pianeti(Pn);
  fclose(p);
  fclose(pf);
}

/////////////////////////////////////////////////////////////////////////////
//funzioni
//integrazione planetaria
void pianeti(struct Point Pn) {

  for (int i = 0; i < steps; i++){
    T += dt;
    
    //posizione reciproca
    Pn.dx = Pn.x0 - Pn.x0b;
    Pn.dy = Pn.y0 - Pn.y0b;
    
    //distanza dal sole centrato in 0,0 dei pianeti
    d = sqrt((Pn.x0*Pn.x0) + (Pn.y0*Pn.y0));
    db = sqrt((Pn.x0b*Pn.x0b) + (Pn.y0b*Pn.y0b));

    //distanza dei due pianeti
    distanza = sqrt((Pn.x0-Pn.x0b)*(Pn.x0-Pn.x0b)+(Pn.y0-Pn.y0b)*(Pn.y0-Pn.y0b));
    //elevazioni alla terza generiche
    power = pow(d, 3);
    powerb = pow(db, 3);
    alza = pow(distanza, 3);
    
    //primo step runge kutta
    Pn.deltaX = Pn.v0x*dt;
    Pn.deltaXb = Pn.v0xb*dt;
    
    //secondo setep Runge Kutta
    Pn.deltaVx = -(GM*Pn.x0*dt)/(power) + (GM*mub*Pn.dx*dt)/(alza);
    Pn.deltaVxb =-(GM*Pn.x0b*dt)/(powerb) - (GM*mua*Pn.dx*dt)/(alza);
    
    //ancora
    Pn.deltaY = Pn.v0y*dt;
    Pn.deltaYb = Pn.v0yb*dt;
    
    //di nuovo
    Pn.deltaVy = -(GM*Pn.y0*dt)/(power) - (GM*mub*Pn.dy*dt)/(alza);
    Pn.deltaVyb = -(GM*Pn.y0b*dt)/(powerb) - (GM*mua*Pn.dy*dt)/(alza);


    printf("***************INTEGRAZIONE NUMERO %d******************\nCoordinata X = %lf\tCoordinata Y =%lf\nVelocita X = %lf\tVelocita Y = %lf\n\n", i, Pn.x0, Pn.y0, Pn.v0x, Pn.v0y);
    fprintf(p,"%lf %lf %lf %lf %lf\n",Pn.x0, Pn.y0,Pn.v0x, Pn.v0y, T);
    fprintf(pf,"%lf %lf %lf %lf\n",Pn.x0b, Pn.y0b,Pn.v0xb, Pn.v0yb);
    //calcolo posizione su x
    Pn.xnew = Pn.x0 + Pn.v0x*dt + 0.5*Pn.deltaVx*dt;
    Pn.xnewb = Pn.x0b + Pn.v0xb*dt + 0.5*Pn.deltaVxb*dt;
    
    //calcolo velocita su x
    Pn.vNewX = Pn.v0x - dt*((GM*Pn.x0 + 0.5*Pn.deltaX*GM)/power) + (GM*mub*Pn.dx*dt)/(alza);
    Pn.vNewXb = Pn.v0xb - dt*((GM*Pn.x0b + 0.5*Pn.deltaXb*GM)/powerb) - (GM*mua*Pn.dx*dt)/(alza);
    //posizione y
    Pn.ynew = Pn.y0 + Pn.v0y*dt + 0.5*Pn.deltaVy*dt;
    Pn.ynewb = Pn.y0b + Pn.v0yb*dt + 0.5*Pn.deltaVyb*dt;

    //velocita y
    Pn.vNewY = Pn.v0y - dt*((GM*Pn.y0 + 0.5*Pn.deltaY*GM)/power) + (GM*mub*Pn.dy*dt)/(alza);
    Pn.vNewYb = Pn.v0yb - dt*((GM*Pn.y0b + 0.5*Pn.deltaYb*GM)/powerb) - (GM*mua*Pn.dy*dt)/(alza);

    //si riparte a reiterare
    Pn.x0 = Pn.xnew;
    Pn.x0b = Pn.xnewb;
   
    Pn.v0x = Pn.vNewX;
    Pn.v0xb = Pn.vNewXb;
     
    Pn.y0 = Pn.ynew;
    Pn.y0b = Pn.ynewb;
    
    Pn.v0y = Pn.vNewY;
    Pn.v0yb = Pn.vNewYb;}
  }
//////////////////////////////////////////////////////////////
