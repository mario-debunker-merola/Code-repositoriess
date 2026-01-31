//Salve, questo rozzo programma consente di studiare e graficare in due dimensioni le caotiche orbite di tre pianeti, A, B, C, che si orbitano intorno. Buon divertimento.



#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#define GM 39.478
#define dt 0.01
#define mua 0.003
#define mub 0.00517
#define muc 0.023
//struct
struct Point {double x0; double deltaX; double y0; double deltaY; double xnew;double ynew;double v0x; double v0y; double deltaVx; double deltaVy; double vNewX; double vNewY;double dx; double dy; double x0b; double deltaXb; double y0b; double deltaYb; double xnewb;double ynewb;double v0xb; double v0yb; double deltaVxb; double deltaVyb; double vNewXb; double vNewYb; double x0c; double deltaXc; double y0c; double deltaYc; double xnewc;double ynewc;double v0xc; double v0yc; double deltaVxc; double deltaVyc; double vNewXc; double vNewYc;double dxac; double dyac; double dxbc; double dybc;};

//funzione
void pianeti(struct Point Pn);
double terzo( double x);


//variabili globali :(
FILE *p, *pf, *bc;
double da, T, db, dc, distanza, trattoac, interstiziobc;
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
  Pn.x0c = 20.21;
  Pn.y0c = 0.;
  Pn.v0xc = 0.;
  Pn.v0yc = -1;

  //calcolo steps
  steps = t/dt;
  T = 0.0;
  p = fopen("orbite.dat","w+");
  pf = fopen("orbiteb.dat","w+");
  bc = fopen("orbitec.dat","w+");
  printf("Anni:%d\nPassetto:%lf\nSteps:%d\n", t, dt, steps);
  pianeti(Pn);
  fclose(p);
  fclose(pf);
  fclose(bc);
}

