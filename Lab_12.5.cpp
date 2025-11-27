#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>

using namespace std;


struct Record {
    string city;
    string institute;
    string faculty;
    int intake;
    vector<string> specialties;
};


int inputInt(const string& msg, int low, int high) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x && x >= low && x <= high) return x;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Невірний ввід. Спробуйте ще.\n";
    }
}


void writeString(ofstream& fout, const string& s) {
    size_t len = s.size();
    fout.write(reinterpret_cast<char*>(&len), sizeof(len));
    fout.write(s.c_str(), len);
}

// Читання рядка
string readString(ifstream& fin) {
    size_t len;
    fin.read(reinterpret_cast<char*>(&len), sizeof(len));
    string s(len, '\0');
    fin.read(&s[0], len);
    return s;
}


void writeRecord(ofstream& fout, const Record& r) {
    writeString(fout, r.city);
    writeString(fout, r.institute);
    writeString(fout, r.faculty);
    fout.write(reinterpret_cast<const char*>(&r.intake), sizeof(r.intake));

    size_t n = r.specialties.size();
    fout.write(reinterpret_cast<char*>(&n), sizeof(n));
    for (auto& x : r.specialties) writeString(fout, x);
}

bool readRecord(ifstream& fin, Record& r) {
    if (fin.peek() == EOF) return false;

    r.city = readString(fin);
    r.institute = readString(fin);
    r.faculty = readString(fin);
    fin.read(reinterpret_cast<char*>(&r.intake), sizeof(r.intake));

    size_t n;
    fin.read(reinterpret_cast<char*>(&n), sizeof(n));
    r.specialties.resize(n);
    for (size_t i = 0; i < n; ++i) r.specialties[i] = readString(fin);

    return true;
}

void createFile(const string& fname) {
    ofstream fout(fname, ios::binary | ios::trunc);
    if (!fout) { cout << "Помилка відкриття файлу!\n"; return; }

    int n = inputInt("Скільки записів додати? ", 1, 1000);

    for (int i = 0; i < n; i++) {
        Record r;
        cout << "\n=== Запис " << (i + 1) << " ===\n";
        cout << "Місто: "; cin >> ws; getline(cin, r.city);
        cout << "Інститут: "; getline(cin, r.institute);
        cout << "Факультет: "; getline(cin, r.faculty);
        r.intake = inputInt("План прийому: ", 0, 100000);

        int k = inputInt("К-сть спеціальностей: ", 1, 50);
        r.specialties.resize(k);
        for (int j = 0; j < k; j++) {
            cout << "  Спеціальність " << j + 1 << ": ";
            getline(cin, r.specialties[j]);
        }

        writeRecord(fout, r);
    }

    cout << "Файл створено.\n";
}


void appendFile(const string& fname) {
    ofstream fout(fname, ios::binary | ios::app);
    if (!fout) { cout << "Помилка відкриття файлу!\n"; return; }

    int n = inputInt("Скільки записів додати? ", 1, 1000);

    for (int i = 0; i < n; i++) {
        Record r;
        cout << "\n=== Новий запис ===\n";
        cout << "Місто: "; cin >> ws; getline(cin, r.city);
        cout << "Інститут: "; getline(cin, r.institute);
        cout << "Факультет: "; getline(cin, r.faculty);
        r.intake = inputInt("План прийому: ", 0, 100000);

        int k = inputInt("К-сть спеціальностей: ", 1, 50);
        r.specialties.resize(k);
        for (int j = 0; j < k; j++) {
            cout << "Спеціальність " << j + 1 << ": ";
            getline(cin, r.specialties[j]);
        }

        writeRecord(fout, r);
    }

    cout << "Дані дописано.\n";
}


void printFile(const string& fname) {
    ifstream fin(fname, ios::binary);
    if (!fin) { cout << "Помилка відкриття!\n"; return; }

    Record r;
    int idx = 0;
    while (readRecord(fin, r)) {
        cout << "\n=== Запис #" << ++idx << " ===\n";
        cout << "Місто: " << r.city << "\n";
        cout << "Інститут: " << r.institute << "\n";
        cout << "Факультет: " << r.faculty << "\n";
        cout << "План прийому: " << r.intake << "\n";
        cout << "Спеціальності:\n";
        for (auto& s : r.specialties) cout << "  - " << s << "\n";
    }
}


