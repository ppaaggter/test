#include <iostream>
#include <iomanip>
#include <thread>
#include <mutex>
#include <string>
#include <sstream>
#include <bitset>
#include <climits>
#include <random>



using namespace std;


using ULL=unsigned long long int;






int main(){


	bitset<60> bin(reinterpret_cast<ULL>("hola"));

	ULL num=bin.to_ulong();

	char cad[5]{reinterpret_cast<char>(num)};



	cout<<bin<<endl;
	cout<<sizeof("hola")<<endl;





	return 0;
}
