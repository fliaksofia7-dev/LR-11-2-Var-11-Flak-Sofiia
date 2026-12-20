#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

enum Specialty { CS, INFORMATICS, MATH_ECON, PHYS_INF, LABOR };

struct Student
{
    char surname[30];
    int course;
    Specialty spec;
    int physics;
    int math;
    union
    {
        int programming;
        int numerical;
        int pedagogy;
    };
};

// Створює бінарний файл студентів
void CreateStudentFile(const string& filename)
{
    ofstream file(filename, ios::binary);
    if (!file)
    {
        cout << "Помилка створення файлу.\n";
        return;
    }

    int n;
    cout << "Кількість студентів: ";
    cin >> n;

    Student s{};
    for (int i = 0; i < n; i++)
    {
        cout << "\nСтудент " << i + 1 << ":\nПрізвище: ";
        cin.ignore();
        cin.getline(s.surname, 30);
        cout << "Курс: ";
        cin >> s.course;
        int sp;
        cout << "Спеціальність (0-CS 1-Інф 2-Мат 3-Фіз 4-Труд): ";
        cin >> sp;
        s.spec = (Specialty)sp;
        cout << "Фізика Математика: ";
        cin >> s.physics >> s.math;
        if (s.spec == CS) { cout << "Програмування: "; cin >> s.programming; }
        else if (s.spec == INFORMATICS) { cout << "Чис. методи: "; cin >> s.numerical; }
        else { cout << "Педагогіка: "; cin >> s.pedagogy; }
        file.write((char*)&s, sizeof(s));
    }
    file.close();
}

// Виводить файл у вигляді таблиці
void DisplayFile(const string& filename)
{
    ifstream file(filename, ios::binary);
    Student s;
    int num = 1;
    cout << "\nТаблиця:\n";
    while (file.read((char*)&s, sizeof(s)))
    {
        cout << num++ << ". " << left << setw(15) << s.surname
             << " Курс:" << s.course << " Фіз:" << s.physics << " Мат:" << s.math << endl;
    }
    file.close();
}

// Підраховує кількість оцінок «3» з кожного предмету
void CountSatisfactory(const string& filename, int& phys, int& math, int& third)
{
    phys = math = third = 0;
    ifstream file(filename, ios::binary);
    Student s;
    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.physics == 3) phys++;
        if (s.math == 3) math++;
        int t = (s.spec == CS) ? s.programming :
                (s.spec == INFORMATICS) ? s.numerical : s.pedagogy;
        if (t == 3) third++;
    }
    file.close();
}

// Виводить прізвища студентів з оцінками 4 або 5 з фізики і математики
void PrintGoodStudents(const string& filename)
{
    ifstream file(filename, ios::binary);
    Student s;
    cout << "\nСтуденти з оцінками 4 або 5 з фізики і математики:\n";
    bool found = false;
    while (file.read((char*)&s, sizeof(s)))
    {
        if ((s.physics == 4 || s.physics == 5) && (s.math == 4 || s.math == 5))
        {
            cout << s.surname << endl;
            found = true;
        }
    }
    if (!found)
        cout << "Таких студентів немає.\n";
    file.close();
}

int main()
{
    string filename;
    cout << "Ім’я файлу: ";
    cin >> filename;

    CreateStudentFile(filename);
    DisplayFile(filename);

    int p, m, t;
    CountSatisfactory(filename, p, m, t);
    cout << "\nКількість оцінок «3»: фізика=" << p << ", математика=" << m << ", третій=" << t << endl;

    PrintGoodStudents(filename);

    return 0;
}