/////////////////////////////////////////////////////////////////////////////
//funzioni
//integrazione planetaria
void pianeti(struct Point Pn) {

  for (int i = 0; i < steps; i++){
    T += dt;
    
    //posizione reciproca di A, B, C
    Pn.dx = Pn.x0 - Pn.x0b;
    Pn.dy = Pn.y0 - Pn.y0b;
    Pn.dxac = Pn.x0 - Pn.x0c;
    Pn.dyac = Pn.y0 - Pn.y0c;
    Pn.dxbc = Pn.x0b - Pn.x0c;
    Pn.dybc = Pn.y0b - Pn.y0c;
    
    //distanza dal sole centrato in 0,0 dei pianeti
    da = sqrt((Pn.x0*Pn.x0) + (Pn.y0*Pn.y0));
    db = sqrt((Pn.x0b*Pn.x0b) + (Pn.y0b*Pn.y0b));
    dc = sqrt((Pn.x0c*Pn.x0c) + (Pn.y0c*Pn.y0c));

    //distanza ab
    distanza = sqrt((Pn.x0-Pn.x0b)*(Pn.x0-Pn.x0b)+(Pn.y0-Pn.y0b)*(Pn.y0-Pn.y0b));
    //distanza ac
    trattoac = sqrt((Pn.x0-Pn.x0c)*(Pn.x0-Pn.x0c)+(Pn.y0-Pn.y0c)*(Pn.y0-Pn.y0c));
    //distanza bc
    interstiziobc = sqrt((Pn.x0c-Pn.x0b)*(Pn.x0c-Pn.x0b)+(Pn.y0c-Pn.y0b)*(Pn.y0c-Pn.y0b));
    //elevazioni alla terza generiche
    terzo(da);
    terzo(db);
    terzo(dc);
    terzo(distanza);
    terzo(trattoac);
    terzo(interstiziobc);
    
    //primo step runge kutta
    Pn.deltaX = Pn.v0x*dt;
    Pn.deltaXb = Pn.v0xb*dt;
    Pn.deltaXc = Pn.v0xc*dt; 
    //secondo setep Runge Kutta
    Pn.deltaVx = -(GM*Pn.x0*dt)/(da) + (GM*mub*Pn.dx*dt)/(distanza) + (GM*muc*Pn.dxac*dt)/(trattoac);
    Pn.deltaVxb =-(GM*Pn.x0b*dt)/(db) - (GM*mua*Pn.dx*dt)/(distanza) + (GM*muc*Pn.dxbc*dt)/(interstiziobc) ;
    Pn.deltaVxc =-(GM*Pn.x0c*dt)/(dc) - (GM*mua*Pn.dxac*dt)/(trattoac) +(GM*mub*Pn.dxbc*dt)/(interstiziobc) ;
    
    //ancora
    Pn.deltaY = Pn.v0y*dt;
    Pn.deltaYb = Pn.v0yb*dt;
    Pn.deltaYc = Pn.v0yc*dt;
    
    //di nuovo
    Pn.deltaVy = -(GM*Pn.y0*dt)/(da) - (GM*mub*Pn.dy*dt)/(distanza) +(GM*muc*Pn.dyac*dt)/(trattoac) ;
    Pn.deltaVyb = -(GM*Pn.y0b*dt)/(db) - (GM*mua*Pn.dy*dt)/(distanza) + (GM*muc*Pn.dybc*dt)/(interstiziobc) ;
    Pn.deltaVyc =-(GM*Pn.y0c*dt)/(dc) - (GM*mua*Pn.dyac*dt)/(trattoac) +(GM*mub*Pn.dybc*dt)/(interstiziobc) ;

    printf("***************INTEGRAZIONE NUMERO %d******************\nCoordinata X = %lf\tCoordinata Y =%lf\nVelocita X = %lf\tVelocita Y = %lf\n\n", i, Pn.x0, Pn.y0, Pn.v0x, Pn.v0y);
    
    fprintf(p,"%lf %lf %lf %lf %lf\n",Pn.x0, Pn.y0,Pn.v0x, Pn.v0y, T);
    fprintf(pf,"%lf %lf %lf %lf\n",Pn.x0b, Pn.y0b,Pn.v0xb, Pn.v0yb);
    fprintf(bc,"%lf %lf %lf %lf\n",Pn.x0c, Pn.y0c,Pn.v0xc, Pn.v0yc);
    //calcolo posizione su x
    Pn.xnew = Pn.x0 + Pn.v0x*dt + 0.5*Pn.deltaVx*dt;
    Pn.xnewb = Pn.x0b + Pn.v0xb*dt + 0.5*Pn.deltaVxb*dt;
    Pn.xnewc = Pn.x0c + Pn.v0xc*dt + 0.5*Pn.deltaVxc*dt;
    
    //calcolo velocita su x
    Pn.vNewX = Pn.v0x - dt*((GM*Pn.x0 + 0.5*Pn.deltaX*GM)/da) + (GM*mub*Pn.dx*dt)/(distanza) +(GM*muc*Pn.dxac*dt)/(trattoac);
    Pn.vNewXb = Pn.v0xb - dt*((GM*Pn.x0b + 0.5*Pn.deltaXb*GM)/db) - (GM*mua*Pn.dx*dt)/(distanza) + (GM*muc*Pn.dxbc*dt)/(interstiziobc) ;
    Pn.vNewXc = Pn.v0xc - dt*((GM*Pn.x0c + 0.5*Pn.deltaXc*GM)/dc) - (GM*mua*Pn.dxac*dt)/(trattoac)  + (GM*mub*Pn.dxbc*dt)/(interstiziobc);

    
    //posizione y
    Pn.ynew = Pn.y0 + Pn.v0y*dt + 0.5*Pn.deltaVy*dt;
    Pn.ynewb = Pn.y0b + Pn.v0yb*dt + 0.5*Pn.deltaVyb*dt;
    Pn.ynewc = Pn.y0c + Pn.v0yc*dt + 0.5*Pn.deltaVyc*dt;

    //velocita y
    Pn.vNewY = Pn.v0y - dt*((GM*Pn.y0 + 0.5*Pn.deltaY*GM)/da) + (GM*mub*Pn.dy*dt)/(distanza) +(GM*muc*Pn.dyac*dt)/(trattoac);
    Pn.vNewYb = Pn.v0yb - dt*((GM*Pn.y0b + 0.5*Pn.deltaYb*GM)/db) -(GM*mua*Pn.dy*dt)/(distanza) + (GM*muc*Pn.dybc*dt)/(interstiziobc) ;
    Pn.vNewYc = Pn.v0yc - dt*((GM*Pn.y0c + 0.5*Pn.deltaYc*GM)/dc) - (GM*mua*Pn.dyac*dt)/(trattoac)  + (GM*mub*Pn.dybc*dt)/(interstiziobc);
    //si riparte a reiterare
    Pn.x0 = Pn.xnew;
    Pn.x0b = Pn.xnewb;
    Pn.x0c = Pn.xnewc;
   
    Pn.v0x = Pn.vNewX;
    Pn.v0xb = Pn.vNewXb;
    Pn.v0xc = Pn.vNewXc;
     
    Pn.y0 = Pn.ynew;
    Pn.y0b = Pn.ynewb;
    Pn.y0c = Pn.ynewc;
    
    Pn.v0y = Pn.vNewY;
    Pn.v0yb = Pn.vNewYb;
    Pn.v0yc = Pn.vNewYc;

  }
}
////////////////////////////////////////////////////////////

double terzo( double x){
  x = pow(x, 3);
  printf("terzo = %lf\n", x);
  return(x);
}
  
