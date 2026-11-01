#include<iostream>
#include <stdexcept>
using namespace std;
const int CAPACITY = 7;
class CircQueue{
    int size;
    int top;
    int tail;
    int circle[CAPACITY];
public:
    CircQueue(){ size = 0; top = tail = -1; }
    void push_back(int num){
        if (is_empty()){
            top = tail = 0;
            circle[tail] = num;
            size++;
        } else if (size == CAPACITY){

            return;
        } else {
            tail = (tail + 1) % CAPACITY;
            circle[tail] = num;
            size++;
        }
    }
    void pop_top(){
        if (is_empty()){
            cout << "ba" << endl;
            return;
        } else {
            top = (top + 1) % CAPACITY;
            size--;
        }
    }
    bool is_empty(){
        return size == 0;
    }
    int get_top(){
        return circle[top];
    }
    void display(ostream& out){
        if (is_empty()){
           out << "arao dzma" << endl;
           return;
        }
        for (int i = top; i != tail; i = ((i+1) % CAPACITY)) {
            out << circle[i] << " ";
        }
        out << circle[tail];
    }   
};
ostream& operator<<(ostream& out, CircQueue& q){
    q.display(out);
    return out;
}
int main()
{
    CircQueue q;
    q.push_back(23);
    q.push_back(43);
    q.push_back(537);
    q.push_back(536);
    q.push_back(535);
    q.push_back(534);
    // q.push_back(523);
    // q.push_back(5);
    // q.push_back(3);
    // q.push_back(63);
    cout << q;
    cout <<"zd";
}