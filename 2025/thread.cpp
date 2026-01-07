#include <iostream>
#include <mutex>
#include <thread>
#include <ctime>
#include <unistd.h>


using namespace std;


int main(){


	cout<<thread::hardware_concurrency()<<endl;
	mutex mx;

	int var=0,*ptr;

	ptr=&var;


	auto func=[&](int id){

		for(int i=0;i<10;i++){
			sleep(1);

			mx.lock();
			var++;
			mx.unlock();
			cout<<id<<" "<<var<<endl;
		}
	};

	auto func2=[&](int id,int* ptr){


		mx.lock();
		mx.unlock();
		for(int i=0;i<10;i++){
			sleep(1);
			cout<<"\n"<<id<<" "<<*ptr<<" "<<var<<endl;
		}
	};

	thread t1(func,1);
	thread t2(func,2);
	thread t3(func2,3,ptr);


	t3.detach();

	t1.join();
	t2.join();







	return 0;
}

