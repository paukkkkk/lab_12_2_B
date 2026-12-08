// Лабораторна робота № 12. Бінарні файли
// Завдання 12.2 (рівень B, варіант 20). Послідовний пошук у бінарному файлі

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>

using namespace std;

const int SURNAME_LEN = 20;     // максимальна довжина прізвища разом з '\0'
const int SUBJECTS = 5;         // кількість предметів для підрахунку оцінок "3"

enum Specialty                  // перелік спеціальностей
{
    COMP_SCIENCE,               // Комп'ютерні науки
    INFORMATICS,                // Інформатика
    MATH_ECONOMICS,             // Математика та економіка
    PHYSICS_INFORMATICS,        // Фізика та інформатика
    LABOR_TRAINING              // Трудове навчання
};

union ThirdMark                 // об'єднання для третьої оцінки
{
    int programming;            // Комп'ютерні науки
    int numMethods;             // Інформатика
    int pedagogy;               // інші спеціальності
};

struct Student                  // структура даних про студента
{
    char surname[SURNAME_LEN];  // прізвище
    int course;                 // курс
    Specialty specialty;        // спеціальність
    int physics;                // оцінка з фізики
    int math;                   // оцінка з математики
    ThirdMark third;            // третя оцінка
};

// ---------------------------------------------------------------- допоміжні

