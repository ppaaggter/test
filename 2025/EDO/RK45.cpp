#include <iostream>
#include <math.h>
#include <functional>
#include <fstream>


using namespace std;


template <class T>
struct WrapVector{

    T * vector;
    int dimension;

    WrapVector(){};

    WrapVector(T vector[],int dimension):dimension(dimension){

        this->vector=new T[dimension];

        for(int i=0;i<dimension;i++){
            this->vector[i]=vector[i];
        }

    };

    WrapVector operator +(const WrapVector<T>& param){


        WrapVector<T> temp(this->vector,this->dimension);

        if(temp.dimension==param.dimension){
            for(int i=0;i<temp.dimension;i++){
                temp.vector[i]+=param.vector[i];
            }
        }else{
            throw 10;
        }

        return temp;
    };

    WrapVector operator -(const WrapVector<T>& param){


        WrapVector<T> temp(this->vector,this->dimension);

        if(temp.dimension==param.dimension){
            for(int i=0;i<temp.dimension;i++){
                temp.vector[i]-=param.vector[i];
            }
        }else{
            throw 10;
        }

        return temp;
    };

    WrapVector operator *(double x){


        WrapVector<T> temp(this->vector,this->dimension);


        for(int i=0;i<temp.dimension;i++){
            temp.vector[i]*=x;
        }

        return temp;
    };

    WrapVector operator /(double x){


        WrapVector<T> temp(this->vector,this->dimension);


        for(int i=0;i<temp.dimension;i++){
            temp.vector[i]/=x;
        }


        return temp;
    };

    T&  operator[](int posicion){

        if(posicion>=dimension){
            throw 10;
        }

        return vector[posicion];
    };


    WrapVector&  operator =(const WrapVector& v){

        this->dimension=v.dimension;

        this->vector=new T[dimension];

        for(int i=0;i<dimension;i++){
            this->vector[i]=v.vector[i];
        }

        return *this;
    };

};

template <class T>
WrapVector<T> operator *(double x,const WrapVector<T>& v){


        WrapVector<T> temp;

        temp=v;


        for(int i=0;i<temp.dimension;i++){
            temp.vector[i]*=x;
        }


        return temp;
    };



template <class T1>
struct ODEResult{

    double t,h,absolute_error,relative_error,iterations;
    bool convergence;
    WrapVector<T1> result;


};





template <class T1,class T2>
class RK45{

private:

    function<T1> f;
    WrapVector<T2> y;
    int n,max_iterations;
    double a_err,r_err,max_r,min_r,h,t;
    ODEResult<T2> result;

public:

    RK45(function<T1> f,WrapVector<T2> y0,double t0,double h=1e-1,double a_err=1e-6,double r_err=1e-3, double max_r=0.8,double min_r=0.1,int max_iterations=1000);

    ODEResult<T2> step();

};

template <class T1,class T2>
RK45<T1,T2>::RK45(function<T1> f,WrapVector<T2> y0,double t0,double h,double a_err,double r_err, double max_r,double min_r,int max_iterations){

    this->f=f;
    this->y=y0;
    this->n=y0.dimension;
    this->t=t0;
    this->a_err=a_err;
    this->r_err=r_err;
    this->max_r=max_r;
    this->min_r=min_r;
    this->h=h;//0.8*pow(r_err,1.0/5.0);
    this->max_iterations=max_iterations;
};


template <class T1,class T2>
ODEResult<T2> RK45<T1,T2>::step(){

    WrapVector<T2> k1,k2,k3,k4,k5,k6,y1,y2,atol,rtol;
    bool flag=false,test=true;
    int cont=0;
    double r=0.0,delta=0.0,taux=t,max_atol=0.0,max_rtol=0.0,tol=0.0,tolb=0.0;


    do{

        test=true;


        k1=f(t,this->y);

        k2=f(t+h/4.0,y+h*k1/4.0);

        k3=f(t+3.0*h/8.0,y+h*(k1*3+k2*9)/32.0);

        k4=f(t+12.0*h/13.0,y+h*(1932*k1-7200*k2+7296*k3)/2197);

        k5=f(t+h,y+h*(439*k1/216.0-8.0*k2+3680*k3/513.0-845*k4/4104.0));

        k6=f(t+h*0.5,y+h*(-8*k1/27.0+2*k2-3544*k3/2565.0+1859*k4/4104.0-11*k5/40.0));

        y1=y+h*(k1*16/135.0+k3*6656/12826.0+k4*28561/56430.0-9*k5/50.0+2*k6/55.0);
        y2=y+h*(k1*25/135.0+k3*1408/2565.0+k4*2197/4104.0-k5/5.0);


        atol=k1;
        rtol=k1;

        for(int i=0;i<n && test;i++){
            atol[i]=abs(y2[i]-y1[i]);
            rtol[i]=atol[i]/abs(y1[i]);
            tolb=a_err+r_err*abs(y1[i]);

            if(delta<atol[i]){
                delta=atol[i];
                max_atol=atol[i];
                tol=tolb;
            }
            if(max_rtol<rtol[i]){
                max_rtol=rtol[i];
            }

            test=(atol[i]<tolb)?true:false;
        }



        r=pow(tol/delta,1.0/(5.0));


        r=max(min_r,max_r*r);
        taux=t+h;
        h*=r;

        flag=test?true:false;


        cont++;




    }while(!flag && cont<max_iterations);

    // cout<<y1[0]<<" "<<4*exp(-taux)+6*exp(taux)<<" | "<<y1[1]<<" "<<-4*exp(-taux)+6*exp(taux)<<endl;
    // cout<<y2[0]<<" "<<4*exp(-taux)+6*exp(taux)<<" | "<<y2[1]<<" "<<-4*exp(-taux)+6*exp(taux)<<endl<<endl<<endl;

    y=y1;

    result.t=taux;
    result.h=h/r;
    result.iterations=cont;
    result.absolute_error=max_atol;
    result.relative_error=max_rtol;
    result.result=y2;
    result.convergence=flag;
    t=taux;





    return this->result;
};


int main(){

    using wvd=WrapVector<double>;

    function<wvd(double, wvd)> f1=[](double t,wvd v){

        wvd temp(v.vector,v.dimension);

        temp[0]=v[0]*sin(t)*v[0];
        temp[1]=sin(t)*exp(-v[1]);

        return temp;
    };

    double y[2]{0.01,-3.0};

    wvd v(y,2);



    RK45<wvd(double,wvd),double> integrador{f1,v,0.0,0.01,1e-10,1e-7};

    ofstream F;

    F.open("resultados.csv");

    auto resultado=integrador.step();
    double taux;

    F<<"t"<<",h"<<",y1"<<",y1t"<<",y2"<<",y2t"<<",atol"<<",rtol"<<",iter"<<endl;
    for(int i=0;i<100000;i++){
        resultado=integrador.step();
        taux=resultado.t;
        F<<resultado.t<<","<<resultado.h<<","<<resultado.result[0]<<","<<1.0/(99.0+cos(taux))<<","<<resultado.result[1]<<","<<log(exp(-3)+1.0-cos(taux))<<","<<resultado.absolute_error<<","<<resultado.relative_error<<","<<resultado.iterations<<endl;
    }

    F.close();




    return 0;
}
