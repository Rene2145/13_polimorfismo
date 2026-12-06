#include<iostream>
using namespace std;

class Vector{
    private:
        float x,y;
    public:
        Vector(float x=0,float y=0);
        Vector operator*(float k);
        float operator*(Vector& v);
        Vector& operator+=(Vector& v);
        Vector& operator-=(Vector& v);
        friend istream& operator>>(istream& is,Vector& v);
        friend ostream& operator<<(ostream& os,Vector v);
        friend Vector operator*(float k,Vector& v);
};

Vector::Vector(float x,float y){
    this->x=x;
    this->y=y;
}

Vector Vector::operator*(float k){
    return Vector(x*k,y*k);
}

float Vector::operator*(Vector& v){
    return x*v.x+y*v.y;
}

Vector& Vector::operator+=(Vector& v){
    x+=v.x;
    y+=v.y;
    return *this;
}

Vector& Vector::operator-=(Vector& v){
    x-=v.x;
    y-=v.y;
    return *this;
}

istream& operator>>(istream& is,Vector& v){
    is>>v.x>>v.y;
    return is;
}

ostream& operator<<(ostream& os,Vector v){
    os<<"("<<v.x<<", "<<v.y<<")";
    return os;
}

Vector operator*(float k,Vector& v){
    return v*k;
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
    cout<<"v1 * v2: "<<v1*v2<<endl;
    v1+=v2;
    cout<<"v1 += v2: "<<v1<<endl;
    v1-=v2;
    cout<<"v1 -= v2: "<<v1<<endl;
    v2=v1*4;
    cout<<"v1 * 4: "<<v2<<endl;
    v2=4*v1;
    cout<<"4 * v1: "<<v2<<endl;
    return 0;
}
