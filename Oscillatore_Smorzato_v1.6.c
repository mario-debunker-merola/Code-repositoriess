#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#define omega2 3

//STRUCT
struct Point {double xold; double yold; double xnew; double y;};
struct Ampiezza {double Aold; double Anew; double Ai;};

//VARIABILI GLOBALI
double TotalTime, t, dt, x, v, x0, v0, timetofirstzero, Tmis, Et, E0, gam, tA, tAi, thAlf;
FILE *fp, *rp, *pn;
int steps, zeros, check, d;
struct Point Pn;
struct Ampiezza A;

//DICHIARAZIONE FUNZIONI
struct Point integrationRK (struct Point Pn);
struct Point smorzatoEC (struct Point Pn);
void period (struct Point Pn);
struct Ampiezza amplitude (struct Ampiezza A);
double linearinterpolation (int i);
void startingcondition (void);
void help (void);
void ERRORFILE (char *file_name);


int main(int argc, char *argv[]){
  
  //PRESA IN CARICO DEGLI ARGOMENTI
  TotalTime = atof (argv[1]);
  dt = atof (argv[2]);
  x0 = atof (argv[3]);
  v0 = atof (argv[4]);
  int c = atoi (argv[5]);
  int repeat = atoi (argv[6]);

  
   if ( argc != 7 ) {
     help();
    exit(EXIT_FAILURE);
  }
  
   if (repeat < 1) {
     printf("Il numero di ripetizioni deve essere un numero naturale maggiore di zero!\n");
     exit(EXIT_FAILURE);
   }
   
   //Apertura di file vari
  if(c == 1) {
     rp = fopen("stabilita_smorzato_ec.dat","w+");
     if(rp == NULL) {
       ERRORFILE("stabilita_smorzato_ec.dat");
     }
  } else if ( c == 2) {
     rp = fopen("stabilita_smorzato_rk.dat","w+");
      if(rp == NULL) {
      ERRORFILE("stabilita_smorzato_rk.dat");
     }
     
  } 
  

  gam = 0.5;
  
  for (int u = 1; u <= repeat; u++) {

    startingcondition();
    
       if ( c == 1 ) {
	 printf("\n\n\n\nInizio l'integrazione numero %d con il metodo di Eulero-Cromer\n", u);
	 fp = fopen("dati_oscillatoresmorzato_ec.dat","w+");
	


       if(fp == NULL) {
         ERRORFILE("dati_oscillatoresmorzato_ec.dat");  }
       

         pn = fopen("ampiezza.dat", "w+");
       if(pn == NULL) {
	      ERRORFILE("ampiezza.dat");}
       }    

       else if ( c == 2 ) {
	  printf("\n\n\n\nInizio l'integrazione numero %d con il metodo di Runge-Kutta\n", u);
	  fp = fopen("dati_oscillatoresmorzato_rk.dat","w+");
     
       if(fp == NULL) {
	      ERRORFILE("dati_oscillatoresmorzato_rk.dat"); }
       }

       
        pn = fopen("ampiezza.dat", "w+");
       if(pn == NULL) {
	      ERRORFILE("ampiezza.dat");
       }

       //INIZIO INTEGRAZIONE     
       printf("Tempo d'Integrazione = %lf, Intervallo di tempo discretizzato = %lf, Numero di passi = %d\na(0) = %lf, w(0) = %lf, E0 = %lf, gamma = %lf\n\n", TotalTime, dt, steps, Pn.xnew, Pn.y, E0, gam);     
  for(int i = 0; i <= steps; i++){
    
    if(Pn.yold*Pn.y < 0){
      fprintf(fp,"%lf %lf %lf %lf %lf\n", t, Pn.xnew, Pn.y, Et, A.Anew);
    } else {
      fprintf(fp,"%lf %lf %lf %lf\n", t, Pn.xnew, Pn.y, Et);
    }
  
    
      if( c == 1 ) {
	Pn = smorzatoEC(Pn);
      }

      if( c == 2 ) {
 	Pn = integrationRK(Pn);
    
      }
    
      
      Et = 0.5*Pn.y*Pn.y + 0.5*omega2*Pn.xnew*Pn.xnew;
      period(Pn);
      A = amplitude(A);
      
      if ( (A.Aold >= A.Ai/pow(2,d) ) && (A.Anew < A.Ai/pow(2,d)) ) {
	thAlf = linearinterpolation(i);
	if(d == 0) {thAlf = tAi;}
	fprintf(pn,"%lf %lf\n",thAlf, A.Ai/pow(2,d));
	d++;
      }
  
     

  }
 
  fclose(pn);
  printf("Ho finito l'integrazione numero %d\n", u);
 fprintf(rp, "%lf %lf %lf %lf\n", dt, (Et-E0)/E0, Tmis, gam);

   int k;
   if ( (zeros <= 2) && (k!=1) ) {
     printf("Ecco il valore di Gamma critico: %lf\n", gam);
     k = 1;
   }

   dt = dt*10;
   gam += 0.2;
  }

  fclose(rp);
    fclose(fp);

}

  

