#include <iostream>
#include <ctime>
#include <iomanip>

using namespace std;

int main() {
    const int SIZE = 10; 
    
    srand(time(0));
    
    double* arr = new double[SIZE];
    
    for (int i = 0; i < SIZE; i++) {
        arr[i] = (rand() % 10000) / 100.0; 
    }
    
    cout << "Содержимое массива:" << endl;
    cout << fixed << setprecision(2);
    for (int i = 0; i < SIZE; i++) {
        cout << "arr[" << i << "] = " << arr[i] << endl;
    }
    
    cout << "\nАдрес начала массива: " << arr << endl;
    
    cout << "\nРасстояние элементов от начала массива:" << endl;
    for (int i = 0; i < SIZE; i++) {
        ptrdiff_t distance = &arr[i] - arr; 
        ptrdiff_t byte_distance = (char*)&arr[i] - (char*)arr; 
        
        cout << "Элемент arr[" << i << "]: адрес " << &arr[i] 
             << " (расстояние: " << distance << " элементов, "
             << byte_distance << " байт)" << endl;
    }
    
    delete[] arr;
}
