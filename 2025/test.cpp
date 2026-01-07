#include <iostream>

using namespace std;

double  prueba(double * x){

	double * y=new double;

	*y=10;

	x=y;

	return *y;
}


int main(){


	double* && x=nullptr;

	prueba(x);

	cout<<x<<endl;

	return 0;
}