void replaceRecord(const string& fname) {
    ifstream fin(fname, ios::binary);
    if (!fin) { cout << "Помилка відкриття!\n"; return; }

    vector<Record> all;
    Record tmp;
    while (readRecord(fin, tmp)) all.push_back(tmp);
    fin.close();

    if (all.empty()) { cout << "Файл порожній.\n"; return; }

    int idx = inputInt("Який запис замінити? ", 1, all.size());

    cout << "Введіть нові дані:\n";
    Record r;
    cout << "Місто: "; cin >> ws; getline(cin, r.city);
    cout << "Інститут: "; getline(cin, r.institute);
    cout << "Факультет: "; getline(cin, r.faculty);
    r.intake = inputInt("План прийому: ", 0, 100000);

    int k = inputInt("К-сть спеціальностей: ", 1, 50);
    r.specialties.resize(k);
    for (int i = 0; i < k; i++) {
        cout << "Спеціальність " << i + 1 << ": ";
        getline(cin, r.specialties[i]);
    }

    all[idx - 1] = r;

    ofstream fout(fname, ios::binary | ios::trunc);
    for (auto& x : all) writeRecord(fout, x);

    cout << "Запис замінено.\n";
}


void deleteRecord(const string& fname) {
    ifstream fin(fname, ios::binary);
    if (!fin) { cout << "Помилка!\n"; return; }

    vector<Record> all;
    Record tmp;
    while (readRecord(fin, tmp)) all.push_back(tmp);
    fin.close();

    if (all.empty()) { cout << "Файл порожній.\n"; return; }

    int idx = inputInt("Який запис видалити? ", 1, all.size());

    all.erase(all.begin() + idx - 1);

    ofstream fout(fname, ios::binary | ios::trunc);
    for (auto& x : all) writeRecord(fout, x);

    cout << "Видалено.\n";
}


void query1(const string& fname) {
    ifstream fin(fname, ios::binary);
    if (!fin) { cout << "Помилка!\n"; return; }

    Record r;
    cout << "\nСПЕЦІАЛЬНОСТІ з 'комп'ютерний' або 'автоматизований':\n";
    while (readRecord(fin, r)) {
        for (auto& s : r.specialties) {
            string t = s;
            for (char& c : t) c = tolower(c);
            if (t.find("комп'ютер") != string::npos || t.find("автоматизован") != string::npos)
                cout << " - " << s << "\n";
        }
    }
}

void query2(const string& fname) {
    string spec;
    cout << "Введіть спеціальність: ";
    cin >> ws; getline(cin, spec);

    ifstream fin(fname, ios::binary);
    if (!fin) { cout << "Помилка!\n"; return; }

    Record r;
    cout << "\nФакультети та інститути з '" << spec << "':\n";
    while (readRecord(fin, r)) {
        for (auto& s : r.specialties) {
            if (s == spec) {
                cout << "Місто: " << r.city
                     << ", Інститут: " << r.institute
                     << ", Факультет: " << r.faculty << "\n";
            }
        }
    }
}

void query3(const string& fname) {
    string spec;
    cout << "Введіть спеціальність: ";
    cin >> ws; getline(cin, spec);

    ifstream fin(fname, ios::binary);
    if (!fin) { cout << "Помилка!\n"; return; }

    Record r;
    Record best;
    bool found = false;
    int bestPlaces = -1;

    while (readRecord(fin, r)) {
        for (auto& s : r.specialties) {
            if (s == spec && r.intake > bestPlaces) {
                best = r;
                bestPlaces = r.intake;
                found = true;
            }
        }
    }

    if (!found) {
        cout << "Немає такої спеціальності.\n";
        return;
    }

    cout << "\nНАЙБІЛЬШЕ місць на '" << spec << "':\n";
    cout << "Місто: " << best.city << "\n";
    cout << "Інститут: " << best.institute << "\n";
    cout << "Факультет: " << best.faculty << "\n";
    cout << "Місць: " << best.intake << "\n";
}


void menu() {
    string fname;
    cout << "Введіть ім'я файлу: ";
    cin >> fname;

    while (true) {
        cout << "\n=== МЕНЮ ===\n";
        cout << "1. Створити файл\n";
        cout << "2. Доповнити файл\n";
        cout << "3. Показати файл\n";
        cout << "4. Замінити запис\n";
        cout << "5. Видалити запис\n";
        cout << "6. Запит 1\n";
        cout << "7. Запит 2\n";
        cout << "8. Запит 3\n";
        cout << "0. Вихід\n";

        int ch = inputInt("Ваш вибір: ", 0, 8);

        switch (ch) {
            case 1: createFile(fname); break;
            case 2: appendFile(fname); break;
            case 3: printFile(fname); break;
            case 4: replaceRecord(fname); break;
            case 5: deleteRecord(fname); break;
            case 6: query1(fname); break;
            case 7: query2(fname); break;
            case 8: query3(fname); break;
            case 0: return;
        }
    }
}


int main() {
    menu();
    return 0;
}
