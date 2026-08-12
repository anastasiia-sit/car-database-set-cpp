#include <iostream>
#include <windows.h>
#include <set>
#include <string>
#include <optional>
#include <limits>
#include <clocale>

using namespace std;

// Клас VehicleRecord зберігає інформацію про один автомобіль:
// номер, власника, модель та рік випуску.
class VehicleRecord {
private:
    string plate;
    string owner;
    string model;
    int year;

public:
    VehicleRecord() {
        plate = "";
        owner = "";
        model = "";
        year = 0;
    }

    VehicleRecord(string plate, string owner, string model, int year) {
        this->plate = plate;
        this->owner = owner;
        this->model = model;
        this->year = year;
    }

    string get_plate() const {
        return plate;
    }

    string get_owner() const {
        return owner;
    }

    string get_model() const {
        return model;
    }

    int get_year() const {
        return year;
    }

    // Оператор потрібен для роботи std::set.
    // Записи порівнюються за номером автомобіля.
    bool operator<(const VehicleRecord& other) const {
        return plate < other.plate;
    }

    bool operator==(const VehicleRecord& other) const {
        return plate == other.plate;
    }

    void print() const {
        cout << "Номер: " << plate
            << " | Власник: " << owner
            << " | Модель: " << model
            << " | Рік: " << year << endl;
    }

    friend ostream& operator<<(ostream& out, const VehicleRecord& record) {
        out << "Номер: " << record.plate
            << " | Власник: " << record.owner
            << " | Модель: " << record.model
            << " | Рік: " << record.year;
        return out;
    }
};

// Клас CarDatabase реалізує міні-базу даних автомобілів.
// Для зберігання записів використовується контейнер std::set.

class CarDatabase {
private:
    set<VehicleRecord> database;

public:

    // Додає новий запис у базу.
    // Якщо номер уже існує, запис не додається.
    bool add_record(const VehicleRecord& record) {
        if (record.get_plate().empty()) {
            return false;
        }

        return database.insert(record).second;
    }

    // Видаляє запис з бази за номером автомобіля.
    bool remove_record(const string& plate) {
        auto it = database.find(VehicleRecord(plate, "", "", 0));

        if (it == database.end()) {
            return false;
        }

        database.erase(it);
        return true;
    }

    // Шукає автомобіль за номером.
    // Якщо запис знайдено, повертає VehicleRecord, інакше nullopt.
    optional<VehicleRecord> find_record(const string& plate) const {
        auto it = database.find(VehicleRecord(plate, "", "", 0));

        if (it == database.end()) {
            return nullopt;
        }

        return *it;
    }

    void print_all() const {
        if (database.empty()) {
            cout << "База автомобілів порожня." << endl;
            return;
        }

        cout << endl << "========== УСІ ЗАПИСИ В БАЗІ ==========" << endl;

        for (const VehicleRecord& record : database) {
            cout << record << endl;
        }
    }

    size_t get_size() const {
        return database.size();
    }
};


void clear_input() {
    cin.clear();
    cin.ignore((numeric_limits<streamsize>::max)(), '\n');
}

int input_int(const string& message) {
    int value;

    while (true) {
        cout << message;
        cin >> value;

        if (!cin.fail()) {
            clear_input();
            return value;
        }

        cout << "Помилка: потрібно ввести ціле число." << endl;
        clear_input();
    }
}

string input_string(const string& message) {
    string value;

    do {
        cout << message;
        getline(cin, value);

        if (value.empty()) {
            cout << "Поле не може бути порожнім. Спробуйте ще раз." << endl;
        }
    } while (value.empty());

    return value;
}

void add_test_data(CarDatabase& cars) {
    cars.add_record(VehicleRecord("AA1234BB", "Іваненко Іван", "Toyota Corolla", 2016));
    cars.add_record(VehicleRecord("BC5678DD", "Петренко Петро", "Skoda Octavia", 2018));
    cars.add_record(VehicleRecord("AA1111AA", "Сидоренко Олена", "Volkswagen Golf", 2015));
    cars.add_record(VehicleRecord("KA2020HK", "Коваленко Андрій", "Renault Megane", 2019));
    cars.add_record(VehicleRecord("BH7777CH", "Мельник Марія", "Hyundai Tucson", 2021));
    cars.add_record(VehicleRecord("CE4321EE", "Бондар Олег", "Ford Focus", 2014));
    cars.add_record(VehicleRecord("AX9090XA", "Шевченко Анна", "Nissan Leaf", 2017));
    cars.add_record(VehicleRecord("AM5555AM", "Ткаченко Роман", "Kia Sportage", 2020));
}


