#include <iostream>
#include <ctime>

using namespace std;

int main() {
    int n;
    srand(time(0));
    cout << "Введите размер массива: ";
    cin >> n;
    if (n <= 0) {
        cout << "Размер массива должен быть положительным числом!" << endl;
        return 1;
    }

    if (n > 1000000) {
        cout << "Размер массива слишком большой! Максимум 1,000,000 элементов." << endl;
        return 1;
    }

    if (n < 1) {
        cout << "Размер массива слишком маленький! Минимум 1 элемент." << endl;
        return 1;
    }

    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    cout << "\nАдрес начала массива: " << arr << endl;
    cout << "\nРасстояние элементов от начала массива:" << endl;

    for (int i = 0; i < n; i++) {
        ptrdiff_t distance = &arr[i] - arr;
        cout << "Элемент arr[" << i << "]: " << &arr[i]
                  << " (расстояние: " << distance << " элементов, "
                  << distance * sizeof(int) << " байт)" << endl;
    }

    delete[] arr;
}
