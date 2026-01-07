#include <iostream>


using namespace std;


template <class N>
struct Nodo{


	// N valor1=0,* valor2=new N,* valor3=new N;
	N f1,f2,*f3;

};


template <class T>
struct Lista{

	Nodo<T> * nodo;

	Lista(T valor){

		nodo=new Nodo<T>;

		nodo.valor1=valor;

	}

	void append(T valor){

		Nodo<T> * nodo2=new Nodo<T>;

		nodo2.valor=valor;

		this->nodo;

	}


};


int main(){


	int x=1,y=2,z=4;

	Nodo<bool> N;



	cout<<sizeof(long long int)<<endl;


	return 0;

}
