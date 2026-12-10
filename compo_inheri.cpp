// #include<iostream>
// using namespace std;

// class Engine{
//     void start(){
//         cout<<"Engine started"<<endl;
//     }
// };
// class Vehicle{                       
//     public:
//     void horn(){
//         cout<<"Beep Begin"<<endl;
//     }
// };
// class Car: public Vehicle{              // IS-A (Inheritence)
//     Engine eng;                         // HAS-A (Composition)
//     public:
//     void drive(){
//         eng.start();                    // delegate to the part
//         cout<<"Car is moving"<<endl;
//     }
// };
// int main(){
//     Car c;
//     c.horn();                           // Inherited from vehicle
//     c.drive();
//     return 0;
// }

