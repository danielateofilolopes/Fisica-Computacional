#include <iostream>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "latticeview.h"
#define ImageWidth 1000
#define ImageHeight 1000

using namespace std;

int main() {

        int lx, ly, i, j, site;
        lx = 25;
        ly = 25;
        int lat[lx*ly]; 
        double p, E;
        p = 0.5;

        // 0- livre
        // 1- ocupado
        // 2- a queimar 
        // 3- a queimar na prox situação
        // 4- queimado

        for (i=0; i<lx; i++) {
                for (j=0; j<ly; j++) {
                        E= drand48();
                        site= i+j*lx;
                        i= site%lx;
                        j= site/lx;
                        if (E<p)
                                lat[site]= 1;
                        else
                                lat[site]= 0;
                } 
        }

        //Print_lattice (lat, lx, ly, ImageWidth, ImageHeight, "2_1.ppm"); //2.1.

        int t, q, g;
	int k=1;
        int s=0;
        bool queima=false;
	bool primeiraX=true;

        for (t=0; t<lx*ly; t++) {
		if (drand48()<p)
			lat[t]= 1;
	}

	for (q=0; q<lx; q++) {
		if (lat[q]==1){
			lat[q]= 2;}
			if (lat[q+lx]==1){
				lat[q+lx]= 3;}
			queima= true;
	}

        //Print_lattice (lat, lx, ly, ImageWidth, ImageHeight, "2_2_1.ppm");
	
        while (queima) {
		queima= false;		
		for (g=0; g<lx*ly; g++) {
			if (lat[g]==2){
				lat[g]= 4;}
			if (lat[g]==3){
				lat[g]= 2;
				queima= true;}
			if (lat[g]==1){
				if ((lat[g-1]==2) && (g%lx!=0)){
					lat[g]= 3;
					queima= true;}
				if ((lat[g+1]==2) && (g%lx!=lx-1)){
					lat[g]= 3;
					queima= true;}
				if ((lat[g+lx]==2) && (g<(lx*ly)-lx)){
					lat[g]= 3;
					queima= true;}
				if (lat[g-lx]==2){
					lat[g]= 3;
					queima= true;}}
			if ((g>((lx*ly)-lx-1)) && (lat[g]==2) && (primeiraX==true)){
				s= k+1;
				primeiraX= false;}
		}
		k+=1;
        }

	Print_lattice (lat, lx, ly, ImageWidth, ImageHeight, "2_2_2.ppm");

	if (s!=0)
		cout<<"Existe agregado percolativo."<<"\t"<<endl;
	
        cout<<"O número total de passos foi "<<k<<" e o caminho mais curto demorou "<<s<< " passos."<<endl; //2.2

}
