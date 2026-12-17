#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <stdexcept>
#include <limits>
using namespace std;

// 1. ИЕРАРХИЯ КЛАССОВ (Требование 1)

// Базовый абстрактный класс, представляющий любой объект библиотеки
class LibraryItem {
protected:
    string title; // Название
    string genre; // Жанр
    int year;     // Год выпуска

public:
    // Конструктор базового класса
    LibraryItem(string t, string g, int y) : title(t), genre(g), year(y) {}

    // Виртуальный деструктор обязателен для полиморфного удаления
    virtual ~LibraryItem() = default;

    // ВИРТУАЛЬНЫЕ МЕТОДЫ (Требование 2) 
    virtual string getType() const = 0;                  // Возвращает тип объекта
    virtual void printInfo() const = 0;                  // Выводит информацию на экран
    virtual string serialize() const = 0;                // Формирует строку для сохранения в файл

    // Геттеры (для доступа к полям при сортировке и поиске)
    string getTitle() const { return title; }
    string getGenre() const { return genre; }
    int getYear() const { return year; }
    virtual int getDurationOrPages() const { return 0; }
};

// ПРОИЗВОДНЫЙ КЛАСС: КНИГА 
class Book : public LibraryItem {
    int pages; // Количество страниц (специфичное поле для книги)
public:
    Book(string t, string g, int y, int p) : LibraryItem(t, g, y), pages(p) {
        // Исключение (Требование 7): проверка корректности данных
        if (p <= 0) throw out_of_range("Количество страниц должно быть > 0!");
    }

    // Переопределение (override) виртуальных методов
    string getType() const override { return "Book"; }

    void printInfo() const override {
        cout << "[Книга] " << title << " | Жанр: " << genre
            << " | Год: " << year << " | Страниц: " << pages << endl;
    }

    string serialize() const override {
        return "Book;" + title + ";" + genre + ";" + to_string(year) + ";" + to_string(pages);
    }

    int getDurationOrPages() const override { return pages; }
};

// ПРОИЗВОДНЫЙ КЛАСС: DVD 
class DVD : public LibraryItem {
    int duration; // Длительность в минутах
public:
    DVD(string t, string g, int y, int d) : LibraryItem(t, g, y), duration(d) {
        if (d <= 0) throw out_of_range("Длительность должна быть > 0!");
    }

    string getType() const override { return "DVD"; }

    void printInfo() const override {
        cout << "[DVD]   " << title << " | Жанр: " << genre
            << " | Год: " << year << " | Длительность: " << duration << " мин." << endl;
    }

    string serialize() const override {
        return "DVD;" + title + ";" + genre + ";" + to_string(year) + ";" + to_string(duration);
    }

    int getDurationOrPages() const override { return duration; }
};

// ПРОИЗВОДНЫЙ КЛАСС: ЖУРНАЛ 
class Magazine : public LibraryItem {
    int issue; // Номер выпуска
public:
    Magazine(string t, string g, int y, int i) : LibraryItem(t, g, y), issue(i) {
        if (i <= 0) throw out_of_range("Номер выпуска должен быть > 0!");
    }

    string getType() const override { return "Magazine"; }

    void printInfo() const override {
        cout << "[Журнал]" << title << " | Жанр: " << genre
            << " | Год: " << year << " | Выпуск: " << issue << endl;
    }

    string serialize() const override {
        return "Magazine;" + title + ";" + genre + ";" + to_string(year) + ";" + to_string(issue);
    }

    int getDurationOrPages() const override { return issue; }
};



// КЛАСС-МЕНЕДЖЕР (Управление коллекцией)
class LibraryManager {
private:
    // КОНТЕЙНЕР STL (Требование 3)
    // Используем вектор умных указателей для полиморфного хранения
    vector<shared_ptr<LibraryItem>> items;

public:
    void addItem(shared_ptr<LibraryItem> item) {
        items.push_back(item);
    }

    // Вывод всей коллекции
    void printAll() const {
        if (items.empty()) {
            cout << "Библиотека пуста." << endl;
            return;
        }
        for (const auto& item : items) {
            item->printInfo(); // Полиморфный вызов
        }
    }

    // СОРТИРОВКА (Требование 4) 
    // Используем std::sort и лямбда-функции для разных критериев

    void sortByYear() {
        sort(items.begin(), items.end(), [](const shared_ptr<LibraryItem>& a, const shared_ptr<LibraryItem>& b) {
            return a->getYear() < b->getYear(); // По возрастанию года
            });
    }

    void sortByTitle() {
        sort(items.begin(), items.end(), [](const shared_ptr<LibraryItem>& a, const shared_ptr<LibraryItem>& b) {
            return a->getTitle() < b->getTitle(); // По алфавиту
            });
    }

