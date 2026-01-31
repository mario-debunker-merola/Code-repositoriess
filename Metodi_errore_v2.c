#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

//DICHIARAZIONE STRUCT
struct Point {double x; double v;};

//DICHIARAZIONE FUNZIONI
void Euler(struct Point Pn);
void EulerCromer(struct Point Pn);
void Centralpoint(struct Point Pn);
void Halfstep(struct Point Pn);
void Eulermistake(struct Point Pn);
void VerletNA(struct Point Pn);
void VerletA(struct Point Pn);
void PredCor(struct Point Pn);
void RungeKutta(struct Point Pn);
double ReadDouble(char *Message);

//DICHIARAZIONE VARIABILI GLOBALI
double w2, dt, T, t, E0;
int n;
struct Point Pn;
FILE *pf, *rp;

//MAIN
int main () {

  //SCELTA METODO INTEGRAZIONE
  int c;
  printf("Benvenuto. Questo programma realizza l'integrazione numerica di un oscillatore armonico con vari ed allettanti metodi.\nPremi 1 per usufruire del metodo di Eulero\nPremi 2 per usufruire del metodo di Eulero-Cromer\nPremi 3 per usufruire del metodo del Punto centrale\nPremi 4 per usufruire del metodo del Mezzo Passo\nPremi 5 per usufruire del metodo di Eulero ma con l'aggiunta di un piccolo errore\nPremi 6 per usufruire del metodo di Verlet non autopartente\nPremi 7 per usufruire del metodo di Verlet autopartente\nPremi 8 per usufruire del metodo predizione e correzione\nPremi 9 per usufruire del metodo di Runge-Kutta al secondo ordine\nScegli: ");
scanf("%d", &c);
 
  if ( c < 1 || c > 9 ) {
    do {
    printf("Numero non valido.\n Riprova: ");
    scanf("%d", &c); } while( c < 1 || c > 9 );
  }
   

  //CONDIZIONI INIZIALI DEL MOTO
  /* Vengono richieste all'utente i valori iniziali per poter personalizzare il moto */
 
  T = ReadDouble("\nSeleziona l'intervallo di tempo T:");

  /* check positività tempo 1*/
   if ( T < 0 ) {
     do {  T = ReadDouble("Il tempo non può essere negativo.\n Riprova:");
     } while( T < 0 ); }

   
  dt = ReadDouble("Seleziona l'intervallo di tempo dt:");

   /* check positività tempo 2*/
   if ( dt < 0 ) {
    do { dt = ReadDouble("L'intervallo di tempo non può essere negativo.\n Riprova:");
    } while( dt < 0 ); }

   
  Pn.x = ReadDouble("Inserisci la posizione iniziale:");
  Pn.v = ReadDouble("Inserisci la velocità iniziale:");
  w2 = ReadDouble("Inserisci la pulsazione al quadrato:");

  /* Calcolo del numero di passi e dell'energia iniziale */
  n = (int) (T/dt + 0.5);
  E0 = (Pn.v*Pn.v + w2*Pn.x*Pn.x)/2;

  /* Il print successivo serve per assicurare all'utente una conferma delle sue scelte */
  printf("\nCondizioni Iniziali selezionate:\nTempo Totale (T) = %lf\nPulsazione Quadra (w^2) = %lf\nIntervallo di tempo (dt) = %lf\nVelocità Iniziale (v0) = %lf\nPosizione Iniziale (x0) = %lf\nNumero di passi (n) = %d\n", T, w2, dt, Pn.v, Pn.x, n);


  //SELEZIONE FUNZIONE
  if(c == 1){
    Euler(Pn);
  } else if(c == 2) {
    EulerCromer(Pn);
  } else if (c == 3) {
    Centralpoint(Pn);
  } else if (c == 4) {
    Halfstep(Pn);
  } else if (c == 5) {
    Eulermistake(Pn);
  } else if (c == 6) {
    VerletNA(Pn);
  } else if (c == 7) {
    VerletA(Pn);
  } else if (c == 8) {
    PredCor(Pn);
  } else if (c == 9) {
    RungeKutta(Pn);
  }
    

 
}


/////////////////////////////FUNZIONI//////////////////////////////////////////

