#include <array>
#include <iomanip>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Класс для представления автомобильного номера
class VehiclePlate {
public:
    // Конструктор: буквы, цифры, буква, регион
    VehiclePlate(char l0, char l1, int digits, char l2, int region)
        : letters_{ l0, l1, l2 }
        , digits_(digits)
        , region_(region) {
    }

    // Преобразование номера в строковый формат
    string ToString() const {
        ostringstream out;
        out << letters_[0] << letters_[1];
        
        // Форматирование цифровой части: 3 знака с ведущими нулями
        out << setfill('0') << right << setw(3) << digits_;
        out << letters_[2] << setw(2) << region_;

        return out.str();
    }

    // Хеш-функция - использует только цифровую часть номера
    // ВНИМАНИЕ: это тривиальная хеш-функция, могут быть коллизии
    int Hash() const {
        return digits_;
    }

    // Оператор сравнения для проверки равенства номеров
    bool operator==(const VehiclePlate& other) const {
        return letters_ == other.letters_ 
            && digits_ == other.digits_ 
            && region_ == other.region_;
    }

private:
    array<char, 3> letters_;  // Буквы номера (первые две и последняя)
    int digits_;               // Цифровая часть номера (3 цифры)
    int region_;               // Код региона
};

// Перегрузка оператора вывода для VehiclePlate
ostream& operator<<(ostream& out, VehiclePlate plate) {
    out << plate.ToString();
    return out;
}

// Шаблонный класс контейнера с хешированием
template <typename T>
class HashableContainer {
public:
    // Вставка элемента в контейнер
    void Insert(T elem) {
        int index = elem.Hash();  // Получаем хеш элемента

        // Если вектор недостаточно велик для этого индекса,
        // увеличиваем его размер с запасом
        if (index >= int(elements_.size())) {
            elements_.resize(index * 2 + 1);
        }
        
        // Проверяем, нет ли уже такого элемента в цепочке
        bool found = false;
        for (const auto& e : elements_[index]) {
            if (e == elem) {
                found = true;
                break;
            }
        }
        
        // Если элемент не найден, добавляем его
        if (!found) {
            elements_[index].push_back(elem);
        }
    }

    // Вывод всех элементов контейнера
    void PrintAll(ostream& out) const {
        for (const auto& bucket : elements_) {
            for (const auto& item : bucket) {
                out << item << endl;
            }
        }
    }

    // Получение доступа к внутреннему вектору
    const auto& GetVector() const {
        return elements_;
    }

private:
    // Вектор векторов (метод цепочек для разрешения коллизий)
    vector<vector<T>> elements_;
};

int main() {
    HashableContainer<VehiclePlate> plate_base;
    
    // Добавление тестовых автомобильных номеров
    plate_base.Insert({ 'B', 'H', 840, 'E', 99 });
    plate_base.Insert({ 'O', 'K', 942, 'K', 78 });
    plate_base.Insert({ 'O', 'K', 942, 'K', 78 });  // Дубликат - не добавится
    plate_base.Insert({ 'O', 'K', 942, 'K', 78 });  // Дубликат - не добавится
    plate_base.Insert({ 'O', 'K', 942, 'K', 78 });  // Дубликат - не добавится
    plate_base.Insert({ 'H', 'E', 968, 'C', 79 });
    plate_base.Insert({ 'T', 'A', 326, 'X', 83 });
    plate_base.Insert({ 'H', 'H', 831, 'P', 116 });
    plate_base.Insert({ 'P', 'M', 884, 'K', 23 });
    plate_base.Insert({ 'O', 'C', 34, 'P', 24 });
    plate_base.Insert({ 'M', 'Y', 831, 'M', 43 });
    plate_base.Insert({ 'K', 'T', 478, 'P', 49 });
    plate_base.Insert({ 'X', 'P', 850, 'A', 50 });

    // Вывод всех уникальных номеров
    plate_base.PrintAll(cout);
}
