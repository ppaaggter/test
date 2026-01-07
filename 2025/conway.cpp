#include <iostream>
#include <iomanip>
#include <thread>
#include <mutex>
#include <string>
#include <sstream>
#include <bitset>
#include <climits>
#include <random>


#define N 8


using namespace std;
using ULL=unsigned long long int;



class Tablero{

private:




public:

	bitset<N*N> bin;

	Tablero(){};
	Tablero(unsigned long long int start):bin(static_cast<bitset<N*N>>(start)){};

	void show() const;
	void flip(int,int);
	Tablero oposite();
	unsigned long long int estado() const{
		return this->bin.to_ulong();
	}

	ULL entorno(int r,int c){

		bitset<N*N> b(0);

		b.flip(c+r*N)

		return b.to_ulong();
	}


};


void Tablero::show() const{
	string str=this->bin.to_string<char,string::traits_type,string::allocator_type>();

	for(int i=0;i<N-1;i++){
		for(int j=0;j<N;j++){
			if(str.c_str()[j+i*N]=='0'){
				cout<<setw(2)<<"0";
			}else{
				cout<<setw(2)<<"x";
			}

		}
		cout<<endl;
	}
	cout<<endl<<endl<<endl;
}

void Tablero::flip(int row,int col){
	bin.flip(col+row*N);
}

Tablero Tablero::oposite(){
	Tablero t{~this->estado()};


	return t;
}



int main(){


	mt19937 rng(1334333);
	uniform_int_distribution<unsigned long long int> rni(0,ULLONG_MAX);

	Tablero t{rni(rng)};


	ULL var=1;
	bitset<10> bin(var<<9);

	cout<<bin<<endl;





	return 0;
}
