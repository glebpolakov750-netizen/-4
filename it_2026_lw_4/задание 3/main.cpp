#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
using namespace std;

int readNumbers(string line, double arr[], int maxSize)
{
    int cnt = 0;
    istringstream ss(line);
    double x;
    while (ss >> x && cnt < maxSize)
    {
        arr[cnt] = x;
        cnt++;
    }
    return cnt;
}

double getMean(double arr[], int n)
{
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += arr[i];
    return sum / n;
}

double getStdDev(double arr[], int n, double mean)
{
    double sum = 0;
    for (int i = 0; i < n; i++)
        sum += (arr[i] - mean) * (arr[i] - mean);
    return sqrt(sum / n);
}

void appendLine(string fname, string text)
{
    ofstream f(fname, ios::app);
    f << text << endl;
    f.close();
}

int main()
{
    setlocale(LC_ALL, "RU");

    string fname;
    cout << "Введите имя файла: ";
    cin >> fname;
    cin.ignore();

    ifstream fin(fname);
    if (!fin.is_open())
    {
        cout << "Файл не найден!" << endl;
        return 1;
    }

    string line;
    getline(fin, line);
    fin.close();

    double arr[1000];
    int n = readNumbers(line, arr, 1000);

    if (n == 0)
    {
        cout << "Чисел нет!" << endl;
        return 1;
    }

    double mean = getMean(arr, n);
    double stddev = getStdDev(arr, n, mean);

    cout << "Чисел: " << n << endl;
    cout << "Среднее (мат. ожидание): " << mean << endl;
    cout << "СКО: " << stddev << endl;

    appendLine(fname, "mean=" + to_string(mean) + " sko=" + to_string(stddev));

    cout << endl << "Содержимое файла:" << endl;
    ifstream fin2(fname);
    string l;
    while (getline(fin2, l))
        cout << l << endl;
    fin2.close();

    cout << endl << "Нажмите Enter для завершения...";
    cin.get();

    return 0;
}
