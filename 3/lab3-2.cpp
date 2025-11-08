#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// базовый класс
class base {
protected:
    int value; // целочисленное значение

    // защищенный конструктор
    base(int v) : value(v) {}

public:
    // виртуальный деструктор
    virtual ~base() {}

    // виртуальный метод клонирования для создания копий
    virtual base* clone() const {
        return new base(*this); // создаем копию базового класса
    }

    // виртуальный метод для демонстрации поведения
    virtual void show() const {
        cout << "базовый класс, значение: " << value << endl; // вывод информации базового класса
    }

    // виртуальный метод для вычисления
    virtual int calculate() const {
        return value; // возвращаем просто значение
    }

    // дружественная функция для создания объектов
    template<typename t, typename... a>
    friend t* create(a... args);
};

// производный класс
class derived : public base {
private:
    int extra; // дополнительное значение

protected:
    // защищенный конструктор
    derived(int v, int e) : base(v), extra(e) {}

public:
    // переопределенный метод клонирования
    base* clone() const override {
        return new derived(*this); // создаем копию производного класса
    }

    // переопределенный метод show
    void show() const override {
        cout << "производный класс, значение: " << value << ", дополнительно: " << extra << endl; // вывод расширенной информации
    }

    // переопределенный метод calculate
    int calculate() const override {
        return value * extra; // возвращаем произведение значений
    }

    // дружественная функция
    template<typename t, typename... a>
    friend t* create(a... args);
};

// шаблонная функция для создания объектов
template<typename t, typename... a>
t* create(a... args) {
    return new t(args...); // создаем объект динамически
}

// функция для добавления копии объекта в хранилище
void add(vector<base*>& storage, const base& obj) {
    storage.push_back(obj.clone()); // создаем копию и добавляем в вектор
}

int main() {
    srand(time(0)); // инициализация генератора случайных чисел
    vector<base*> storage; // общее хранилище для объектов

    // цикл случайного создания объектов
    for (int i = 0; i < 6; i++) {
        base* original = nullptr; // указатель на оригинальный объект
        
        if (rand() % 2 == 0) { // случайное число четное
            original = create<base>(rand() % 100); // создаем базовый объект
            cout << "создан оригинал базового класса" << endl;
        } else { // случайное число нечетное
            original = create<derived>(rand() % 100, rand() % 10 + 1); // создаем производный объект
            cout << "создан оригинал производного класса" << endl;
        }
        
        add(storage, *original); // передаем копию объекта в функцию add
        delete original; // удаляем оригинальный объект
    }

    // показываем разницу в поведении объектов из хранилища
    for (size_t i = 0; i < storage.size(); i++) {
        cout << "объект " << i + 1 << " из хранилища: "; // номер объекта
        storage[i]->show(); // демонстрация поведения show
        cout << "результат вычисления: " << storage[i]->calculate() << endl; // демонстрация поведения calculate
    }
    // освобождаем все ресурсы
    for (auto obj : storage) { // цикл по всем объектам в хранилище
        delete obj; // удаляем объект
    }
    storage.clear(); // очищаем вектор
}  