//////////////////////FUNZIONI//////////////////////

struct Point integrationRK (struct Point Pn) {
  double Deltax, Deltav;
  
  Deltax = Pn.y*dt;
  Deltav = (-omega2*Pn.xnew-gam*Pn.y)*dt;
  
  x = Pn.xnew + Pn.y*dt + 0.5*Deltav*dt;
  v = Pn.y - omega2*(Pn.xnew+ 0.5*Deltax)*dt - gam*(Pn.y + 0.5*Deltav)*dt; 
  t += dt;
  
  Pn.xold = Pn.xnew;
  Pn.xnew = x;
  Pn.yold = Pn.y;
  Pn.y = v;

  
  return(Pn);
}


//////////////////////////////////////////////////////////

struct Point smorzatoEC (struct Point Pn) {
 
    Pn.y = Pn.yold - omega2*Pn.xnew*dt - gam*Pn.yold*dt;
    x = Pn.xnew + Pn.y*dt;
    t += dt;
    Pn.xold = Pn.xnew;
    
    Pn.xnew = x;
    Pn.yold = Pn.y;


  return(Pn);
}

/////////////////////////////////////////////////////////

void period (struct Point Pn) {
  
  if( (Pn.xold*Pn.xnew < 0) ) {
    zeros += 1;

  if (zeros == 1) {
    timetofirstzero = t;
  }
  
  if ( (zeros % 2 == 1) && (zeros > 1) ) {
    Tmis = (t - timetofirstzero)/(zeros/2); 
  }

  }
    
}

//////////////////////////////////////////////////////////

struct Ampiezza amplitude (struct Ampiezza A) {

  if ( (Pn.yold*Pn.y < 0) && (check != 1) ) {
     A.Ai = fabs(Pn.xnew);
     A.Anew = A.Ai;
     tAi = t;
     check = 1;
  } else if( (Pn.yold*Pn.y < 0) && (check = 1) ) {
  A.Aold = A.Anew;
  A.Anew = fabs(Pn.xnew);
  tA = t;   
  }
    

 return(A); 
  
}


//////////////////////////////////////////////////////////

double linearinterpolation (int i) {
  double m, q;

  m = (A.Anew - A.Aold)/(dt*i - dt*(i-1));
  q = A.Anew - m*dt*i;

  thAlf = (A.Anew - q)/m;
  printf("%lf  %lf\n",A.Anew, thAlf);

  return(thAlf);
}

//////////////////////////////////////////////////////////

void startingcondition (void) {
  
    //CONDIZIONI INIZIALI DI INTEGRAZIONE
    t = 0.0;
    zeros = 0;
    d = 0;
    thAlf = 0;

    steps =(int) (TotalTime/dt + 0.5 );
    Pn.xnew = x0;
    Pn.y = v0;

    //CALCOLO DEL PERIODO ATTESO E DELL'ENERGIA
    E0 = 0.5*Pn.y*Pn.y + 0.5*omega2*Pn.xnew*Pn.xnew;
    Et = E0;

}

/////////////////////////////////////////////////////////

void help (void) {

  printf("Questo programma utilizza degli argomenti, da dare direttamente all'esecuzione, dopo il nome dell'eseguibile. In ordine:\nIl primo argomento e' il tempo totale di integrazione\nIl secondo argomento e' l'intervallo dt\nIl terzo argomento e' l'angolo iniziale\nIl quarto argomento e' la velocita' iniziale\nIl quinto argomento e' il metodo di integrazione (1 o 2)\nIl sesto argomento e' il numero di ripetizioni\n");

}


///////////////////////////////////////////////////////////

void ERRORFILE (char *file_name) {

  printf("ERRORE! Impossibile aprire il file %s\n", file_name);
  exit(EXIT_FAILURE);
}

