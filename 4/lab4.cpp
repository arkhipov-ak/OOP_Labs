#include <iostream>
#include <string>
#include <stdexcept>
#include <limits>

// Базовый класс Человек

class Person {
public:
    Person(std::string name, int age) : name_(std::move(name)), age_(age) {}
    virtual ~Person() = default;

    // Виртуальный метод для вывода информации
    virtual void print() const {
        std::cout << "Человек: " << name_ << ", возраст: " << age_;
    }

protected:
    std::string name_;
    int age_;
};

// Потомки класса Person

// Класс "Дошкольник"
class Preschooler : public Person {
public:
    Preschooler(std::string name, int age, std::string favoriteToy)
        : Person(std::move(name), age), favoriteToy_(std::move(favoriteToy)) {}

    void print() const override {
        std::cout << "Дошкольник: " << name_ << ", возраст: " << age_
                  << ", любимая игрушка: " << favoriteToy_ << '\n';
    }

private:
    std::string favoriteToy_;
};

// Класс "Школьник"
class Schoolchild : public Person {
public:
    Schoolchild(std::string name, int age, int grade)
        : Person(std::move(name), age), grade_(grade) {}

    void print() const override {
        std::cout << "Школьник: " << name_ << ", возраст: " << age_
                  << ", класс: " << grade_ << '\n';
    }

private:
    int grade_;
};

// Класс "Студент"
class Student : public Person {
public:
    Student(std::string name, int age, std::string university, int credits = 0)
        : Person(std::move(name), age), university_(std::move(university)), credits_(credits) {}

    // Метод добавления учебных кредитов (с проверкой переполнения)
    void addCredits(int c) {
        if (c > 0 && credits_ > std::numeric_limits<int>::max() - c) {
            throw std::overflow_error("Ошибка: превышен допустимый диапазон кредитов!");
        }
        credits_ += c;
    }

    void print() const override {
        std::cout << "Студент: " << name_ << ", возраст: " << age_
                  << ", вуз: " << university_ << ", кредиты: " << credits_ << '\n';
    }

private:
    std::string university_;
    int credits_;
};

// Класс "Работающий"
class Worker : public Person {
public:
    Worker(std::string name, int age, long long salary)
        : Person(std::move(name), age), salary_(salary) {}

    // Увеличение зарплаты с защитой от переполнения
    void increaseSalary(long long add) {
        constexpr long long MAX_SALARY = 1000000000LL;
        if (add > 0 && salary_ > std::numeric_limits<long long>::max() - add) {
            throw std::overflow_error("Ошибка: переполнение при сложении зарплаты!");
        }
        long long newSalary = salary_ + add;
        if (newSalary > MAX_SALARY) {
            throw std::overflow_error("Ошибка: зарплата превышает допустимый максимум!");
        }
        salary_ = newSalary;
    }

    void print() const override {
        std::cout << "Работающий: " << name_ << ", возраст: " << age_
                  << ", зарплата: " << salary_ << '\n';
    }

private:
    long long salary_;
};

// Шаблонный класс PtrArray

template <typename T>
class PtrArray {
public:
    explicit PtrArray(std::size_t n) : size_(n) {
        arr_ = new T*[size_];
        for (std::size_t i = 0; i < size_; ++i) arr_[i] = nullptr;
    }

    ~PtrArray() {
        // Освобождаем всю выделенную память
        for (std::size_t i = 0; i < size_; ++i) {
            delete arr_[i];
        }
        delete[] arr_;
    }

    // Перегрузка оператора [] с проверкой выхода за границы
    T*& operator[](std::size_t index) {
        if (index >= size_) throw std::out_of_range("Ошибка: выход за пределы массива!");
        return arr_[index];
    }

    T* operator[](std::size_t index) const {
        if (index >= size_) throw std::out_of_range("Ошибка: выход за пределы массива!");
        return arr_[index];
    }

    std::size_t size() const { return size_; }

private:
    T** arr_;
    std::size_t size_;
};

// Главная функция

int main() {
    try {
        PtrArray<Person> people(4);

        people[0] = new Preschooler("Маша", 5, "кукла");
        people[1] = new Schoolchild("Петя", 11, 5);
        people[2] = new Student("Ольга", 20, "МГУ", 45);
        people[3] = new Worker("Иван", 35, 80000);

        std::cout << "Информация о людях:\n";
        for (std::size_t i = 0; i < people.size(); ++i)
            people[i]->print();

        // Пример выхода за границы
        try {
            std::cout << "\nПопытка обращения к несуществующему элементу:\n";
            people[10];
        } catch (const std::out_of_range& e) {
            std::cout << e.what() << '\n';
        }

        // Пример переполнения
        std::cout << "\nПопытка увеличить зарплату сверх нормы:\n";
        Worker* w = dynamic_cast<Worker*>(people[3]);
        if (w) {
            try {
                w->increaseSalary(2000000000LL);
            } catch (const std::overflow_error& e) {
                std::cout << e.what() << '\n';
            }
        }

        std::cout << "\nПрограмма завершена успешно. Память очищена.\n";

    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << '\n';
    }
}

