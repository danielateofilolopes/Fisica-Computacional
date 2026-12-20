#include <iostream>
#include "sparselib.hh"
#include <cmath>
#include <math.h>
#include <stdio.h>
#include <vector>
#include <fstream>
#include <string.h>
#include <list>

//resolver A x = b, em que A é uma matriz e x e b vetores

using namespace ::std;
using namespace ::sparselib_load;
using ::sparselib::index_type ;
using ::sparselib_fun::maxval ;
using ::sparselib_fun::minval ;
using ::sparselib_fun::absval ;

long double calor (long double x) {
    long double result = (exp(-x) * (-exp(2*x) + exp(20))) / (exp(20)-1);
    return abs(result);
}

int main() {
	int L = 10;
	double vals[] = {0.05,0.1,0.5,1};
    
	for (int i=0; i<4; i++) {

		Vector<double> x,b; // definir vetores x e b
		CCoorMatrix<double> A; // definir matriz A
		
		double delta_x = vals[i];
		int dim = L/delta_x;
		int no_zero = 3*dim-2;
		
		x.new_dim(dim);       //definir dimensão do vetor de incognitas
		b.new_dim(dim);       //definir dimensao do vetor b
		A.new_dim(dim, dim, no_zero);  //matrix de 9x9 com 25 elementos não nulos 
		b = 0; //definir todas as componentes de b como zero
		b[0] = (delta_x * delta_x - 6) / (6 * delta_x); //definir valor da primeira componente de b
		
		cout << b << "\n"; //imprimir vetor b
		
		//inserir valores na matriz A
		for (int i=0; i<dim; i++)	
         A.insert(i,i) = - (6 + 2 * delta_x * delta_x) / (3 * delta_x);
		   A.insert(0,1) = - (delta_x * delta_x - 6) / (6 * delta_x);    
		   A.insert(dim-1,dim-2) = - ( delta_x * delta_x - 6) / (6 * delta_x);
		for (i=1; i<dim-1; i++) { 
         A.insert(i,i-1) = - (delta_x * delta_x - 6) / (6 * delta_x); 
		   A.insert(i,i+1) = - (delta_x * delta_x - 6) / (6 * delta_x);
		}

		cout << A << "\n";  //imprimir A

		x = 0;

		IdPreco<int> P;  // preconditioner, used for solver
		P.build(A); //  used for solver
		int iter, max_iter = 10000; // number of iterations for iterative solver
		double epsi = 0.0001;  // tolerance
		x = 0;
		double res = bicgstab(A,b,x,P,epsi,max_iter,iter); //solver
		cout << " solution for x " << x << "\n";
		
		cout << "x = " << '\t' << x << endl;
		
		
						// // Gráfico da solução analítica
		vector <double> dist_sum_vec;
		vector <double> calor_vec;
		long double dist_sum = 0;
		
		for (int i=0; i<max_iter; i++) { 
			long double a = calor(dist_sum);
			calor_vec.push_back (a);
			dist_sum_vec.push_back (dist_sum);
			dist_sum += (epsi / 0.1);
		}

		ofstream outputfile;
		outputfile.open ("sol_a.dat");
		
		for (int i=0; i<dist_sum_vec.size(); i++) { 
			outputfile << dist_sum_vec[i] << '\t' << calor_vec[i] << "\n";
		}

		vector <double> n_dist_vec;
		vector <double> counter_vec;
		n_dist_vec.push_back (1);
		counter_vec.push_back (0);
		outputfile.close ();

						// // Delta x = 0.05
		if (delta_x == 0.05) {

			for (int i=0; i<x.size(); i++) {
				n_dist_vec.push_back (abs (x[i]));
				double j = (double) i / 20;
				counter_vec.push_back (j + 0.05);
			}

			ofstream outputfile0;
			outputfile0.open ("delta_x_005.dat");

			for (int i=0; i<n_dist_vec.size(); i++) {
				outputfile0 << counter_vec[i] << '\t' << n_dist_vec[i] << '\n';
			}

			outputfile0.close();

		}
		
						// // Delta x = 0.1
		if (delta_x == 0.1) {

			for (int i=0; i<x.size(); i++) {
				n_dist_vec.push_back (abs (x[i]));
				double j = (double) i / 10;
				counter_vec.push_back (j + 0.1);
			}

			ofstream outputfile1;
			outputfile1.open ("delta_x_01.dat");
			
         for (int i=0; i<n_dist_vec.size(); i++) {
				outputfile1 << counter_vec[i] << '\t' << n_dist_vec[i] << '\n';
			}

			outputfile1.close();

		}
		
						// // Delta x = 0.5
		if (delta_x == 0.5) {

			for (int i=0; i<x.size(); i++) {
				n_dist_vec.push_back (abs (x[i]));
				double j = (double) i / 2;
				counter_vec.push_back (j + 0.5);
			}

			ofstream outputfile2;
			outputfile2.open ("delta_x_05.dat");
 
			for (int i=0; i<n_dist_vec.size(); i++) {
				outputfile2 << counter_vec[i] << '\t' << n_dist_vec[i] << '\n';
			}

			outputfile2.close();

		}

						// // Delta x = 1
		if (delta_x == 1) {

			for (int i=0; i<x.size(); i++) {

				n_dist_vec.push_back (abs (x[i]));
				counter_vec.push_back (i + 1);

			}

			ofstream outputfile3;
			outputfile3.open ("delta_x_1.dat");

			for (int i=0; i<n_dist_vec.size(); i++) {

				outputfile3 << counter_vec[i] << '\t' << n_dist_vec[i] << '\n';

			}

			outputfile3.close ();

		}
	}
	

}
