#include <iostream>
#include <math.h>
#include <string>
#include <sstream>

using namespace std;


int main(){

    string number;
	long long  int n;
	long long int * primos, pos=0;
	bool flag=false;



	cout<<"Input number: ";
	getline(cin,number);
	cout<<endl<<endl;

	stringstream(number)>>n;

	primos=new long long  int[n];

	primos[0]=2;
	pos++;

	for(long long  i=2;i<=n && double(n/2.0)>=i;i++){
		flag=false;
		for(long long  j=0;j<pos && !flag;j++){
			flag=i%primos[j]==0 && double(primos[j])<=double(i/2.0)?true:false;
		}
		if(!flag){
			pos++;
			primos[pos-1]=i;

            if(n%i==0){
                cout<<i<<"\n";
            }
		}
	}


    return 0;
}
