// VIRTUAL FUNCTION -> A virtual function is a member function declared with the virtual keyword in a base class
//                     and overridden in a derived class. It enables runtime polymorphism by allowing the appropriate
//                     function to be selected based on the actual object type.

// #include<bits/stdc++.h>
// using namespace std;
// class payment{
//     public:
//     virtual void pay(int a){
//         cout<<"Cash "<<a<<endl;
//     }
//     virtual ~payment(){}
// };
// class UPI:public payment{
//     public:
//     void pay(int a)override{
//         cout<<"UPI "<<a<<endl;
//     }
// };
// class card:public payment{
//     public:
//     void pay(int a)override{
//         cout<<"Card "<<a<<endl;
//     }
// };

// int main(){
//     payment* p[3]={new payment,new UPI,new card};
//     for(int i=0;i<3;i++){
//         p[i]->pay(500);
//         delete p[i];
//     }
// }

// Output:
// Cash 500
// UPI 500
// Card 500

// BASE CLASS POINTER -> A base class pointer is a pointer that points to an object of a derived class. It allows for polymorphic
// behavior, enabling the base class pointer to call overridden functions in the derived class at runtime. 
// This is particularly useful in scenarios where you want to work with a collection of objects of different derived classes
// through a common interface provided by the base class.

#include <iostream>
using namespace std;

class Vehicle{
    public:
    void info(){
        cout<<"Vehicle info"<<endl;
    }
    virtual void start(){
        cout<<"Vehicle started"<<endl;
    }
};

class Car:public Vehicle{
    public:
    void info(){
        cout<<"Car info"<<endl;
    }
    void start()override{
        cout<<"Car started"<<endl;
    }
    void openSunroof(){
        cout<<"Sunroof opened"<<endl;
    }
};
int main(){
    Car c;
    Vehicle* v=new Car();
    v->info(); 
    v->start(); 
    // v->openSunroof(); 
    static_cast<Car*>(v)->openSunroof(); 
    Vehicle sliced = c;
    sliced.start();

}

// Output:
// Vehicle info
// Car started
// Sunroof opened
// Vehicle started