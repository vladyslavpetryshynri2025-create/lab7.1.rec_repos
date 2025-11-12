#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <time.h>
#include <locale.h>
#include <windows.h>

using namespace std;

void Create(int** d, const int rowCount, const int colCount, const int Low, const int High, int i, int j);
void Print(int** d, const int rowCount, const int colCount, int i, int j);
void Sort(int** d, const int rowCount, const int colCount, int i1 = 0);
void Change(int** d, const int row1, const int row2, const int colCount, int j = 0);
void Sum(int** d, const int rowCount, const int colCount, int i, int j, int& S);
void Count(int** d, const int rowCount, const int colCount, int& N, int i, int j);
void Replace(int** d, const int rowCount, const int colCount, int i = 0, int j = 0);


int main()
{
    setlocale(LC_ALL, "Ukrainian");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    srand((unsigned)time(NULL));

    const int rowCount = 9;
    const int colCount = 5;

    int Low = -31;
    int High = 54;

    int S = 0;
    int N = 0;

    int** D = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
    {
        D[i] = new int[colCount];
    }

    Create(D, rowCount, colCount, Low, High, 0, 0);
    cout << "Початковий масив:" << endl;
    Print(D, rowCount, colCount, 0, 0);
    cout << "------------------------------------------" << endl;

    Sort(D, rowCount, colCount);
    cout << "Впорядкований масив:" << endl;
    Print(D, rowCount, colCount, 0, 0);
    cout << "------------------------------------------" << endl;

    Count(D, rowCount, colCount, N, 0, 0);
    Sum(D, rowCount, colCount, 0, 0, S);
    cout << "Кількість елементів масиву (додатні, крім кратних 5): " << N << endl;
    cout << "Сума елементів масиву (додатні, крім кратних 5): " << S << endl;
    cout << "------------------------------------------" << endl;

    Replace(D, rowCount, colCount);
    cout << "Масив з заміною:" << endl;
    Print(D, rowCount, colCount, 0, 0);
    cout << "------------------------------------------" << endl;


    for (int i = 0; i < rowCount; i++)
        delete[] D[i];
    delete[] D;

    return 0;
}

void Create(int** d, const int rowCount, const int colCount, const int Low, const int High, int i, int j)
{
    d[i][j] = Low + rand() % (High - Low + 1);
    if (j < colCount - 1)
        Create(d, rowCount, colCount, Low, High, i, j + 1);
    else
        if (i < rowCount - 1)
            Create(d, rowCount, colCount, Low, High, i + 1, 0);
}

void Print(int** d, const int rowCount, const int colCount, int i, int j)
{
    cout << setw(5) << d[i][j];
    if (j < colCount - 1)
        Print(d, rowCount, colCount, i, j + 1);
    else
        if (i < rowCount - 1)
        {
            cout << endl;
            Print(d, rowCount, colCount, i + 1, 0);
        }
        else
            cout << endl << endl;
}

void Sort(int** d, const int rowCount, const int colCount, int i1)
{
    if (rowCount <= 1)
    {
        return;
    }

    if (i1 >= rowCount - 1)
    {
        Sort(d, rowCount - 1, colCount, 0);
        return;
    }

    if ((d[i1][0] > d[i1 + 1][0]) 
        ||
        (d[i1][0] == d[i1 + 1][0] && 
            d[i1][1] < d[i1 + 1][1]) 
        ||
        (d[i1][0] == d[i1 + 1][0] && 
            d[i1][1] == d[i1 + 1][1] &&
            d[i1][3] > d[i1 + 1][3])) 
    {
        Change(d, i1, i1 + 1, colCount);
    }
    Sort(d, rowCount, colCount, i1 + 1);
}

void Change(int** d, const int row1, const int row2, const int colCount, int j)
{
    if (j == colCount)
    {
        return;
    }

    int tmp = d[row1][j];
    d[row1][j] = d[row2][j];
    d[row2][j] = tmp;

    Change(d, row1, row2, colCount, j + 1);
}

void Count(int** d, const int rowCount, const int colCount, int& N, int i, int j)
{
    if (i == rowCount)
    {
        return;
    }

    if (d[i][j] > 0 && d[i][j] % 5 != 0)
    {
        N++;
    }

    if (j + 1 < colCount)
    {
        Count(d, rowCount, colCount, N, i, j + 1);
    }
    else
    {
        Count(d, rowCount, colCount, N, i + 1, 0);
    }
}

void Sum(int** d, const int rowCount, const int colCount, int i, int j, int& S)
{
    if (d[i][j] > 0 && d[i][j] % 5 != 0)
        S += d[i][j];

    if (j < colCount - 1)
        Sum(d, rowCount, colCount, i, j + 1, S);
    else
        if (i < rowCount - 1)
            Sum(d, rowCount, colCount, i + 1, 0, S);
}

void Replace(int** d, const int rowCount, const int colCount, int i, int j)
{
    if (i == rowCount)
    {
        return;
    }

    if (d[i][j] > 0 && d[i][j] % 5 != 0)
    {
        d[i][j] = 0;
    }

    if (j + 1 < colCount)
    {
        Replace(d, rowCount, colCount, i, j + 1);
    }
    else
    {
        Replace(d, rowCount, colCount, i + 1, 0);
    }
}