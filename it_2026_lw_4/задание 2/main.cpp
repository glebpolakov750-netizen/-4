#include <iostream>
#include <fstream>
using namespace std;

int countLetters(string name)
{
    int cnt = 0;
    for (int i = 0; i < (int)name.length(); i++)
    {
        unsigned char c = (unsigned char)name[i];
        if (c != ' ')
            cnt++;
    }
    return cnt;
}

string makeLine(string name, int cnt)
{
    return name + " " + to_string(cnt);
}

int main()
{
    setlocale(LC_ALL, "RU");

    string fname;
    cout << "Введите имя файла: ";
    cin >> fname;
    cin.ignore();

    ofstream fout(fname, ios::app);

    cout << "Вводите имена (пустая строка = стоп):" << endl;

    while (true)
    {
        string name;
        cout << "> ";
        getline(cin, name);

        if (name == "")
            break;

        int cnt = countLetters(name);
        fout << makeLine(name, cnt) << endl;
    }

    fout.close();

    cout << endl << "Содержимое файла:" << endl;
    ifstream fin(fname);
    string line;
    while (getline(fin, line))
        cout << line << endl;
    fin.close();

    cout << endl << "Нажмите Enter для завершения...";
    cin.get();
    return 0;
}
