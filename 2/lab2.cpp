#include <iostream>
#include <string>
using namespace std;

class publication {
public:
    string title;
    float price;
    void getdata() {
        cout << "введите название: ";
        getline(cin, title); // вся строку с пробелами
        cout << "введите цену: ";
        cin >> price;
    }
    void putdata() {
        cout << "название: " << title << endl;
        cout << "цена: " << price << " руб." << endl;
    }
};

class Book : public publication {
public:
    int pages;
    void getdata() {
        publication::getdata();
        cout << "введите количество страниц: ";
        cin >> pages;
        cin.ignore(); // очистка /n после ввода числа
    }
    
    void putdata() {
        publication::putdata();
        cout << "страниц: " << pages << endl;
    }
};

class Tape : public publication {
public:
    float time;
    void getdata() {
        publication::getdata();
        cout << "введите время записи (минуты): ";
        cin >> time;
        cin.ignore(); // очистка /n после ввода числа
    }
    
    void putdata() {
        publication::putdata();
        cout << "время записи: " << time << " минут" << endl;
    }
};

int main() {
    Book book; 
    Tape tape; 
    cout << "ввод данных о книге:" << endl;
    book.getdata(); 
    cout << endl << "ввод данных о аудиозаписи:" << endl;
    tape.getdata(); 
    cout << endl << "информация о книге:" << endl;
    book.putdata(); 
    cout << endl << "информация об аудиозаписи:" << endl;
    tape.putdata(); 
}