void print_search_result(const optional<VehicleRecord>& result) {
    if (result.has_value()) {
        cout << result.value() << endl;
    }
    else {
        cout << "Запис не знайдено." << endl;
    }
}

void demo(CarDatabase& cars) {
    cout << "========== ДЕМОНСТРАЦІЯ РОБОТИ ПРОГРАМИ ==========" << endl;

    cout << endl << "1. Додано тестові записи. Кількість записів: "
        << cars.get_size() << endl;

    cout << endl << "2. Пошук існуючого запису AA1234BB:" << endl;
    print_search_result(cars.find_record("AA1234BB"));

    cout << endl << "3. Пошук неіснуючого запису ZZ9999ZZ:" << endl;
    print_search_result(cars.find_record("ZZ9999ZZ"));

    cout << endl << "4. Спроба додати дублікат номера AA1234BB:" << endl;

    bool duplicate_added = cars.add_record(
        VehicleRecord("AA1234BB", "Інший власник", "BMW X5", 2022)
    );

    if (!duplicate_added) {
        cout << "Дублікат не додано, бо авто з таким номером уже існує." << endl;
    }

    cout << endl << "5. Видалення двох записів: BC5678DD і CE4321EE" << endl;

    cout << "BC5678DD: "
        << (cars.remove_record("BC5678DD") ? "видалено" : "не знайдено") << endl;

    cout << "CE4321EE: "
        << (cars.remove_record("CE4321EE") ? "видалено" : "не знайдено") << endl;

    cout << endl << "6. Повторний пошук видаленого запису BC5678DD:" << endl;
    print_search_result(cars.find_record("BC5678DD"));

    cout << endl << "7. Виведення всіх записів після змін:" << endl;
    cars.print_all();
}

void add_record_menu(CarDatabase& cars) {
    string plate = input_string("Введіть номер автомобіля: ");
    string owner = input_string("Введіть ПІБ власника: ");
    string model = input_string("Введіть модель автомобіля: ");
    int year = input_int("Введіть рік випуску: ");

    if (cars.add_record(VehicleRecord(plate, owner, model, year))) {
        cout << "Запис успішно додано." << endl;
    }
    else {
        cout << "Запис не додано. Можливо, такий номер уже існує." << endl;
    }
}

void find_record_menu(const CarDatabase& cars) {
    string plate = input_string("Введіть номер автомобіля для пошуку: ");
    optional<VehicleRecord> result = cars.find_record(plate);

    if (result.has_value()) {
        cout << "Запис знайдено:" << endl;
        cout << result.value() << endl;
    }
    else {
        cout << "Запис не знайдено." << endl;
    }
}

void remove_record_menu(CarDatabase& cars) {
    string plate = input_string("Введіть номер автомобіля для видалення: ");

    if (cars.remove_record(plate)) {
        cout << "Запис успішно видалено." << endl;
    }
    else {
        cout << "Запис з таким номером не знайдено." << endl;
    }
}

void show_menu() {
    cout << endl << "========== МЕНЮ ==========" << endl;
    cout << "1. Додати автомобіль" << endl;
    cout << "2. Знайти автомобіль за номером" << endl;
    cout << "3. Видалити автомобіль" << endl;
    cout << "4. Показати всі записи" << endl;
    cout << "5. Показати кількість записів" << endl;
    cout << "0. Вийти" << endl;
}


// Головна функція програми.
// Налаштовує українську мову, додає тестові дані,
// запускає демонстрацію та меню користувача.

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    setlocale(LC_ALL, ".UTF-8");

    CarDatabase cars;

    add_test_data(cars);
    demo(cars);

    int choice;

    do {
        show_menu();
        choice = input_int("Ваш вибір: ");

        switch (choice) {
        case 1:
            add_record_menu(cars);
            break;

        case 2:
            find_record_menu(cars);
            break;

        case 3:
            remove_record_menu(cars);
            break;

        case 4:
            cars.print_all();
            break;

        case 5:
            cout << "Кількість записів у базі: " << cars.get_size() << endl;
            break;

        case 0:
            cout << "Програму завершено." << endl;
            break;

        default:
            cout << "Невірний пункт меню. Спробуйте ще раз." << endl;
        }

    } while (choice != 0);


    return 0;
}