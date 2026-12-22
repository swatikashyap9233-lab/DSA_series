#include<iostream>
using namespace std;

template<class T, class U>
auto Total(T a,U b){
    return a+b;
}
int main(){
    cout<<Total(10,20)<<endl;
    cout<<Total(10.5,20.5)<<endl;
}

// output:
// 30
// 31

// swap two string