void Euler(struct Point Pn) {
    double vtemp, Et;
    // pf = fopen("dati_eulero.dat","w+");
    rp = fopen("stabilita_eulero.dat","w+");
    t = 0.0;
    for(int u = 0; u < 12; u++) {

      dt = dt*2;
      n =(int) (T/dt + 0.5 );
    printf("\nIntegro con il metodo di Eulero.\n");
  for(int i = 0; i < n; i++) {
   
    Et = (Pn.v*Pn.v + w2*Pn.x*Pn.x)/2;
    vtemp = Pn.v - w2*Pn.x*dt;
    Pn.x = Pn.x + Pn.v*dt;
    Pn.v = vtemp;
    // fprintf(pf, "%lf  %lf  %lf  %lf\n", t, Pn.x, Pn.v, (Et-E0)/E0);
    t += dt;
  }

  fprintf(rp, "%lf %lf\n", dt,  (Et-E0)/E0);
    }
    // fclose(pf);
  fclose(rp);
  printf("Successo. Chiusura del programma.\n");
}


/////////////////////////////////////////////////////////////////////////7

void EulerCromer(struct Point Pn) {
  double Et, vtemp;
  // pf = fopen("dati_eulerocromer.dat","w+");
    rp = fopen("stabilita_eulerocromer.dat","w+");
    t = 0.0;
    for(int j = 0; j < 14; j++) {

    dt = dt*2;
    n =(int) (T/dt + 0.5 );
    printf("\nIntegro con il metodo di Eulero-Cromer.\n");  

 for(int i = 0; i < n; i++) {
    Et = (Pn.v*Pn.v + w2*Pn.x*Pn.x)/2;
    vtemp = Pn.v - w2*Pn.x*dt;
    Pn.x = Pn.x + vtemp*dt;
    Pn.v = vtemp;
    //fprintf(pf, "%lf  %lf  %lf  %lf\n", t, Pn.x, Pn.v, (Et-E0)/E0);
    t += dt;
    
  }
  fprintf(rp, "%lf %lf\n", dt,  (Et-E0)/E0); }

  fclose(rp);
  //fclose(pf);
  printf("Successo. Chiusura del programma.\n");
}

////////////////////////////////////////////////////////////////////////

void Centralpoint(struct Point Pn) {
    pf = fopen("dati_centralpoint.dat","w+");

    t = 0.0;

    printf("\nIntegro con il metodo del Punto Centrale.\n");
  for(int i = 0; i < n; i++) {
    double vtemp, Et;
    vtemp = Pn.v - w2*Pn.x*dt;
    Pn.x = Pn.x + ((Pn.v + vtemp)/2)*dt;
    Pn.v = vtemp;
    Et = (Pn.v*Pn.v + w2*Pn.x*Pn.x)/2;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, Pn.x, Pn.v, (Et-E0)/E0);
    t += dt;
  }
 
  fclose(pf);
  printf("Successo. Chiusura del programma.\n");
}

//////////////////////////////////////////////////////////////////////////

void Halfstep(struct Point Pn) {
    pf = fopen("dati_halfstep.dat","w+");

    t = 0.0;    Pn.v = Pn.v - 0.5*w2*Pn.x*dt;
  for(int i = 0; i < n; i++) {
    double vtemp, Et;
    vtemp = Pn.v - w2*Pn.x*dt;
    Pn.x = Pn.x + Pn.v*dt;
    Et = (vtemp*vtemp + w2*Pn.x*Pn.x)/2;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, Pn.x, Pn.v, (Et-E0)/E0);
    t += dt;
    Pn.v = vtemp;
  }
 
  fclose(pf);
  printf("Successo. Chiusura del programma.\n");
}

//////////////////////////////////////////////////////////////////////////

void Eulermistake(struct Point Pn) {
    int random;
   
    pf = fopen("dati_euleromistake.dat","w+");
   
    t = 0.0;

    printf("\nIntegro con il metodo di Eulero, ma con un errore, per testarne l'instabilità.\n");
    srand48(time(NULL));
    random = lrand48() % n;
   
  for(int i = 0; i < n; i++) {
    double vtemp, Et;
   
    vtemp = Pn.v - w2*Pn.x*dt;
    Pn.x = Pn.x + Pn.v*dt;

    if(random == i) {
      Pn.x += Pn.x/10;    
    }
     
    Et = (vtemp*vtemp + w2*Pn.x*Pn.x)/2;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, Pn.x, Pn.v, (Et-E0)/E0);
    t += dt;
    Pn.v = vtemp;
  }
 
  fclose(pf);
  printf("Successo. Chiusura del programma.\n");
}



