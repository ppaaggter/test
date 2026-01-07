#include <iostream>
#include <math.h>
#include <string>
#include <sstream>
#include <random>
#include <ctime>
#include <thread>
#include <mutex>
#include <unistd.h>


using namespace std;

struct tiempo{

    long int h,m,s;
    tiempo(long int h1,long int m1,long int s1): h(h1),m(m1),s(s1){

    }

    long int segundos(){
        return h*3600+60*m+s;
    }

};


class Reloj{

    private:

        long int t,incremento;

    public:

        Reloj(){
            this->incremento=time(NULL);
            this->t=0;
        };

        Reloj(tiempo t){
            this->t=t.segundos();
            this->incremento=time(NULL);
        };


        void get_hora(void) const{
            long int h,m,s,actual=time(NULL)-this->incremento+this->t,aux=0;

            h=(long int)double(actual)/3600.0;
            actual=actual%3600;
            m=(long int)double(actual)/60.0;
            s=actual%60;

            cout<<"Tiempo: "<<h<<":"<<m<<":"<<s<<endl;


        }

};


int main(){



    tiempo t{2,3,10};
    const Reloj reloj(t);

    thread th([=](Reloj r){

        string s="";

        int option=0;

        while(option==0){
            reloj.get_hora();

            getline(cin,s);
            stringstream(s)>>option;
            if(option!=0){
                break;
            }
        }


    },reloj);



    th.join();


    return 0;
}
