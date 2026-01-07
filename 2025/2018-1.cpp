#include <iostream>
#define TAM 10


using namespace std;


bool ordenado(int array[]){

	bool flag=true;

	for(int i=0;i<TAM-1 && flag;i++){
		flag=array[i]<=array[i+1]?true:false;
	}

	return flag;
}


int main(){

	int a1[]{1,2,3,4,5,6,7,8,9,10},a2[]{1,2,3,9,5,6,7,8,9,10};

	cout<<"a1: "<<ordenado(a1)<<endl;
	cout<<"a2: "<<ordenado(a2)<<endl;



	return 0;
}
