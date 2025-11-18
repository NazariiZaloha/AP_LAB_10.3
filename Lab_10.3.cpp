#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <iomanip>

using namespace std;

// Перелік типів електричок
enum TrainType {
    REGULAR = 1,      // Звичайний
    COMFORT = 2,      // Підвищеного комфорту
    EXPRESS = 3       // Швидкісний експрес
};

// Структура для зберігання часу
struct Time {
    int hours;
    int minutes;
};

// Структура для зберігання даних про електричку
struct Train {
    string destination;
    TrainType type;
    Time departureTime;
};

// Прототипи функцій
void showMenu();
int getMenuChoice();
int getPositiveInteger(const string& prompt);
string getNonEmptyString(const string& prompt);
void clearInputStream();

Train* createTrainArray(int size);
void deleteTrainArray(Train*& array);
void resizeTrainArray(Train*& array, int& currentSize, int newSize);

Time inputTime();
bool isValidTime(int hours, int minutes);
int compareTime(const Time& t1, const Time& t2);
string timeToString(const Time& time);

TrainType inputTrainType();
string trainTypeToString(TrainType type);

void inputTrainData(Train& train);
void displayTrain(const Train& train, int index);
void displayTrainArray(const Train* array, int size);

void addTrain(Train*& array, int& size);
void removeTrain(Train*& array, int& size);
void editTrain(Train* array, int size);

void sortByDestination(Train* array, int size);
void sortByDepartureTime(Train* array, int size);

void filterTrainsAfterTime(const Train* array, int size);

bool saveToFile(const Train* array, int size, const string& filename);
bool loadFromFile(Train*& array, int& size, const string& filename);

int main() {
    Train* trains = nullptr;
    int trainCount = 0;
    int choice;
    
    cout << "=== Система управління розкладом електричок ===\n\n";
    
    do {
        showMenu();
        choice = getMenuChoice();
        
        switch(choice) {
            case 1: {
                // Додавання нової електрички
                addTrain(trains, trainCount);
                cout << "\nЕлектричку успішно додано!\n";
                break;
            }
            
            case 2: {
                // Видалення електрички
                if (trains == nullptr || trainCount == 0) {
                    cout << "\nРозклад порожній!\n";
                } else {
                    removeTrain(trains, trainCount);
                }
                break;
            }
            
            case 3: {
                // Редагування електрички
                if (trains == nullptr || trainCount == 0) {
                    cout << "\nРозклад порожній!\n";
                } else {
                    editTrain(trains, trainCount);
                }
                break;
            }
            
            case 4: {
                // Відображення розкладу
                if (trains == nullptr || trainCount == 0) {
                    cout << "\nРозклад порожній! Спочатку додайте дані.\n";
                } else {
                    displayTrainArray(trains, trainCount);
                }
                break;
            }
            
            case 5: {
                // Сортування за станцією призначення
                if (trains == nullptr || trainCount == 0) {
                    cout << "\nРозклад порожній!\n";
                } else {
                    sortByDestination(trains, trainCount);
                    cout << "\nРозклад відсортовано за станцією призначення.\n";
                }
                break;
            }
            
            case 6: {
                // Сортування за часом відправлення
                if (trains == nullptr || trainCount == 0) {
                    cout << "\nРозклад порожній!\n";
                } else {
                    sortByDepartureTime(trains, trainCount);
                    cout << "\nРозклад відсортовано за часом відправлення.\n";
                }
                break;
            }
            
            case 7: {
                // Фільтрація за часом
                if (trains == nullptr || trainCount == 0) {
                    cout << "\nРозклад порожній!\n";
                } else {
                    filterTrainsAfterTime(trains, trainCount);
                }
                break;
            }
            
            case 8: {
                // Збереження у файл
                if (trains == nullptr || trainCount == 0) {
                    cout << "\nНемає даних для збереження!\n";
                } else {
                    string filename = getNonEmptyString("\nВведіть ім'я файлу для збереження: ");
                    if (saveToFile(trains, trainCount, filename)) {
                        cout << "\nРозклад успішно збережено у файл '" << filename << "'.\n";
                    } else {
                        cout << "\nПомилка при збереженні у файл!\n";
                    }
                }
                break;
            }
            
            case 9: {
                // Завантаження з файлу
                if (trains != nullptr) {
                    cout << "\nУвага! Існуючі дані будуть замінені. Продовжити? (1-так, 0-ні): ";
                    int confirm;
                    cin >> confirm;
                    clearInputStream();
                    if (confirm != 1) break;
                    deleteTrainArray(trains);
                    trainCount = 0;
                }
                
                string filename = getNonEmptyString("\nВведіть ім'я файлу для завантаження: ");
                if (loadFromFile(trains, trainCount, filename)) {
                    cout << "\nРозклад успішно завантажено з файлу '" << filename << "'.\n";
                    cout << "Завантажено записів: " << trainCount << "\n";
                } else {
                    cout << "\nПомилка при завантаженні з файлу!\n";
                }
                break;
            }
            
            case 0:
                cout << "\nЗавершення роботи програми...\n";
                break;
                
            default:
                cout << "\nНевірний вибір! Спробуйте ще раз.\n";
        }
        
        if (choice != 0) {
            cout << "\nНатисніть Enter для продовження...";
            cin.get();
        }
        
    } while(choice != 0);
    
    // Очищення пам'яті
    deleteTrainArray(trains);
    
    return 0;
}

