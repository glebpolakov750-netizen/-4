#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
using namespace std;

bool parseLine(string line, double &x, double &y)
{
    istringstream ss(line);
    if (ss >> x >> y)
        return true;
    return false;
}

double distance(double x1, double y1, double x2, double y2)
{
    return sqrt((x2 - x1)*(x2 - x1) + (y2 - y1)*(y2 - y1));
}

void addDist(double &total, double d)
{
    total = total + d;
}

int main()
{
    setlocale(LC_ALL, "RU");

    string fname;
    cout << "Введите имя файла: ";
    cin >> fname;
    cin.ignore();

    ifstream f1(fname);
    if (!f1.is_open())
    {
        cout << "Файл не найден!" << endl;
        return 1;
    }

    cout << endl << "Маршрут из файла:" << endl;
    string line;
    while (getline(f1, line))
        cout << line << endl;
    f1.close();

    ifstream f2(fname);
    double totalLen = 0;
    double x1, y1, x2, y2;
    bool firstPoint = true;

    while (getline(f2, line))
    {
        if (line == "") continue;

        if (firstPoint)
        {
            parseLine(line, x1, y1);
            firstPoint = false;
        }
        else
        {
            parseLine(line, x2, y2);
            double d = distance(x1, y1, x2, y2);
            addDist(totalLen, d);
            x1 = x2;
            y1 = y2;
        }
    }
    f2.close();

    cout << endl << "Длина маршрута: " << totalLen << endl;
    cout << endl << "Нажмите Enter для завершения...";
    cin.get();

    return 0;
}
