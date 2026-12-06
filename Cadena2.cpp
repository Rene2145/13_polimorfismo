#include<iostream>
using namespace std;

class Figura{
    public:
        virtual float area()=0;
        virtual void mostrar()=0;
        virtual void dibujar()=0;
};

class Triangulo:public Figura{
    private:
        float b,h;
    public:
        Triangulo(float b,float h){
            this->b=b;
            this->h=h;
        }
        float area(){
            return b*h/2;
        }
        void mostrar(){
            cout<<"Triangulo: "<<b<<", "<<h<<endl;
        }
        void dibujar(){
            cout<<"  *\n ***\n*****\n";
        }
};

class Rectangulo:public Figura{
    private:
        float b,h;
    public:
        Rectangulo(float b,float h){
            this->b=b;
            this->h=h;
        }
        float area(){
            return b*h;
        }
        void mostrar(){
            cout<<"Rectangulo: "<<b<<", "<<h<<endl;
        }
        void dibujar(){
            cout<<"******\n*    *\n******\n";
        }
};

class Rombo:public Figura{
    private:
        float D,d;
    public:
        Rombo(float D,float d){
            this->D=D;
            this->d=d;
        }
        float area(){
            return D*d/2;
        }
        void mostrar(){
            cout<<"Rombo: "<<D<<", "<<d<<endl;
        }
        void dibujar(){
            cout<<"  *\n * *\n*   *\n * *\n  *\n";
        }
};

int main(){
    Triangulo t1(6,4),t2(8,5);
    Rectangulo r1(5,3),r2(9,4);
    Rombo d1(10,6),d2(12,8);
    Figura* f[6]={&t1,&t2,&r1,&r2,&d1,&d2};

    for(int i=0;i<6;i++){
        f[i]->mostrar();
        f[i]->dibujar();
        cout<<"Area: "<<f[i]->area()<<endl<<endl;
    }
    return 0;
}
