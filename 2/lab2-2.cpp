#include <iostream>
#include <string>
using namespace std;

class sales {
public:
    float salesarr[3]; // продажи за 3 месяца
    void getsalesdata() {
        cout << "Введите продажи за последние 3 месяца: " << endl;
        for(int i = 0; i < 3; i++) {
            cout << "Месяц " << i+1 << ": ";
            cin >> salesarr[i]; 
        }
    }
    
    void putsalesdata() {
        cout << "Продажи за 3 месяца: ";
        for(int i = 0; i < 3; i++) {
            cout << salesarr[i] << " "; 
        }
        cout << "руб." << endl;
    }
};

class publication {
public:
    string title;
    float price;
    void getdata() {
        cout << "Введите название: ";
        getline(cin, title);
        cout << "Введите цену: ";
        cin >> price;
    }
    
    void putdata() {
        cout << "Название: " << title << endl;
        cout << "Цена: " << price << " руб." << endl;
    }
};

class Book : public publication, public sales {
public:
    int pages;
    void getdata() {
        publication::getdata();
        sales::getsalesdata();
        cout << "Введите количество страниц: ";
        cin >> pages;
        cin.ignore(); // очистка /n после ввода
    }
    
    void putdata() {
        publication::putdata();
        sales::putsalesdata();
        cout << "Страниц: " << pages << endl;
    }
};

class Tape : public publication, public sales {
public:
    float time;
    void getdata() {
        publication::getdata();
        sales::getsalesdata();
        cout << "Введите время записи (минуты): ";
        cin >> time;
        cin.ignore(); // очистка /n после ввода
    }
    
    void putdata() {
        publication::putdata();
        sales::putsalesdata();
        cout << "Время записи: " << time << " минут" << endl;
    }
};

int main() {
    Book book; 
    Tape tape; 
    cout << "Ввод данных о книге:" << endl;
    book.getdata(); 
    cout << endl << "Ввод данных о аудиозаписи:" << endl;
    tape.getdata();
    cout << endl << "Информация о книге:" << endl;
    book.putdata();
    cout << endl << "Информация об аудиозаписи:" << endl;
    tape.putdata(); 
}