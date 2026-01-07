#include <iostream>
#include <math.h>
#include <string>
#include <sstream>
#include <random>
#include <ctime>
#include <unistd.h>


using namespace std;


int main(){


    mt19937 rng(time(NULL));
    string nombre="";
    char caracter;
    uniform_int_distribution<int> rni(48,57);
    uniform_int_distribution<int> rni2(65,90);

    nombre+=char(rni2(rng));
    nombre+=char(rni2(rng));
    nombre+=char(rni(rng));
    nombre+=char(rni(rng));
    nombre+=char(rni(rng));
    nombre+=char(rni(rng));
    sleep(1);


    cout<<nombre<<endl;



    return 0;
}
