#include<iostream>
using namespace std;

class Vector{
    private:
        float x,y;
    public:
        Vector(float x=0,float y=0);
        Vector operator*(float k);
        friend istream& operator>>(istream& is,Vector& v);
        friend ostream& operator<<(ostream& os,Vector v);
};

Vector::Vector(float x,float y){
    this->x=x;
    this->y=y;
}

Vector Vector::operator*(float k){
    return Vector(x*k,y*k);
}

istream& operator>>(istream& is,Vector& v){
    is>>v.x>>v.y;
    return is;
}

ostream& operator<<(ostream& os,Vector v){
    os<<"("<<v.x<<", "<<v.y<<")";
    return os;
}

int main(){
    Vector v1,v2;
    cout<<"v1 (x y): ";
    cin>>v1;
    cout<<"v2 (x y): ";
    cin>>v2;
    cout<<"v1: "<<v1<<endl;
    cout<<"v2: "<<v2<<endl;
    cout<<"v1 * 3: "<<v1*3<<endl;
    return 0;
}
