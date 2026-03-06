#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

struct Student {
    char name[50];
    char faculty[50];
    float average;
};

// Functions
void addStudent(Student*& arr, int& size);
void showStudents(Student* arr, int size);
void searchStudent(Student* arr, int size);
void sortStudents(Student* arr, int size);
void saveToFile(Student* arr, int size);
void loadFromFile(Student*& arr, int& size);

int main() {
    setlocale(LC_ALL, "ukr");

    Student* students = nullptr;
    int size = 0;
    int choice;

    do {
        cout << "\nMenu:\n";
        cout << "1. Add student\n";
        cout << "2. Show all students\n";
        cout << "3. Search for a student by name\n";
        cout << "4. Sort by GPA\n";
        cout << "5. Save to file\n";
        cout << "6. Load from file\n";
        cout << "0. Exit\n";
        cout << ">> ";
        cin >> choice;
        cin.ignore(1000, '\n');

        switch (choice) {
        case 1: addStudent(students, size); break;
        case 2: showStudents(students, size); break;
        case 3: searchStudent(students, size); break;
        case 4: sortStudents(students, size); break;
        case 5: saveToFile(students, size); break;
        case 6: loadFromFile(students, size); break;
        case 0: break;
        default: cout << "Invalid choice\n";
        }

    } while (choice != 0);

    delete[] students;
    return 0;
}

// ================== ADD ==================
void addStudent(Student*& arr, int& size) {
    Student s;
    cout << "Full name: ";
    cin.getline(s.name, 50);
    cout << "Faculty: ";
    cin.getline(s.faculty, 50);
    cout << "GPA: ";
    cin >> s.average;
    cin.ignore(1000, '\n');

    Student* temp = new Student[size + 1];
    for (int i = 0; i < size; i++)
        temp[i] = arr[i];
    temp[size] = s;

    delete[] arr;
    arr = temp;
    size++;
}

// ================== SHOW ==================
void showStudents(Student* arr, int size) {
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ". " << arr[i].name
            << " (Faculty: " << arr[i].faculty
            << ", GPA: " << arr[i].average << ")\n";
    }
}

// ================== SEARCH ==================
void searchStudent(Student* arr, int size) {
    char key[50];
    cout << "Enter name to search: ";
    cin.getline(key, 50);

    bool found = false;
    for (int i = 0; i < size; i++) {
        if (strstr(arr[i].name, key) != nullptr) {
            cout << arr[i].name << " - " << arr[i].faculty
                << " - " << arr[i].average << "\n";
            found = true;
        }
    }

    if (!found) cout << "Student not found!\n";
}

// ================== SORT ==================
void sortStudents(Student* arr, int size) {
    for (int i = 0; i < size - 1; i++)
        for (int j = 0; j < size - i - 1; j++)
            if (arr[j].average < arr[j + 1].average)
                swap(arr[j], arr[j + 1]);
}

// ================== SAVE ==================
void saveToFile(Student* arr, int size) {
    char loc[100];
    cout << "Enter file path (use double \\\\ or /): ";
    cin.getline(loc, 100);

    ofstream file(loc);
    if (!file) {
        cout << "Cannot open file for writing!\n";
        return;
    }

    file << size << "\n";
    for (int i = 0; i < size; i++) {
        file << arr[i].name << "\n";
        file << arr[i].faculty << "\n";
        file << arr[i].average << "\n";
    }

    file.close();
    cout << "Data saved to '" << loc << "'\n";
}

// ================== LOAD ==================
void loadFromFile(Student*& arr, int& size) {
    char loc[100];
    cout << "Enter file path to load (use double \\\\ or /): ";
    cin.getline(loc, 100);

    ifstream file(loc);
    if (!file) {
        cout << "File was not found!\n";
        return;
    }

    file >> size;
    file.ignore(1000, '\n');

    delete[] arr;
    arr = new Student[size];

    for (int i = 0; i < size; i++) {
        file.getline(arr[i].name, 50);
        file.getline(arr[i].faculty, 50);
        file >> arr[i].average;
        file.ignore(1000, '\n');
    }

    file.close();
    cout << "Data loaded from '" << loc << "'\n";
}