/////////////////////////////////////////////////////////////////////////////

void VerletNA(struct Point Pn) {
  double Et, x0, x2;
    pf = fopen("dati_verletNA.dat","w+");
   
    t = 0.0;
    
    printf("\nIntegro con il metodo di Verlet non autopartente.\n");
    x0 = Pn.x - Pn.v*dt;
  for(int i = 0; i < n; i++) {
  
    x2 = 2*Pn.x - x0 - w2*Pn.x*dt*dt;
    Pn.v = (Pn.x - x0)/(2*dt);
    x0 = Pn.x;
    Pn.x = x2;
    Et = (Pn.v*Pn.v + w2*Pn.x*Pn.x)/2;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, Pn.x, Pn.v, (Et-E0)/E0);
    t += dt;
  }
 
  fclose(pf);
  printf("Successo. Chiusura del programma.\n");
}

//////////////////////////////////////////////////////////////////////////////
void VerletA(struct Point Pn) {
    pf = fopen("dati_verletA.dat","w+");
    
    t = 0.0;
    
    printf("\nIntegro con il metodo di Verlet.\n");
  for(int i = 0; i < n; i++) {
    double Et, xtemp;
    
    xtemp = Pn.x;
    Pn.x = Pn.x + Pn.v*dt - w2*Pn.x*dt*dt*0.5;
    Pn.v = Pn.v - w2*xtemp*dt*0.5 - w2*Pn.x*dt*0.5;
    Et = (Pn.v*Pn.v + w2*w2*Pn.x*Pn.x)/2;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, Pn.x, Pn.v, (Et-E0)/E0);
    t += dt;
  }
 
  fclose(pf);
  printf("Successo. Chiusura del programma.\n");
}

/////////////////////////////////////////////////////////////////////////////
void PredCor(struct Point Pn) {
  double xtemp, xpred;
    pf = fopen("dati_predcor.dat","w+");
    
    t = 0.0;
    
    printf("\nIntegro con il metodo di Predizione e Correzione.\n");
    xtemp = Pn.x - Pn.v*dt;
  for(int i = 0; i < n; i++) {
    double Et, vtemp;

    xpred = xtemp + 2*Pn.v*dt;
    vtemp = Pn.v;
    Pn.v = Pn.v - 0.5*w2*xpred*dt - 0.5*Pn.x*w2*dt;
    xtemp = Pn.x;
    Pn.x = Pn.x + 0.5*Pn.v*dt + 0.5*vtemp*dt;
    Et = (Pn.v*Pn.v + w2*Pn.x*Pn.x)/2;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, Pn.x, Pn.v, (Et-E0)/E0);
    t += dt;
    
  }
 
  fclose(pf);
  printf("Successo. Chiusura del programma.\n");
}
////////////////////////////////////////////////////////////////////////////
void RungeKutta(struct Point Pn) {
  double Et;
  // pf = fopen("dati_rungekutta.dat","w+");
    rp = fopen("stabilita_rk.dat","w+");
    t = 0.0;
    
    for (int h = 0; h < 12; h++){
      dt = dt*2;
      n = (int) ((T/dt)+0.5);
      
    printf("\nIntegro con il metodo di Runge-Kutta al secondo ordine.\n");
  for(int i = 0; i < n; i++) {
    double DeltaX, DeltaV, xtemp, somma;
    
    Et = (Pn.v*Pn.v + w2*Pn.x*Pn.x)/2;
    DeltaX = Pn.v*dt;
    DeltaV = -w2*Pn.x*dt;
    
    xtemp = Pn.x;
    Pn.x = Pn.x + Pn.v*dt + 0.5*DeltaV*dt;
    somma = xtemp + 0.5*DeltaX;
    Pn.v = Pn.v - w2*somma*dt;
    
    //fprintf(pf, "%lf  %lf  %lf  %lf\n", t, Pn.x, Pn.v, (Et-E0)/E0);
    t += dt;
  }
  fprintf(rp, "%lf %.14lf\n", dt, (Et-E0)/E0);}
    
    fclose(rp);
    // fclose(pf);
  
  printf("Successo. Chiusura del programma.\n");
}


///////////////////////////////////////////////////////////////////////////
double ReadDouble(char *Message) {
  double input;

  printf("%s ", Message);
  fflush(stdout);
  scanf("%lg", &input);
 
  return (input);
}
