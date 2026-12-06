#include<iostream>
#include<string>
using namespace std;

class Publicacion{
    protected:
        string titulo;
        int anio;
    public:
        Publicacion(string t,int a){
            titulo=t;
            anio=a;
        }
        string nombre(){
            return titulo;
        }
        virtual void mostrar()=0;
        virtual void apa()=0;
        virtual ~Publicacion(){}
};

class Libro:public Publicacion{
    private:
        string autor,editorial,isbn;
    public:
        Libro(string t,int a,string au,string e,string i):Publicacion(t,a){
            autor=au;
            editorial=e;
            isbn=i;
        }
        void mostrar(){
            cout<<"Libro: "<<titulo<<endl;
            cout<<"Anio: "<<anio<<endl;
            cout<<"Autor: "<<autor<<endl;
            cout<<"Editorial: "<<editorial<<endl;
            cout<<"ISBN: "<<isbn<<endl;
        }
        void apa(){
            cout<<autor<<" ("<<anio<<"). "<<titulo<<". "<<editorial<<"."<<endl;
        }
};

class Revista:public Publicacion{
    private:
        string issn;
        int volumen,numero;
    public:
        Revista(string t,int a,string i,int v,int n):Publicacion(t,a){
            issn=i;
            volumen=v;
            numero=n;
        }
        void mostrar(){
            cout<<"Revista: "<<titulo<<endl;
            cout<<"Anio: "<<anio<<endl;
            cout<<"ISSN: "<<issn<<endl;
            cout<<"Volumen: "<<volumen<<endl;
            cout<<"Numero: "<<numero<<endl;
        }
        void apa(){
            cout<<titulo<<" ("<<anio<<"). "<<volumen<<"("<<numero<<")."<<endl;
        }
};

int main(){
    Publicacion* p[50];
    int n=0,op,pos;

    while(true){
        cout<<"\n1. Registrar libro\n2. Registrar revista\n";
        cout<<"4. Listar publicaciones\n5. Ver datos\n6. Ver APA\n0. Salir\n";
        cout<<"Opcion: ";
        if(!(cin>>op) || op==0) break;
        cin.ignore(10000,'\n');

        if((op==1 || op==2) && n==50){
            cout<<"Sin espacio"<<endl;
            continue;
        }

        if(op==1){
            string t,au,e,isbn;
            int a;
            cout<<"Titulo: "; getline(cin,t);
            cout<<"Autor: "; getline(cin,au);
            cout<<"Editorial: "; getline(cin,e);
            cout<<"ISBN: "; getline(cin,isbn);
            cout<<"Anio: "; if(!(cin>>a)) break;
            p[n++]=new Libro(t,a,au,e,isbn);
            cout<<"Guardado"<<endl;
        }else if(op==2){
            string t,issn;
            int a,v,num;
            cout<<"Titulo: "; getline(cin,t);
            cout<<"ISSN: "; getline(cin,issn);
            cout<<"Anio: "; if(!(cin>>a)) break;
            cout<<"Volumen: "; if(!(cin>>v)) break;
            cout<<"Numero: "; if(!(cin>>num)) break;
            p[n++]=new Revista(t,a,issn,v,num);
            cout<<"Guardado"<<endl;
        }else if(op==4){
            if(n==0) cout<<"Sin publicaciones"<<endl;
            for(int i=0;i<n;i++)
                cout<<i+1<<". "<<p[i]->nombre()<<endl;
        }else if(op==5 || op==6){
            cout<<"Numero: "; if(!(cin>>pos)) break;
            if(pos<1 || pos>n) cout<<"No existe"<<endl;
            else if(op==5) p[pos-1]->mostrar();
            else p[pos-1]->apa();
        }else cout<<"Opcion incorrecta"<<endl;
    }

    for(int i=0;i<n;i++) delete p[i];
    return 0;
}