// Функція відображення меню
void showMenu() {
    cout << "\n=============================================\n";
    cout << "            ГОЛОВНЕ МЕНЮ                     \n";
    cout << "=============================================\n";
    cout << "       КОРЕГУВАННЯ РОЗКЛАДУ:\n";
    cout << "1. Додати нову електричку\n";
    cout << "2. Видалити електричку\n";
    cout << "3. Редагувати інформацію про електричку\n";
    cout << "---------------------------------------------\n";
    cout << "       ПЕРЕГЛЯД ТА СОРТУВАННЯ:\n";
    cout << "4. Відобразити весь розклад\n";
    cout << "5. Сортувати за станцією призначення\n";
    cout << "6. Сортувати за часом відправлення\n";
    cout << "7. Показати електрички після вказаного часу\n";
    cout << "---------------------------------------------\n";
    cout << "       РОБОТА З ФАЙЛАМИ:\n";
    cout << "8. Зберегти розклад у файл\n";
    cout << "9. Завантажити розклад з файлу\n";
    cout << "---------------------------------------------\n";
    cout << "0. Вихід\n";
    cout << "=============================================\n";
    cout << "Ваш вибір: ";
}

// Функція отримання вибору з меню
int getMenuChoice() {
    int choice;
    while (!(cin >> choice)) {
        clearInputStream();
        cout << "Помилка! Введіть ціле число: ";
    }
    clearInputStream();
    return choice;
}

// Функція очищення вхідного потоку
void clearInputStream() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Функція отримання додатного цілого числа
int getPositiveInteger(const string& prompt) {
    int value;
    do {
        cout << prompt;
        while (!(cin >> value)) {
            clearInputStream();
            cout << "Помилка! Введіть ціле число: ";
        }
        clearInputStream();
        
        if (value <= 0) {
            cout << "Число має бути додатним! Спробуйте ще раз.\n";
        }
    } while (value <= 0);
    
    return value;
}

// Функція отримання непорожнього рядка
string getNonEmptyString(const string& prompt) {
    string value;
    do {
        cout << prompt;
        getline(cin, value);
        
        if (value.empty()) {
            cout << "Рядок не може бути порожнім! Спробуйте ще раз.\n";
        }
    } while (value.empty());
    
    return value;
}

// Функція створення динамічного масиву
Train* createTrainArray(int size) {
    return new Train[size];
}

// Функція видалення динамічного масиву
void deleteTrainArray(Train*& array) {
    if (array != nullptr) {
        delete[] array;
        array = nullptr;
    }
}

// Функція зміни розміру масиву
void resizeTrainArray(Train*& array, int& currentSize, int newSize) {
    Train* newArray = createTrainArray(newSize);
    
    int copySize = (currentSize < newSize) ? currentSize : newSize;
    for (int i = 0; i < copySize; i++) {
        newArray[i] = array[i];
    }
    
    deleteTrainArray(array);
    array = newArray;
    currentSize = newSize;
}

// Функція перевірки валідності часу
bool isValidTime(int hours, int minutes) {
    return (hours >= 0 && hours < 24 && minutes >= 0 && minutes < 60);
}

