#ifndef POISSON_FORMULA
#define POISSON_FORMULA

inline double poissonFormula(double k){
 
  double lambda=0.5;

  //calculate lambda^k
  int power=1;
  double a=lambda;
  double fa=1;
  while(power <= k){
    fa=fa*a;
    power++;
  }

  //calculate k!  
  double c=k;
  double fc=1;
  while(c>1){
    fc=fc*c;
    c--;
  }

  double answer=(fa*0.60653)/fc;

  return answer;
}//end formula

#endif