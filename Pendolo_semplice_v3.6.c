#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <time.h>

#define g 9.81
#define L 1
#define gamma 0.7

//STRUCT
struct Point {double xold; double xnew; double y;};

//VARIABILI GLOBALI
double TotalTime, t, dt, a, w, timetofirstzero, Tideal, Tmis;
double Et, E0;
FILE *fp, *rp;
int c, steps, zeros;
struct Point Pn;

//DICHIARAZIONE FUNZIONI
struct Point integrationEC (struct Point Pn);
struct Point integrationRK (struct Point Pn);
void period (struct Point Pn);
void help (void);
void ERRORFILE (char *file_name);



int main(int argc, char *argv[]){
  
  //PRESA IN CARICO DEGLI ARGOMENTI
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


  //TEMPI INIZIALI
  TotalTime = atof (argv[1]);
  dt = atof (argv[2]); 
  

  //Apertura dei file per calcolo della stabilità su più ripetizioni di integrazione 
  if(c == 1) {
     rp = fopen("stabilita_ec.dat","w+");

     if(rp == NULL) {
       ERRORFILE("stabilita_ec.dat");
     }

     
  } else if ( c == 2) {
     rp = fopen("stabilita_rk.dat","w+");

     if(rp == NULL) {
       ERRORFILE("stabilita_rk.dat");
     }
     
  }
 

  

  for (int u = 1; u <= repeat; u++) {

    //CONDIZIONI INIZIALI DI INTEGRAZIONE
    t = 0.0;
    zeros = 0;

    steps =(int) (TotalTime/dt + 0.5 );
    Pn.xnew = atof (argv[3]);
    Pn.y = atof (argv[4]);

    //CALCOLO DEL PERIODO ATTESO E DELL'ENERGIA
    Tideal = M_PI*2*pow(L/g, 0.5);
    E0 = L*L*0.5*Pn.y*Pn.y + g*L*(1-cos(Pn.xnew));
    Et = E0;

    //Apertura di file personalizzati per i due metodi d'integrazione, con relativo check di apertura 
       if ( c == 1 ) {
	 printf("\n\n\nInizio l'integrazione numero %d con il metodo di Eulero-Cromer\n", u);
	 fp = fopen("dati_pendolosemplice_ec.dat","w+");

	 if(rp == NULL) {
	   ERRORFILE("dati_pendolosemplice_ec.dat");
	 }
       }


       if ( c == 2 ) {
	    printf("\n\n\nInizio l'integrazione numero %d con il metodo di Runge-Kutta\n", u);
	    fp = fopen("dati_pendolosemplice_rk.dat","w+");

	    if(rp == NULL) {
	     ERRORFILE("dati_pendolosemplice_rk.dat");
	    }
       }

   
       //Stampa condizioni iniziali
       printf("Tempo d'Integrazione = %lf, Intervallo di tempo discretizzato = %lf, Numero di passi = %d\na(0) = %lf, w(0) = %lf, E0 = %lf, Periodo stimato (valido per angoli molto piccoli) = %lf.\n\n", TotalTime, dt, steps, Pn.xnew, Pn.y, E0, Tideal);

       //Ciclo Ripetizioni
  for(int i = 0; i <= steps; i++){
    fprintf(fp,"%lf %lf %lf %lf\n", t, Pn.xnew, Pn.y, (Et-E0)/E0);


    //Scelta del metodo di Integrazione
      if( c == 1 ) {
	Pn = integrationEC(Pn);
      }

      if( c == 2 ) {
	Pn = integrationRK(Pn);
      }


      //Calcolo Energia e Periodo
      Et = L*L*0.5*Pn.y*Pn.y + g*L*(1-cos(Pn.xnew));
      period(Pn);
  }
    fclose(fp);

    //Stampa dei dati a fine dell'integrazione
   fprintf(rp, "%lf %lf\n", dt, (Et-E0)/E0);
   dt = dt*10;
  }

  fclose(rp);

}

  

//////////////////////FUNZIONI//////////////////////

struct Point integrationEC (struct Point Pn) {
 
    w = Pn.y - (g/L)*sin(Pn.xnew)*dt;
    a = Pn.xnew + w*dt;
    t += dt;
  
    Pn.xold = Pn.xnew;
    Pn.xnew = a;
    Pn.y = w;
    
  return(Pn);
}
///////////////////////////////////////////////////

struct Point integrationRK (struct Point Pn) {
  double Deltalfa, Deltaomega, atemp;
  
  Deltalfa = Pn.y*dt;
  Deltaomega = -(g/L)*sin(Pn.xnew)*dt;
  atemp = Pn.xnew;
  
  a = Pn.xnew + Pn.y*dt + 0.5*Deltaomega*dt;
  w = Pn.y - (g/L)*sin(atemp + 0.5*Deltalfa)*dt;
  t += dt;
  
  Pn.xold = Pn.xnew;
  Pn.xnew = a;
  Pn.y = w;
  
  return(Pn);
}


///////////////////////////////////////////////////

void period (struct Point Pn) {

  if(Pn.xold*Pn.xnew <= 0) {
    zeros += 1;
    
  if (zeros == 1) {
    timetofirstzero = t;
  }
  
  if ( (zeros % 2 == 1) && (zeros > 1) ) {
    Tmis = (t - timetofirstzero)/(zeros/2);
    printf("Periodo numero %d = %lf\n", (zeros-1)/2, Tmis);
    printf("Errore percentuale = %lf\n", ((fabs(Tmis-Tideal))/Tideal)*100 ); 
  }

  }
    
}

//////////////////////////////////////////////////////////

void help (void) {

  printf("Questo programma utilizza degli argomenti, da dare direttamente all'esecuzione, dopo il nome dell'eseguibile. In ordine:\nIl primo argomento e' il tempo totale di integrazione\nIl secondo argomento e' l'intervallo dt\nIl terzo argomento e' l'angolo iniziale\nIl quarto argomento e' la velocita' iniziale\nIl quinto argomento e' il metodo di integrazione (1 o 2)\nIl sesto argomento e' il numero di ripetizioni\n");

}

/////////////////////////////////////////////////////////////

void ERRORFILE (char *file_name) {

  printf("ERRORE! Impossibile aprire il file %s\n", file_name);
  exit(EXIT_FAILURE);
}
