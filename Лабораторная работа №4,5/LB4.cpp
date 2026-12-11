#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <deque>
#include <algorithm>
#include <iterator>

using namespace std;

class Employee {
    string fio;
    string hireDate;
    string position;
    double baseSalary;
public:
    Employee() : baseSalary(0) {}
    Employee(string f, string d, string p, double s)
        : fio(f), hireDate(d), position(p), baseSalary(s) {
    }

    bool operator<(const Employee& ob2) const {
        return baseSalary < ob2.baseSalary;
    }

    friend ostream& operator<<(ostream& out, const Employee& ob);
};

ostream& operator<<(ostream& out, const Employee& ob) {
    out << "fio=" << ob.fio << " hireDate=" << ob.hireDate
        << " position=" << ob.position << " baseSalary=" << ob.baseSalary;
    return out;
}

int main() {
    vector<Employee> vec;
    ifstream fin("input.txt");
    string fio, date, pos;
    double salary;
    while (getline(fin, fio, ';') && getline(fin, date, ';') &&
        getline(fin, pos, ';') && (fin >> salary)) {
        fin.ignore();
        vec.push_back(Employee(fio, date, pos, salary));
    }
    fin.close();

    ofstream fout("output.txt");

    fout << "Исходный контейнер:" << endl;
    for (auto& pos : vec) fout << pos << endl;

    deque<Employee> deq;
    copy(vec.begin(), vec.end(), back_inserter(deq));

    sort(vec.begin(), vec.end());

    fout << endl << "После сортировки:" << endl;
    for (auto& pos : vec) fout << pos << endl;

    fout << endl << "Скопированный контейнер:" << endl;
    for (auto& pos : deq) fout << pos << endl;

    fout.close();
    return 0;
}