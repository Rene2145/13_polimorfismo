#include<iostream>
#include<string>
using namespace std;

class Cadena{
    private:
        string texto;
    public:
        Cadena(string texto="");
        int longitud();
        Cadena operator+(Cadena& c);
        bool operator==(Cadena& c);
        bool operator!=(Cadena& c);
        bool operator<(Cadena& c);
        bool operator>(Cadena& c);
        bool operator<=(Cadena& c);
        bool operator>=(Cadena& c);
        bool operator!();
        char operator[](int i);
        friend ostream& operator<<(ostream& os,Cadena c);
        friend istream& operator>>(istream& is,Cadena& c);
};

Cadena::Cadena(string texto){
    this->texto=texto;
}

int Cadena::longitud(){
    return texto.length();
}

Cadena Cadena::operator+(Cadena& c){
    return Cadena(texto+c.texto);
}

bool Cadena::operator==(Cadena& c){
    return texto==c.texto;
}

bool Cadena::operator!=(Cadena& c){
    return texto!=c.texto;
}

bool Cadena::operator<(Cadena& c){
    return texto<c.texto;
}

bool Cadena::operator>(Cadena& c){
    return texto>c.texto;
}

bool Cadena::operator<=(Cadena& c){
    return texto<=c.texto;
}

bool Cadena::operator>=(Cadena& c){
    return texto>=c.texto;
}

bool Cadena::operator!(){
    return texto.empty();
}

char Cadena::operator[](int i){
    return texto[i];
}

ostream& operator<<(ostream& os,Cadena c){
    os<<c.texto;
    return os;
}

istream& operator>>(istream& is,Cadena& c){
    getline(is,c.texto);
    return is;
}

int main(){
    Cadena c1,c2;
    int op,n,i;
    cout<<boolalpha;
    do{
        cout<<"\n1. Escribir cadenas"<<endl;
        cout<<"2. Unir cadenas"<<endl;
        cout<<"3. Comparar"<<endl;
        cout<<"4. Ver si estan vacias"<<endl;
        cout<<"5. Ver caracter"<<endl;
        cout<<"6. Longitud"<<endl;
        cout<<"7. Salir"<<endl;
        cout<<"Opcion: ";
        if(!(cin>>op)) return 0;
        cin.ignore(10000,'\n');
        switch(op){
            case 1:
                cout<<"c1: ";
                cin>>c1;
                cout<<"c2: ";
                cin>>c2;
                break;
            case 2:
                cout<<"Union: "<<c1+c2<<endl;
                break;
            case 3:
                cout<<"c1 == c2: "<<(c1==c2)<<endl;
                cout<<"c1 != c2: "<<(c1!=c2)<<endl;
                cout<<"c1 < c2: "<<(c1<c2)<<endl;
                cout<<"c1 > c2: "<<(c1>c2)<<endl;
                cout<<"c1 <= c2: "<<(c1<=c2)<<endl;
                cout<<"c1 >= c2: "<<(c1>=c2)<<endl;
                break;
            case 4:
                cout<<"c1 vacia: "<<!c1<<endl;
                cout<<"c2 vacia: "<<!c2<<endl;
                break;
            case 5:
                cout<<"Cadena (1 o 2): ";
                if(!(cin>>n)) return 0;
                if(n!=1 && n!=2){
                    cout<<"Cadena incorrecta"<<endl;
                    break;
                }
                cout<<"Indice: ";
                if(!(cin>>i)) return 0;
                if(n==1){
                    if(i>=0 && i<c1.longitud())
                        cout<<"Caracter: "<<c1[i]<<endl;
                    else
                        cout<<"Indice no valido"<<endl;
                }else{
                    if(i>=0 && i<c2.longitud())
                        cout<<"Caracter: "<<c2[i]<<endl;
                    else
                        cout<<"Indice no valido"<<endl;
                }
                break;
            case 6:
                cout<<"c1: "<<c1.longitud()<<endl;
                cout<<"c2: "<<c2.longitud()<<endl;
                break;
            case 7:
                cout<<"Fin"<<endl;
                break;
            default:
                cout<<"Opcion incorrecta"<<endl;
        }
    }while(op!=7);
    return 0;
}
