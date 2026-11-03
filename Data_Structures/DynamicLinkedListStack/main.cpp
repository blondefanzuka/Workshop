#include "MyStack.h"
ostream& operator<<(ostream& out, MyStack& stack){
    stack.display(out);
    return out;
}    
int main(){
    MyStack s1;

    s1.push(5);
    s1.push(15);
    s1.push(25);
    s1.push(35);

    cout << s1.topValue() << endl; // 35
    
    s1.pop();
    
    cout << s1.topValue() << endl; // 25

    cout << s1 << endl;

    s1.pop();
    cout << s1 << endl;

    MyStack s2 = s1; // Copy constructor call

    s1.pop();
    cout << s2 << endl << s1 << endl;

    MyStack s3;
    s3 = s2;

    cout << s3 << endl;

    // Testing [] operator
    cout << s3[0] << endl;

}