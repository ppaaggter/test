#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>


#define TAM 10


using namespace std;

bool check(int elemento,int lista[],int size){

	bool flag=true;

	for(int i=0;i<size && flag;i++){
		flag=elemento==lista[i]?false:true;
	}

	return flag;
}


bool ordenado(int array[]){

	bool flag=true;

	for(int i=0;i<TAM-1 && flag;i++){
		flag=array[i]<=array[i+1]?true:false;
	}

	return flag;
}


int main(){

	int l1[TAM]{},l2[TAM]{},l3[TAM]{},aux,cont1=0,cont2=0,cont3=0;
	string str;


	cout<<"l1"<<endl;

	do{
		getline(cin,str);
		stringstream(str)>>aux;
		if(check(aux,l1,cont1)){
			l1[cont1]=aux;
			cont1++;
		}
		if(l1[cont1-1]==0){
			cont1--;
			break;
		}

	}while(cont1<TAM);

	cout<<"l2"<<endl;
	cont2=0;

	do{
		getline(cin,str);
		stringstream(str)>>l2[cont2];

		stringstream(str)>>aux;
		if(check(aux,l2,cont2)){
			l2[cont2]=aux;
			cont2++;
		}
		if(l2[cont2-1]==0){
			cont2--;
			break;
		}

	}while(cont2<TAM);

	cout<<"l3"<<endl;

	do{
		getline(cin,str);

		stringstream(str)>>aux;
		if(check(aux,l3,cont3)){
			l3[cont3]=aux;
			cont3++;
		}

		if(l3[cont3-1]==0){
			cont3--;
			break;
		}
	}while(cont3<TAM);




	cout<<"l1\n";
	for(int i=0;i<cont1;i++){
		cout<<setw(5)<<l1[i];
	}
	cout<<endl;

	cout<<"l2\n";
	for(int i=0;i<cont2;i++){
		cout<<setw(5)<<l2[i];
	}
	cout<<endl;
	cout<<"l3\n";
	for(int i=0;i<cont3;i++){
		cout<<setw(5)<<l3[i];
	}
	cout<<endl;

	cout<<"Trios:"<<endl;

	for(int i=0;i<cont1;i++){
		for(int j=0;j<cont2;j++){
			for(int k=0;k<cont3;k++){
				if(l1[i]+l2[j]==l3[k]){
					cout<<l1[i]<<"+"<<l2[j]<<"="<<l3[k]<<"\n";
				}
			}
		}
	}



	return 0;
}