// Функція введення часу
Time inputTime() {
    Time time;
    do {
        cout << "  Година (0-23): ";
        while (!(cin >> time.hours)) {
            clearInputStream();
            cout << "  Помилка! Введіть число: ";
        }
        
        cout << "  Хвилини (0-59): ";
        while (!(cin >> time.minutes)) {
            clearInputStream();
            cout << "  Помилка! Введіть число: ";
        }
        clearInputStream();
        
        if (!isValidTime(time.hours, time.minutes)) {
            cout << "Невірний формат часу! Спробуйте ще раз.\n";
        }
    } while (!isValidTime(time.hours, time.minutes));
    
    return time;
}

// Функція порівняння часу (-1: t1<t2, 0: t1==t2, 1: t1>t2)
int compareTime(const Time& t1, const Time& t2) {
    if (t1.hours < t2.hours) return -1;
    if (t1.hours > t2.hours) return 1;
    if (t1.minutes < t2.minutes) return -1;
    if (t1.minutes > t2.minutes) return 1;
    return 0;
}

// Функція перетворення часу в рядок
string timeToString(const Time& time) {
    string result;
    if (time.hours < 10) result += "0";
    result += to_string(time.hours) + ":";
    if (time.minutes < 10) result += "0";
    result += to_string(time.minutes);
    return result;
}

// Функція введення типу електрички
TrainType inputTrainType() {
    int type;
    do {
        cout << "\nТип електрички:\n";
        cout << "  1 - Звичайний\n";
        cout << "  2 - Підвищеного комфорту\n";
        cout << "  3 - Швидкісний експрес\n";
        cout << "Виберіть тип (1-3): ";
        
        while (!(cin >> type)) {
            clearInputStream();
            cout << "Помилка! Введіть число: ";
        }
        clearInputStream();
        
        if (type < 1 || type > 3) {
            cout << "Невірний вибір! Виберіть від 1 до 3.\n";
        }
    } while (type < 1 || type > 3);
    
    return static_cast<TrainType>(type);
}

// Функція перетворення типу електрички в рядок
string trainTypeToString(TrainType type) {
    switch(type) {
        case REGULAR: return "Звичайний";
        case COMFORT: return "Підвищ. комфорту";
        case EXPRESS: return "Швидк. експрес";
        default: return "Невідомий";
    }
}

// Функція введення даних електрички
void inputTrainData(Train& train) {
    train.destination = getNonEmptyString("Станція призначення: ");
    train.type = inputTrainType();
    cout << "Час відправлення:\n";
    train.departureTime = inputTime();
}

// Функція відображення однієї електрички
void displayTrain(const Train& train, int index) {
    cout << left << setw(5) << index + 1
         << setw(25) << train.destination
         << setw(22) << trainTypeToString(train.type)
         << setw(10) << timeToString(train.departureTime) << "\n";
}

// Функція відображення всього розкладу
void displayTrainArray(const Train* array, int size) {
    cout << "\n==================================================================\n";
    cout << "                      РОЗКЛАД ЕЛЕКТРИЧОК                          \n";
    cout << "==================================================================\n";
    cout << left << setw(5) << "№"
         << setw(25) << "Станція призначення"
         << setw(22) << "Тип"
         << setw(10) << "Час" << "\n";
    cout << "------------------------------------------------------------------\n";
    
    for (int i = 0; i < size; i++) {
        displayTrain(array[i], i);
    }
    
    cout << "==================================================================\n";
    cout << "Всього записів: " << size << "\n";
}

// Функція додавання нової електрички
void addTrain(Train*& array, int& size) {
    Train newTrain;
    cout << "\n=== Додавання нової електрички ===\n";
    inputTrainData(newTrain);
    
    resizeTrainArray(array, size, size + 1);
    array[size - 1] = newTrain;
}

// Функція видалення електрички
void removeTrain(Train*& array, int& size) {
    displayTrainArray(array, size);
    
    cout << "\nВведіть номер електрички для видалення (1-" << size << "): ";
    int index;
    while (!(cin >> index) || index < 1 || index > size) {
        clearInputStream();
        cout << "Невірний номер! Введіть число від 1 до " << size << ": ";
    }
    clearInputStream();
    index--; // Переводимо в 0-базовий індекс
    
    // Зсув елементів
    for (int i = index; i < size - 1; i++) {
        array[i] = array[i + 1];
    }
    
    resizeTrainArray(array, size, size - 1);
    cout << "\nЕлектричку успішно видалено!\n";
}

