#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

struct Student {
    string surname;
    string initials;
    int grades[5];
};

// ---------------------------
// Введення числа з перевіркою
// ---------------------------
int inputInt(const string& msg, int min = numeric_limits<int>::min(), int max = numeric_limits<int>::max()) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x && x >= min && x <= max) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // очищення буфера
            return x;
        }
        else {
            cout << "Помилка вводу. Спробуйте ще раз.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

// ---------------------------
// Введення даних одного студента
// ---------------------------
Student inputStudent() {
    Student s;
    cout << "Прізвище: ";
    cin >> s.surname;
    cout << "Ініціали: ";
    cin >> s.initials;
    for (int i = 0; i < 5; i++) {
        s.grades[i] = inputInt("Оцінка з предмету " + to_string(i + 1) + ": ", 2, 5);
    }
    return s;
}

// ---------------------------
// Додавання студента у файл
// ---------------------------
void addStudentToFile(const string& filename, const Student& s) {
    ofstream fout(filename, ios::app);
    fout << s.surname << " " << s.initials;
    for (int i = 0; i < 5; i++) fout << " " << s.grades[i];
    fout << "\n";
}

// ---------------------------
// Вивід одного студента
// ---------------------------
void printStudent(const Student& s) {
    cout << s.surname << " " << s.initials << ": ";
    for (int i = 0; i < 5; i++) cout << s.grades[i] << " ";
    cout << endl;
}

// ---------------------------
// Перевірка умов
// ---------------------------
bool allFives(const Student& s) {
    for (int i = 0; i < 5; i++) if (s.grades[i] != 5) return false;
    return true;
}

bool hasThree(const Student& s) {
    for (int i = 0; i < 5; i++) if (s.grades[i] == 3) return true;
    return false;
}

bool hasOneTwo(const Student& s) {
    int count = 0;
    for (int i = 0; i < 5; i++) if (s.grades[i] == 2) count++;
    return count == 1;
}

bool hasMoreThanOneTwo(const Student& s) {
    int count = 0;
    for (int i = 0; i < 5; i++) if (s.grades[i] == 2) count++;
    return count > 1;
}

// ---------------------------
// Вивід списку студентів за умовою
// ---------------------------
void printStudentsByCondition(const string& filename, bool (*condition)(const Student&)) {
    ifstream fin(filename);
    Student s;
    while (fin >> s.surname >> s.initials >> s.grades[0] >> s.grades[1] >> s.grades[2] >> s.grades[3] >> s.grades[4]) {
        if (condition(s)) printStudent(s);
    }
}

// ---------------------------
// Видалення студентів за умовою
// ---------------------------
void removeStudentsByCondition(const string& filename, bool (*condition)(const Student&)) {
    ifstream fin(filename);
    ofstream temp("temp.txt");
    Student s;
    while (fin >> s.surname >> s.initials >> s.grades[0] >> s.grades[1] >> s.grades[2] >> s.grades[3] >> s.grades[4]) {
        if (!condition(s)) {
            temp << s.surname << " " << s.initials;
            for (int i = 0; i < 5; i++) temp << " " << s.grades[i];
            temp << "\n";
        }
    }
    fin.close();
    temp.close();
    remove(filename.c_str());
    rename("temp.txt", filename.c_str());
}

// ---------------------------
// Меню програми
// ---------------------------
void menu() {
    string filename;
    cout << "Введіть ім'я файлу: ";
    cin >> filename;

    int choice;
    do {
        cout << "\nМеню:\n";
        cout << "1. Додати студента\n";
        cout << "2. Список всіх студентів\n";
        cout << "3. Студенти, що склали іспити тільки на 5\n";
        cout << "4. Студенти з трійками\n";
        cout << "5. Студенти з однією двійкою\n";
        cout << "6. Студенти з більше ніж однією двійкою\n";
        cout << "7. Видалити студентів з більше ніж однією двійкою\n";
        cout << "0. Вихід\n";

        choice = inputInt("Ваш вибір: ", 0, 7);

        switch (choice) {
        case 1: {
            Student s = inputStudent();
            addStudentToFile(filename, s);
            break;
        }
        case 2:
            printStudentsByCondition(filename, [](const Student&) { return true; });
            break;
        case 3:
            printStudentsByCondition(filename, allFives);
            break;
        case 4:
            printStudentsByCondition(filename, hasThree);
            break;
        case 5:
            printStudentsByCondition(filename, hasOneTwo);
            break;
        case 6:
            printStudentsByCondition(filename, hasMoreThanOneTwo);
            break;
        case 7:
            removeStudentsByCondition(filename, hasMoreThanOneTwo);
            cout << "Студенти з більше ніж однією двійкою видалені.\n";
            break;
        case 0:
            cout << "Вихід з програми.\n";
            break;
        }
    } while (choice != 0);
}

int main() {
    menu();
    return 0;
}

