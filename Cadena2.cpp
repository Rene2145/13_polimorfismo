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

int main(){
    Triangulo t1(6,4),t2(8,5);
    Rectangulo r1(5,3),r2(9,4);
    Figura* f[4]={&t1,&t2,&r1,&r2};

    for(int i=0;i<4;i++){
        f[i]->mostrar();
        f[i]->dibujar();
        cout<<"Area: "<<f[i]->area()<<endl<<endl;
    }
    return 0;
}
