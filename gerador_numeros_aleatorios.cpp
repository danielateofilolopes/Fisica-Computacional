#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <cstdlib>
#include <ctime>
#include <random>

using namespace std;

int main() {
	int c= 16807; //3
	int a0= 0;
	int p= 2147483647; //31
	int M= 5000;
	int X[M];
	X[0]= 5;

	int i;
	for (i=1; i<M; i++){
		X[i] = (c*X[i-1] + a0)%p;
		//cout<<(double)(X[i])/(double)(p)<<endl;
	}
        
        int j;
        int b= 0;
        int d= 0;
        for (j=1; j< M-1; j++){
                b= j-1;
                d= j-2;
                //cout<<(double)(X[b])/(double)(p)<<"\t"<<(double)(X[j])/(double)(p)<<endl;
		//cout<<(double)(X[d])/(double)(p)<<"\t"<<(double)(X[b])/(double)(p)<<"\t"<<(double)(X[j])/(double)(p)<<endl;
	}
        
        int k;
        float r;
        float t;
        float x;
        float y;
        for (k=1; k<5000; k++){
                r= (double)rand()/(double)(RAND_MAX);
                t= (double)2*M_PI*rand()/(double)(RAND_MAX);
                //cout<<r<<"\t"<<t<<endl;
                x= (double)(sqrt(r))*(double)(sin(t));
                y= (double)(sqrt(r))*(double)(cos(t));
                //cout<<x<<"\t"<<y<<endl;
        }

}
