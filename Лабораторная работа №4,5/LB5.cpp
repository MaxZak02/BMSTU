#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <unordered_set>
using namespace std;

struct Employee {
    string fio;
    string hireDate;
    string position;
    double baseSalary;

    Employee() : baseSalary(0) {}
    Employee(string f, string d, string p, double s)
        : fio(f), hireDate(d), position(p), baseSalary(s) {
    }

    bool operator<(const Employee& ob2) const {
        return baseSalary < ob2.baseSalary;
    }

    bool operator==(const Employee& ob2) const {
        return fio == ob2.fio && hireDate == ob2.hireDate &&
            position == ob2.position && baseSalary == ob2.baseSalary;
    }
};

ostream& operator<<(ostream& out, const Employee& ob) {
    out << "fio=" << ob.fio << " hireDate=" << ob.hireDate
        << " position=" << ob.position << " baseSalary=" << ob.baseSalary;
    return out;
}

struct EmployeeHasher {
    hash<string> shash;
    hash<double> dhash;
    size_t operator()(const Employee& ob) const {
        const size_t coef = 2'946'901;
        return coef * coef * shash(ob.fio) +
            coef * shash(ob.hireDate) +
            coef * shash(ob.position) +
            dhash(ob.baseSalary);
    }
};

int main() {
    ifstream fin("input.txt");
    set<Employee> s;
    unordered_set<Employee, EmployeeHasher> un_set;

    string fio, date, pos;
    double salary;
    while (getline(fin, fio, ';') && getline(fin, date, ';') &&
        getline(fin, pos, ';') && (fin >> salary)) {
        fin.ignore();
        Employee e(fio, date, pos, salary);
        s.insert(e);
        un_set.insert(e);
    }
    fin.close();

    cout << "set:" << endl;
    for (auto& p : s) cout << p << endl;

    cout << endl << "unordered_set:" << endl;
    for (auto& p : un_set) cout << p << endl;

    return 0;
}