// Функція редагування електрички
void editTrain(Train* array, int size) {
    displayTrainArray(array, size);
    
    cout << "\nВведіть номер електрички для редагування (1-" << size << "): ";
    int index;
    while (!(cin >> index) || index < 1 || index > size) {
        clearInputStream();
        cout << "Невірний номер! Введіть число від 1 до " << size << ": ";
    }
    clearInputStream();
    index--; // Переводимо в 0-базовий індекс
    
    cout << "\n=== Редагування електрички #" << (index + 1) << " ===\n";
    cout << "Поточні дані:\n";
    cout << "  Станція: " << array[index].destination << "\n";
    cout << "  Тип: " << trainTypeToString(array[index].type) << "\n";
    cout << "  Час: " << timeToString(array[index].departureTime) << "\n\n";
    
    cout << "Введіть нові дані:\n";
    inputTrainData(array[index]);
    
    cout << "\nДані успішно оновлено!\n";
}

// Функція сортування за станцією призначення (за алфавітом)
void sortByDestination(Train* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j].destination > array[j + 1].destination) {
                Train temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Функція сортування за часом відправлення
void sortByDepartureTime(Train* array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (compareTime(array[j].departureTime, array[j + 1].departureTime) > 0) {
                Train temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

// Функція фільтрації електричок після вказаного часу
void filterTrainsAfterTime(const Train* array, int size) {
    cout << "\n=== Фільтрація за часом відправлення ===\n";
    cout << "Введіть час для пошуку:\n";
    Time searchTime = inputTime();
    
    cout << "\n==================================================================\n";
    cout << "          ЕЛЕКТРИЧКИ, ЩО ВІДПРАВЛЯЮТЬСЯ ПІСЛЯ " 
         << timeToString(searchTime) << "                  \n";
    cout << "==================================================================\n";
    cout << left << setw(5) << "№"
         << setw(25) << "Станція призначення"
         << setw(22) << "Тип"
         << setw(10) << "Час" << "\n";
    cout << "------------------------------------------------------------------\n";
    
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (compareTime(array[i].departureTime, searchTime) > 0) {
            displayTrain(array[i], count);
            count++;
        }
    }
    
    if (count == 0) {
        cout << "Електричок, що відправляються після " 
             << timeToString(searchTime) << ", не знайдено.\n";
    }
    cout << "==================================================================\n";
    cout << "Знайдено записів: " << count << "\n";
}

// Функція збереження у файл
bool saveToFile(const Train* array, int size, const string& filename) {
    ofstream file(filename);
    
    if (!file.is_open()) {
        return false;
    }
    
    file << size << "\n";
    
    for (int i = 0; i < size; i++) {
        file << array[i].destination << "\n"
             << static_cast<int>(array[i].type) << "\n"
             << array[i].departureTime.hours << " "
             << array[i].departureTime.minutes << "\n";
    }
    
    file.close();
    return true;
}

// Функція завантаження з файлу
bool loadFromFile(Train*& array, int& size, const string& filename) {
    ifstream file(filename);
    
    if (!file.is_open()) {
        return false;
    }
    
    int newSize;
    file >> newSize;
    
    if (newSize <= 0 || file.fail()) {
        file.close();
        return false;
    }
    
    file.ignore(numeric_limits<streamsize>::max(), '\n');
    
    Train* newArray = createTrainArray(newSize);
    
    for (int i = 0; i < newSize; i++) {
        getline(file, newArray[i].destination);
        
        int typeInt;
        file >> typeInt;
        newArray[i].type = static_cast<TrainType>(typeInt);
        
        file >> newArray[i].departureTime.hours;
        file >> newArray[i].departureTime.minutes;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (file.fail() || !isValidTime(newArray[i].departureTime.hours, 
                                        newArray[i].departureTime.minutes)) {
            delete[] newArray;
            file.close();
            return false;
        }
    }
    
    array = newArray;
    size = newSize;
    file.close();
    return true;
}