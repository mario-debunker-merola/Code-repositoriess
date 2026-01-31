#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

//DICHIARAZIONE FUNZIONI
void Euler(double x, double v, double t);
void EulerCromer(double x, double v, double t);
void Centralpoint(double x, double v, double t);
void Halfstep(double x, double v, double t);
void Eulermistake(double x, double v, double t);

//DICHIARAZIONE VARIABILI GLOBALI
double x0, v0, w2, dt, x, v, T, t, E0;
int n;
FILE *pf;

//MAIN
int main () {
  int c;
 printf("Benvenuto. Questo programma realizza l'integrazione numerica con vari ed allettanti metodi.\n Premi 1 per usufruire del metodo di Eulero\n Premi 2 per usufruire del metodo di Eulero-Cromer\n Premi 3 per usufruire del metodo del Punto centrale\n Premi 4 per usufruire del metodo del Mezzo Passo\n Premi 5 per usufruire del metodo di Eulero ma con l'aggiunta di un piccolo errore\n");
  scanf("%d", &c);
  
  if ( c < 1 || c > 5 ) {
    do {
    printf("Numero non valido.\n Riprova: ");
    scanf("%d", &c); } while( c < 1 || c > 5 );
  }
    
  printf("Seleziona l'intervallo di tempo T: ");
  scanf("%lf", &T);

   if ( T < 0 ) {
    do {
    printf("Il tempo non può essere negativo.\n Riprova: ");
    scanf("%lf", &T); } while( T < 0 );
  }
   
  printf("Seleziona l'intervallo di tempo dt: ");
  scanf("%lf", &dt);

    if ( dt < 0 ) {
    do {
    printf("Il tempo non può essere negativo.\n Riprova: ");
    scanf("%lf", &dt); } while( dt < 0 );
  }


  //Condizioni iniziali del moto
  x0 = 1.0;
  v0 = 2.0;
  w2 = 5.0;
  t = 0.0;
  n = (int) (T/dt);
  E0 = (v0*v0+w2*w2*x0*x0)/2;
printf("#T %lf  #w2 %lf  #dt %lf  #v0 %lf  #x0 %lf  #n %d\n", T, w2, dt, v0, x0, n);

  x = x0;
  v = v0;
  printf("%lf %lf %lf\n", t, x, v);


  if(c == 1){
    Euler(x, v, t);
  } else if(c == 2) {
    EulerCromer(x, v, t);
  } else if (c == 3) {
    Centralpoint(x, v, t);
  } else if (c == 4) {
    Halfstep(x, v, t);
  } else if (c == 5) {
    Eulermistake(x, v, t);
  }

  
}


/////////////////////////////FUNZIONI//////////////////////////////////////////

void Euler(double x, double v, double t) {
    pf = fopen("dati_eulero.dat","w+");

  for(int i = 0; i < n; i++) {
    double vs, Et;
    vs = v - w2*x*dt;
    x = x + v*dt;
    Et = (vs*vs+w2*w2*x*x)/2;
    t += dt;
    v = vs;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, x, v, (Et-E0)/E0);
  }
  
  fclose(pf);
}

/////////////////////////////////////////////////////////////////////////7

void EulerCromer(double x, double v, double t) {
    pf = fopen("dati_eulerocromer.dat","w+");
  
  for(int i = 0; i < n; i++) {
    double vs, Et;
    vs = v - w2*x*dt;
    v = vs;
    x = x + v*dt;
    Et = (vs*vs+w2*w2*x*x)/2;
    t += dt;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, x, v, (Et-E0)/E0);
  }
  
  fclose(pf);
}

////////////////////////////////////////////////////////////////////////

void Centralpoint(double x, double v, double t) {
    pf = fopen("dati_centralpoint.dat","w+");
  
  for(int i = 0; i < n; i++) {
    double vs, Et;
    vs = v - w2*x*dt;
    x = x + ((v+vs)/2)*dt;
    v = vs;
    Et = (vs*vs+w2*w2*x*x)/2;
    t += dt;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, x, v, (Et-E0)/E0);
  }
  
  fclose(pf);
}

//////////////////////////////////////////////////////////////////////////

void Halfstep(double x, double v, double t) {
    pf = fopen("dati_halfstep.dat","w+");

    v = v - 0.5*w2*x*dt;
  for(int i = 0; i < n; i++) {
    double vs, Et;
    vs = v - w2*x*dt;
    x = x + v*dt;
    Et = (vs*vs+w2*w2*x*x)/2;
    t += dt;
    v = vs;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, x, v, (Et-E0)/E0);
  }
  
  fclose(pf);
}

//////////////////////////////////////////////////////////////////////////

void Eulermistake(double x, double v, double t) {
    int random;
    
    pf = fopen("dati_euleromistake.dat","w+");
    
    srand48(time(NULL));
    random = lrand48() % n;
    printf("random = %d\n", random);

    
  for(int i = 0; i < n; i++) {
    double vs, Et;
    
    vs = v - w2*x*dt;
    x = x + v*dt;

      if(random == i) {
      x += x/10;    
    }
      
    Et = (vs*vs+w2*w2*x*x)/2;
    t += dt;
    v = vs;
    fprintf(pf, "%lf  %lf  %lf  %lf\n", t, x, v, (Et-E0)/E0);
  }
  
  fclose(pf);
}
