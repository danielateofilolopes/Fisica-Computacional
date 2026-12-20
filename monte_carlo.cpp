#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

using namespace std;

int main() {

    int tamanho= 10000;
    int I[tamanho]= {0};
    int I0= 1000000;
    double f= 3190;
    double R= 6.09;
    double C= 0.0383;
    double T= f+R+C;
    double n[tamanho]= {0.0};
    float dx= pow(10,-8);

    for (int t=0; t<I0; t++){
        double aleatorio = (double)drand48();
        double x = (-1/T)*(log(1-aleatorio));
        int j = (int)(x/dx);
        if (j>tamanho-1) {
            n[tamanho-1]++;
        }
        else {
            n[j]++;
        } 
    }
    
    for (int p=0; p<tamanho; p++){
        if (p==0){
            I[p] = I0-n[p];
            }
        else {
            I[p] = I[p-1]-n[p];
            }
        cout<<p*dx<<"\t"<<log((double)I[p]/I0)<<endl;
    }

}
