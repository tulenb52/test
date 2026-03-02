#include <iostream>
#include <stdexcept> // Для out_of_range

using namespace std;

class SmartArray {
private:
    int* data;
    int size;

public:
    // 1. Конструкторы и Деструктор
    SmartArray() : data(nullptr), size(0) {}

    SmartArray(int s) : size(s) {
        if (size > 0) 
            data = new int[size](); // Скобки () сами заполняют нулями!
        else 
            data = nullptr;
    }

    SmartArray(const SmartArray& other) : size(other.size) { // Копия
        if (size > 0) {
            data = new int[size];
            for (int i = 0; i < size; i++) data[i] = other.data[i];
        } else data = nullptr;
    }

    ~SmartArray() {
        delete[] data; // delete[] сам переварит nullptr, проверки не нужны
    }

    // 2. Методы
    int getSize() const { return size; }

    void fill(int value) {
        for (int i = 0; i < size; i++) data[i] = value;
    }

    void print() const {
        cout << "[";
        for (int i = 0; i < size; i++) cout << data[i] << (i < size - 1 ? " " : "");
        cout << "]";
    }

    // 3. Операторы
    SmartArray& operator=(const SmartArray& other) { // Присваивание
        if (this == &other) return *this; // Защита от a = a
        
        delete[] data; // Чистим старое
        
        size = other.size;
        if (size > 0) {
            data = new int[size];
            for (int i = 0; i < size; i++) data[i] = other.data[i];
        } else data = nullptr;
        
        return *this;
    }

    // Доступ по индексу (чтение и запись)
    int& operator[](int index) {
        if (index < 0 || index >= size) throw out_of_range("Error");
        return data[index];
    }

    // Доступ по индексу (только чтение - для const объектов)
    const int& operator[](int index) const {
        if (index < 0 || index >= size) throw out_of_range("Error");
        return data[index];
    }

    // Сложение массивов
    SmartArray operator+(const SmartArray& other) {
        SmartArray temp(size + other.size); // Новый массив
        
        // Копируем первый
        for (int i = 0; i < size; i++) temp.data[i] = data[i];
        // Копируем второй
        for (int i = 0; i < other.size; i++) temp.data[size + i] = other.data[i];
        
        return temp;
    }

    bool operator==(const SmartArray& other) {
        if (size != other.size) return false;
        for (int i = 0; i < size; i++) 
            if (data[i] != other.data[i]) return false;
        return true;
    }

    friend ostream& operator<<(ostream& os, const SmartArray& arr);
};

// Дружественная функция (пишется снаружи)
ostream& operator<<(ostream& os, const SmartArray& arr) {
    arr.print(); // Используем уже готовый метод
    return os;
}

// --- MAIN строго по заданию ---
int main() {
    try {
        // 1. Создать arr1 (5 эл), заполнить 1
        SmartArray arr1(5);
        arr1.fill(1);
        cout << "arr1: " << arr1 << endl;

        // 2. Создать arr2 (3 эл), заполнить 2
        SmartArray arr2(3);
        arr2.fill(2);
        cout << "arr2: " << arr2 << endl;

        // 3. Сложение
        SmartArray arr3 = arr1 + arr2;
        cout << "arr3: " << arr3 << endl;

        // 4. Изменение arr1
        arr1[2] = 100;
        cout << "arr1 mod: " << arr1 << endl;

        // 5. Проверка равенства
        if (arr1 == arr2) cout << "Equal" << endl;
        else cout << "Not Equal" << endl;

        // 6. Ошибка индекса
        cout << arr1[10] << endl; // БАХ! Летим в catch

    } catch (const exception& e) {
        cout << "Exception: " << e.what() << endl;
    }
    return 0;
}