#include<iostream>
using namespace std;

class Employee{
    public:
    string name="Neha";
    protected:
    double salary=50000;
    private:
    int pin=1724;
};
class manager:public Employee{
    public:
    void show(){
        cout<<name<<endl;
        cout<<salary<<endl;
        // cout<<pin<<endl;
    }
};
int main(){
    manager e;
    e.show();
    cout<<e.name<<endl;
}


