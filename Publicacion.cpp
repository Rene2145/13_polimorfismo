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

class Articulo;

class Revista:public Publicacion{
    private:
        string issn;
        int volumen,numero;
        Articulo* art[50];
        int cant;
    public:
        Revista(string t,int a,string i,int v,int n):Publicacion(t,a){
            issn=i;
            volumen=v;
            numero=n;
            cant=0;
        }
        int getVolumen(){
            return volumen;
        }
        int getNumero(){
            return numero;
        }
        void agregar(Articulo* a);
        void listar();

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

class Articulo:public Publicacion{
    private:
        string autor,doi;
        int pi,pf;
        Revista* revista;
    public:
        Articulo(string t,int a,string au,int i,int f,string d,Revista* r):Publicacion(t,a){
            autor=au;
            pi=i;
            pf=f;
            doi=d;
            revista=r;
        }
        void mostrar(){
            cout<<"Articulo: "<<titulo<<endl;
            cout<<"Anio: "<<anio<<endl;
            cout<<"Autor: "<<autor<<endl;
            cout<<"Paginas: "<<pi<<"-"<<pf<<endl;
            cout<<"DOI: "<<doi<<endl;
            cout<<"Revista: "<<revista->nombre()<<endl;
        }
        void apa(){
            cout<<autor<<" ("<<anio<<"). "<<titulo<<". ";
            cout<<revista->nombre()<<", "<<revista->getVolumen();
            cout<<"("<<revista->getNumero()<<"), "<<pi<<"-"<<pf<<".";
            if(doi!="") cout<<" https://doi.org/"<<doi;
            cout<<endl;
        }
};

void Revista::agregar(Articulo* a){
    art[cant]=a;
    cant++;
}

void Revista::listar(){
    if(cant==0) cout<<"Sin articulos"<<endl;
    for(int i=0;i<cant;i++){
        cout<<i+1<<". "<<art[i]->nombre()<<endl;
    }
}

int elegirRevista(Revista* r[],int nr){
    if(nr==0){
        cout<<"No hay revistas"<<endl;
        return -1;
    }

    for(int i=0;i<nr;i++){
        cout<<i+1<<". "<<r[i]->nombre()<<endl;
    }

    int pos;
    cout<<"Revista: ";
    if(!(cin>>pos)) return -1;
    cin.ignore(10000,'\n');

    if(pos<1 || pos>nr){
        cout<<"No existe"<<endl;
        return -1;
    }
    return pos-1;
}

int main(){
    Publicacion* p[50];
    Revista* r[50];
    int n=0,nr=0,op,pos;

    while(true){
        cout<<"\n1. Registrar libro\n2. Registrar revista\n3. Registrar articulo\n";
        cout<<"4. Listar publicaciones\n5. Ver datos\n6. Ver APA\n7. Articulos de una revista\n0. Salir\n";
        cout<<"Opcion: ";
        if(!(cin>>op) || op==0) break;
        cin.ignore(10000,'\n');

        if((op>=1 && op<=3) && n==50){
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

            Revista* rev=new Revista(t,a,issn,v,num);
            p[n++]=rev;
            r[nr++]=rev;
            cout<<"Guardado"<<endl;
        }else if(op==3){
            pos=elegirRevista(r,nr);
            if(pos==-1) continue;

            string t,au,doi;
            int a,pi,pf;
            cout<<"Titulo: "; getline(cin,t);
            cout<<"Autor: "; getline(cin,au);
            cout<<"DOI: "; getline(cin,doi);
            cout<<"Anio: "; if(!(cin>>a)) break;
            cout<<"Pag. inicial: "; if(!(cin>>pi)) break;
            cout<<"Pag. final: "; if(!(cin>>pf)) break;

            if(pi<1 || pf<pi){
                cout<<"Paginas incorrectas"<<endl;
                continue;
            }

            Articulo* art=new Articulo(t,a,au,pi,pf,doi,r[pos]);
            p[n++]=art;
            r[pos]->agregar(art);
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
        }else if(op==7){
            pos=elegirRevista(r,nr);
            if(pos!=-1) r[pos]->listar();
        }else cout<<"Opcion incorrecta"<<endl;
    }

    for(int i=0;i<n;i++) delete p[i];
    return 0;
}