void CopyString(char* dest, const char* src, int maxLen)
{
    int i = 0;
    while (i < maxLen - 1 && src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

const char* SpecialtyName(Specialty s)
{
    switch (s)
    {
    case COMP_SCIENCE:        return "Computer Science";
    case INFORMATICS:         return "Informatics";
    case MATH_ECONOMICS:      return "Math and Economics";
    case PHYSICS_INFORMATICS: return "Physics and Informatics";
    default:                  return "Labor Training";
    }
}

const char* SubjectName(int i)
{
    switch (i)
    {
    case 0:  return "Physics";
    case 1:  return "Math";
    case 2:  return "Programming";
    case 3:  return "Numerical methods";
    default: return "Pedagogy";
    }
}

const char* ThirdSubjectName(Specialty s)
{
    switch (s)
    {
    case COMP_SCIENCE: return "Programming";
    case INFORMATICS:  return "Numerical methods";
    default:           return "Pedagogy";
    }
}

int GetThirdMark(const Student& s)
{
    switch (s.specialty)
    {
    case COMP_SCIENCE: return s.third.programming;
    case INFORMATICS:  return s.third.numMethods;
    default:           return s.third.pedagogy;
    }
}

void SetThirdMark(Student& s, int mark)
{
    switch (s.specialty)
    {
    case COMP_SCIENCE: s.third.programming = mark; break;
    case INFORMATICS:  s.third.numMethods = mark; break;
    default:           s.third.pedagogy = mark; break;
    }
}

double AverageMark(const Student& s)
{
    return (s.physics + s.math + GetThirdMark(s)) / 3.0;
}

// ------------------------------------------------------------------- введення

int ReadInt(const char* prompt, int min, int max)
{
    int x;
    while (true)
    {
        cout << prompt;
        if (cin >> x && x >= min && x <= max)
        {
            cin.ignore(10000, '\n');
            return x;
        }
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "error! enter integer from " << min << " to " << max << endl;
    }
}

void ReadSurname(char* surname, int size)
{
    while (true)
    {
        cout << "surname: ";
        cin.getline(surname, size);
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "error! surname is too long" << endl;
        }
        else if (surname[0] == '\0')
        {
            cout << "error! surname is empty" << endl;
        }
        else
            return;
    }
}

Specialty ReadSpecialty()
{
    cout << "specialties:" << endl;
    for (int i = 0; i < 5; i++)
        cout << "  " << i + 1 << " - " << SpecialtyName((Specialty)i) << endl;
    return (Specialty)(ReadInt("specialty (1-5): ", 1, 5) - 1);
}

Student ReadStudent()
{
    Student s;
    ReadSurname(s.surname, SURNAME_LEN);
    s.course = ReadInt("course (1-6): ", 1, 6);
    s.specialty = ReadSpecialty();
    s.physics = ReadInt("physics mark (2-5): ", 2, 5);
    s.math = ReadInt("math mark (2-5): ", 2, 5);
    cout << ThirdSubjectName(s.specialty);
    SetThirdMark(s, ReadInt(" mark (2-5): ", 2, 5));
    return s;
}

bool AskContinue()
{
    char ch;
    cout << "continue? (y/n): ";
    cin >> ch;
    cin.ignore(10000, '\n');
    return ch == 'y' || ch == 'Y';
}

// ------------------------------------------------------------ робота з файлом

bool CreateBIN(const char* fname)           // формування бінарного файлу
{
    ofstream fout(fname, ios::binary);
    if (!fout)
        return false;

    Student s;
    do
    {
        s = ReadStudent();
        fout.write((char*)&s, sizeof(Student));
    } while (AskContinue());

    fout.close();
    cout << endl;
    return true;
}

void PrintLine()
{
    string line(121, '-'); 
    cout << line << endl;
}

void PrintTableHeader()
{
    cout << endl << "                              LIST OF STUDENTS" << endl;
    PrintLine();
    cout << "| " << left
        << setw(4) << "No" << " | "
        << setw(20) << "Surname" << " | "
        << setw(6) << "Course" << " | "
        << setw(24) << "Specialty" << " | "
        << setw(7) << "Physics" << " | "
        << setw(6) << "Math" << " | "
        << setw(9) << "Program." << " | "
        << setw(9) << "NumMeth." << " | "
        << setw(8) << "Pedag." << " |" << endl;
    PrintLine();
}

void PrintMarkCell(int mark, bool filled, int width)
{
    if (filled)
        cout << right << setw(width) << mark;
    else
        cout << setw(width) << "";
}

void PrintStudentRow(int number, const Student& s)
{
    int third = GetThirdMark(s);
    cout << "| " << right << setw(4) << number << " | "
        << left << setw(20) << s.surname << " | "
        << right << setw(6) << s.course << " | "
        << left << setw(24) << SpecialtyName(s.specialty) << " | ";
    PrintMarkCell(s.physics, true, 7);  cout << " | ";
    PrintMarkCell(s.math, true, 6);     cout << " | ";
    PrintMarkCell(third, s.specialty == COMP_SCIENCE, 9); cout << " | ";
    PrintMarkCell(third, s.specialty == INFORMATICS, 9);  cout << " | ";
    PrintMarkCell(third, s.specialty != COMP_SCIENCE && s.specialty != INFORMATICS, 8);
    cout << " |" << endl;
}

bool PrintBIN(const char* fname)            // виведення файлу у вигляді таблиці
{
    ifstream fin(fname, ios::binary);
    if (!fin)
        return false;

    PrintTableHeader();
    Student s;
    int i = 0;
    while (fin.read((char*)&s, sizeof(Student)))
    {
        i++;
        PrintStudentRow(i, s);
    }
    PrintLine();
    fin.close();
    cout << endl;
    return true;
}

// ---------------------------------------------------------------- завдання 1

bool FindMinAverageMark(const char* fname, double& minAvg)
{
    ifstream f(fname, ios::binary);
    if (!f)
        return false;

    Student s;
    if (!f.read((char*)&s, sizeof(Student)))
    {
        f.close();
        return false;
    }

    minAvg = AverageMark(s);
    while (f.read((char*)&s, sizeof(Student)))
    {
        double avg = AverageMark(s);
        if (avg < minAvg)
            minAvg = avg;
    }

    f.close();
    return true;
}

bool FindFirstSurnameWithAvg(const char* fname, double targetAvg, char* surname, int maxLen)
{
    ifstream f(fname, ios::binary);
    if (!f)
        return false;

    Student s;
    while (f.read((char*)&s, sizeof(Student)))
    {
        if (fabs(AverageMark(s) - targetAvg) < 1e-9)
        {
            CopyString(surname, s.surname, maxLen);
            f.close();
            return true;
        }
    }

    f.close();
    return false;
}

// ---------------------------------------------------------------- завдання 2

bool CountSatisfactory(const char* fname, int counts[])
{
    ifstream f(fname, ios::binary);
    if (!f)
        return false;

    for (int i = 0; i < SUBJECTS; i++)
        counts[i] = 0;

    Student s;
    while (f.read((char*)&s, sizeof(Student)))
    {
        if (s.physics == 3) counts[0]++;
        if (s.math == 3)    counts[1]++;
        if (GetThirdMark(s) == 3)
        {
            switch (s.specialty)
            {
            case COMP_SCIENCE: counts[2]++; break;
            case INFORMATICS:  counts[3]++; break;
            default:           counts[4]++; break;
            }
        }
    }

    f.close();
    return true;
}

void PrintSatisfactory(const int counts[])
{
    for (int i = 0; i < SUBJECTS; i++)
        cout << "  " << left << setw(18) << SubjectName(i) << ": " << counts[i] << endl;
}

int main()
{
    char fname[100];
    cout << "enter file name: ";
    cin >> fname;
    cin.ignore(10000, '\n');

    if (!CreateBIN(fname))
    {
        cout << "error: cannot create file " << fname << endl;
        return 1;
    }

    PrintBIN(fname);

    // 1. студент з найменшим середнім балом
    double minAvg;
    char minSurname[SURNAME_LEN];
    if (!FindMinAverageMark(fname, minAvg))
        cout << "file is empty" << endl;
    else if (FindFirstSurnameWithAvg(fname, minAvg, minSurname, SURNAME_LEN))
        cout << "student with the lowest average mark: " << minSurname << endl;

    cout << endl;

    // 2. кількість оцінок "задовільно" з кожного предмету
    int counts[SUBJECTS];
    if (CountSatisfactory(fname, counts))
    {
        cout << "number of satisfactory marks (3) by subject:" << endl;
        PrintSatisfactory(counts);
    }

    return 0;
}