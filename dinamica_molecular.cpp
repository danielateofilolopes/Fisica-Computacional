#include <iostream>
#include <stdlib.h>
#include <vector>
#include <math.h>
#include <list>
#include <string>
#include <fstream>

using namespace std;

int main () {

    int N = 20000;
    
    double xA_i, xA, xA_f;
	 double yA_i, yA, yA_f;
    double zA_i, zA, zA_f;

    double xB_i, xB, xB_f;
	 double yB_i, yB, yB_f;
    double zB_i, zB, zB_f; 

    double vA_x, vA_y, vA_z;
    double vB_x, vB_y, vB_z;

    double aA_x, aA_y, aA_z;
    double aB_x, aB_y, aB_z;

    double f_x, f_y, f_z;

    double G = 0.000000000000004398499024; //pc/Msolar(pc/ano)²
    double delta_t = 20000; //anos 

    double r;

    double Ep[N] = {0}, Ec[N] = {0};

    xA_i = -1;
    yA_i = 0;
    zA_i = 0;

    xB_i = 1;
    yB_i = 0;
    zB_i = 0;

    vA_x = 0;
    vA_y = 2*pow(10,-6)*1.02269032*pow(10,-2); //pc/ano
    vA_z = 0;

    vB_x = 0;
    vB_y = -2*pow(10,-6)*1.02269032*pow(10,-2); //pc/ano
    vB_z = 0;

    for (int pos=0; pos<N; pos++) {

        double vA_i = sqrt(pow(vA_x,2) + pow(vA_y,2) + pow(vA_z,2));
        double vB_i = sqrt(pow(vB_x,2) + pow(vB_y,2) + pow(vB_z,2));
    
        double vCM_x = 0.5*(vA_x + vB_x);
        double vCM_y = 0.5*(vA_y + vB_y);
        double vCM_z = 0.5*(vA_z + vB_z);
        double vCM = sqrt(vCM_x*vCM_x + vCM_y*vCM_y + vCM_z*vCM_z);

        r = sqrt(pow((xA_i-xB_i),2.0) + pow((yA_i-yB_i),2.0) + pow((zA_i-zB_i),2.0));

        Ep[pos] = -(G/r);  
        Ec[pos] = 0.5*2*vCM*vCM + 0.5*(pow(vA_i+vB_i,2));
     
        f_x = (G*(xA_i - xB_i)) / pow(r,3);
        f_y = (G*(yA_i - yB_i)) / pow(r,3);
        f_z = (G*(zA_i - zB_i)) / pow(r,3);

        aA_x = -f_x;
        aA_y = -f_y;
        aA_z = -f_z;

        aB_x = f_x;
        aB_y = f_y;
        aB_z = f_z;

        xA = xA_i + vA_x * delta_t;
        yA = yA_i + vA_y * delta_t; 
        zA = zA_i + vA_z * delta_t; 

        xB = xB_i + vB_x * delta_t; 
        yB = yB_i + vB_y * delta_t; 
        zB = zB_i + vB_z * delta_t; 

        xA_f = 2*xA - xA_i + aA_x*pow(delta_t,2);
        yA_f = 2*yA - yA_i + aA_y*pow(delta_t,2);
        zA_f = 2*zA - zA_i + aA_z*pow(delta_t,2);

        xB_f = 2*xB - xB_i + aB_x*pow(delta_t,2);
        yB_f = 2*yB - yB_i + aB_y*pow(delta_t,2);
        zB_f = 2*zB - zB_i + aB_z*pow(delta_t,2);
    
        vA_x = (xA_f - xA_i)/(2.0*delta_t);
        vA_y = (yA_f - yA_i)/(2.0*delta_t);
        vA_z = (zA_f - zA_i)/(2.0*delta_t);

        vB_x = (xB_f - xB_i)/(2.0*delta_t);
        vB_y = (yB_f - yB_i)/(2.0*delta_t);
        vB_z = (zB_f - zB_i)/(2.0*delta_t);

        xA_i = xA;
        yA_i = yA;
        zA_i = zA;

        xB_i = xB;
        yB_i = yB;
        zB_i = zB;

        cout << pos << "\t" << Ec[pos] << "\t" << Ep[pos] << "\t" << Ep[pos]+Ec[pos] << endl;

    }

}
