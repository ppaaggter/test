#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>


using namespace std;

int main(){


	int ** matrix,dim,row=0,col=0,cont=1,dr=1,dc=1,pos=0;
	string str;


	cout<<"Dimension: ";
	cin>>str;

	stringstream(str)>>dim;

	matrix=new int*[dim];

	for(int i=0;i<dim;i++){
		matrix[i]=new int[dim];
	}

	do{

		matrix[row][col]=cont;

		cont+=1;

		if(row==pos && col>=0 && col<(dim-1-pos)){
			col++;
		}else if(col==(dim-1-pos) && row>=pos && row<(dim-1-pos)){
			row++;
		}else if(row==(dim-pos-1) && col>pos && col<=(dim-1-pos)){
			col--;
		}else if(col==pos && row>pos && row<=(dim-1-pos)){
			row--;
			if(col==pos && row==pos){
				pos++;
				row++;
				col++;
			}
		}

	}while(cont<dim*dim);

	matrix[row][col]=cont;


	for(int i=0;i<dim;i++){
		for(int j=0;j<dim;j++){
			cout<<setw(4)<<matrix[i][j];
		}
		cout<<"\n";
	}



	return 0;
}