    void sortByDurationOrPages() {
        sort(items.begin(), items.end(), [](const shared_ptr<LibraryItem>& a, const shared_ptr<LibraryItem>& b) {
            return a->getDurationOrPages() < b->getDurationOrPages(); // По числовому параметру
            });
    }

    // ПОИСК (Требование 5) 
    // Поиск по названию с использованием std::find_if
    void searchByTitle(const string& query) const {
        auto it = find_if(items.begin(), items.end(), [&query](const shared_ptr<LibraryItem>& item) {
            return item->getTitle() == query;
            });

        if (it != items.end()) {
            (*it)->printInfo(); // Нашли - выводим
        }
        else {
            // Не нашли - выбрасываем исключение (Требование 7)
            throw runtime_error("Элемент с названием '" + query + "' не найден!");
        }
    }

    // СЕРИАЛИЗАЦИЯ (Требование 6) 
    // Сохранение в текстовый файл
    void saveToFile(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) throw runtime_error("Ошибка открытия файла для записи!");

        for (const auto& item : items) {
            file << item->serialize() << "\n"; // Каждый объект с новой строки
        }
        file.close();
        cout << "Данные сохранены в " << filename << endl;
    }

    // Загрузка из текстового файла
    void loadFromFile(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) throw runtime_error("Файл не найден!");

        items.clear(); // Очищаем текущую коллекцию
        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            string type, title, genre, strYear, strExtra;

            // Разбиваем строку по разделителю ';'
            getline(ss, type, ';');
            getline(ss, title, ';');
            getline(ss, genre, ';');
            getline(ss, strYear, ';');
            getline(ss, strExtra, ';');

            try {
                // Пытаемся преобразовать строки в числа
                int year = stoi(strYear);
                int extra = stoi(strExtra);

                // В зависимости от типа создаем нужный объект
                if (type == "Book") items.push_back(make_shared<Book>(title, genre, year, extra));
                else if (type == "DVD") items.push_back(make_shared<DVD>(title, genre, year, extra));
                else if (type == "Magazine") items.push_back(make_shared<Magazine>(title, genre, year, extra));
            }
            catch (const exception& e) {
                // Если строка повреждена (не числа), пропускаем её и выводим ошибку
                cerr << "Ошибка чтения строки: " << line << ". Причина: " << e.what() << endl;
            }
        }
        file.close();
        cout << "Данные загружены из " << filename << endl;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    LibraryManager lib;
    int choice;
    try {
        lib.addItem(make_shared<Book>("Война и мир", "Роман", 1869, 1225));
        lib.addItem(make_shared<DVD>("Матрица", "Фантастика", 1999, 136));
        lib.addItem(make_shared<Magazine>("Мурзилка", "Детский", 2023, 5));
    }
    catch (const exception& e) {
        cerr << "Ошибка инициализации: " << e.what() << endl;
    }

    do {
        cout << "\n БИБЛИОТЕКА " << endl;
        cout << "1. Показать все" << endl;
        cout << "2. Сортировать по названию" << endl;
        cout << "3. Сортировать по году" << endl;
        cout << "4. Сортировать по длительности/страницам" << endl;
        cout << "5. Поиск по названию" << endl;
        cout << "6. Сохранить в файл" << endl;
        cout << "7. Загрузить из файла" << endl;
        cout << "0. Выход" << endl;
        cout << "Выбор: ";

        // Проверка на корректный ввод числа (защита от ввода букв)
        if (!(cin >> choice)) {
            cin.clear(); // Сбрасываем флаг ошибки потока
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Очищаем буфер
            cerr << "Ошибка: Введите число!" << endl;
            continue; // Возвращаемся к началу цикла
        }

        // Блок try-catch для перехвата исключений из вызываемых методов
        try {
            switch (choice) {
            case 1: lib.printAll(); break;
            case 2: lib.sortByTitle(); cout << "Отсортировано!" << endl; break;
            case 3: lib.sortByYear(); cout << "Отсортировано!" << endl; break;
            case 4: lib.sortByDurationOrPages(); cout << "Отсортировано!" << endl; break;
            case 5: {
                string q;
                cout << "Введите название: ";
                cin >> q;
                lib.searchByTitle(q);
                break;
            }
            case 6: lib.saveToFile("library.txt"); break;
            case 7: lib.loadFromFile("library.txt"); break;
            case 0: cout << "Выход..." << endl; break;
            default: cout << "Неверный пункт." << endl;
            }
        }
        catch (const exception& e) {
            // Перехватываем ошибки поиска, файловые ошибки и т.д.
            cerr << "ИСКЛЮЧЕНИЕ: " << e.what() << endl;
        }

    } while (choice != 0);

    return 0;
}