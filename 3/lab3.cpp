#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Базовый класс для представления детали
class detail {
protected:
    string name; // Наименование детали
    double weight; // Масса
    
    // защищенный конструктор
    detail(string n, double w) : name(n), weight(w) {}
    
public:
    // виртуальный деструктор  для удаления
    virtual ~detail() {}
    
    // виртуальный метод отображения информации
    virtual void show() {
        cout << "деталь: " << name << ", вес: " << weight << " кг" << endl; // вывод информации о детали
    }
    
    // функция для создания объектов
    template<typename type, typename... args>
    friend type* create(args... arguments);
};

// класс сборки, содержащей несколько деталей
class assembly : public detail {
private:
    vector<detail*> components; // Контейнер для хранения компонентов
    
protected:
    // конструктор сборки
    assembly(string n, double w) : detail(n, w) {}
    
public:
    // добавление компонента в сборку
    void addpart(detail* component) {
        components.push_back(component);
    }
    
    // Переопределенный метод отображения информации
    void show() override {
        cout << "сборка: " << name << endl;
        cout << "  составные части:" << endl;
        for (auto component : components) {
            cout << "    ";
            component->show();
        }
    }
    
    // функция для создания объектов
    template<typename type, typename... args>
    friend type* create(args... arguments);
};

// Фабричная функция для создания объектов
template<typename type, typename... args>
type* create(args... arguments) {
    return new type(arguments...);
}

int main() {
    vector<detail*> inventory; // Склад всех объектов
    
    // Создание отдельных деталей
    detail* bolt = create<detail>("болт", 0.4);
    detail* nut = create<detail>("гайка", 0.08);
    detail* engine_gear = create<detail>("шестерня", 0.9);
    detail* mechanism_gear = create<detail>("шестерня", 0.9);
    
    // Создание сборок
    assembly* engine = create<assembly>("двигатель", 15.0);
    assembly* mechanism = create<assembly>("механизм", 5.5);
    
    // Комплектация двигателя
    engine->addpart(bolt);
    engine->addpart(engine_gear);
    
    // Комплектация механизма
    mechanism->addpart(nut);
    mechanism->addpart(mechanism_gear);
    
    // Добавление всех объектов на склад
    inventory.push_back(bolt);
    inventory.push_back(nut);
    inventory.push_back(engine_gear);
    inventory.push_back(mechanism_gear);
    inventory.push_back(engine);
    inventory.push_back(mechanism);
    
    // Отображение информации о всех объектах
    for (auto item : inventory) {
        item->show();
        cout << endl;
    }
    
    // Освобождение выделенной памяти
    for (auto item : inventory) {
        delete item;
    }
    
}
