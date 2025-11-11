#include <iostream>
#include <iomanip>
#include <time.h>
using namespace std;

void Create(int** b, const int rowCount, const int colCount, const int Low, const int High, int i = 0, int j = 0);
void Print(int** b, const int rowCount, const int colCount, int i = 0, int j = 0);
void Sort(int** b, const int rowCount, const int colCount, int i0 = 0, int i1 = 0);
void Change(int** b, const int row1, const int row2, const int colCount, int j = 0);
void Calc(int** b, const int rowCount, const int colCount, int& S, int& k, int i = 0, int j = 0);

int main()
{
    srand((unsigned)time(NULL));

    int Low = 8;
    int High = 73;
    int rowCount = 7;
    int colCount = 6;

    int** b = new int* [rowCount];
    for (int i = 0; i < rowCount; i++)
        b[i] = new int[colCount];

    cout << "Початкова матриця:" << endl;
    Create(b, rowCount, colCount, Low, High);
    Print(b, rowCount, colCount);

    Sort(b, rowCount, colCount);
    cout << "Матриця після впорядкування (↑ ↓ ↓):" << endl;
    Print(b, rowCount, colCount);

    int S = 0;
    int k = 0;
    Calc(b, rowCount, colCount, S, k);
    cout << "Сума елементів, що задовольняють умову: S = " << S << endl;
    cout << "Кількість таких елементів: k = " << k << endl;
    cout << "Матриця після заміни цих елементів нулями:" << endl;
    Print(b, rowCount, colCount);

    for (int i = 0; i < rowCount; i++)
        delete[] b[i];
    delete[] b;

    return 0;
}


void Create(int** b, const int rowCount, const int colCount, const int Low, const int High, int i, int j)
{
    if (i >= rowCount) 
        return;                    // базовий випадок: вийшли за межі
    b[i][j] = Low + rand() % (High - Low + 1);   
    if (j < colCount - 1)
        Create(b, rowCount, colCount, Low, High, i, j + 1);  // перехід до наступного елемента в рядку
    else
        Create(b, rowCount, colCount, Low, High, i + 1, 0);  // перехід на новий рядок
}

void Print(int** b, const int rowCount, const int colCount, int i, int j)
{
    if (i >= rowCount) { 
        cout << endl;
        return; }  
    cout << setw(5) << b[i][j];                   
    if (j < colCount - 1)
        Print(b, rowCount, colCount, i, j + 1);    // далі по стовпцях
    else {
        cout << endl;
        Print(b, rowCount, colCount, i + 1, 0);    // новий рядок
    }
}

//  Рекурсивний обмін рядків
void Change(int** b, const int row1, const int row2, const int colCount, int j)
{
    if (j >= colCount) 
        return;      
    int tmp = b[row1][j];           // обмін елементів
    b[row1][j] = b[row2][j];
    b[row2][j] = tmp;
    Change(b, row1, row2, colCount, j + 1);  
}

// Рек сортування матриці
void Sort(int** b, const int rowCount, const int colCount, int i0, int i1)
{
    if (i0 >= rowCount - 1)
        return;             
    if (i1 >= rowCount - i0 - 1) // якщо внутрішній прохід завершено
        Sort(b, rowCount, colCount, i0 + 1, 0); // перехід до наступного проходу
    else {
        if (
            (b[i1][0] > b[i1 + 1][0]) ||                                              // ↑ за 1-м стовпцем
            (b[i1][0] == b[i1 + 1][0] && b[i1][1] < b[i1 + 1][1]) ||                 // ↓ за 2-м стовпцем
            (b[i1][0] == b[i1 + 1][0] && b[i1][1] == b[i1 + 1][1] && b[i1][3] < b[i1 + 1][3]) // ↓ за 4-м стовпцем
            )
            Change(b, i1, i1 + 1, colCount);     // міняємо місцями рядки
        Sort(b, rowCount, colCount, i0, i1 + 1);  // рек далі
    }
}

// Рекурсивне обчислення 
void Calc(int** b, const int rowCount, const int colCount, int& S, int& k, int i, int j)
{
    if (i >= rowCount)
        return;   
    if ((b[i][j] % 2 == 0) || (b[i][j] % 8 != 0))  // критерій: парні або не кратні 8
    {
        S += b[i][j];
        k++;
        b[i][j] = 0;
    }

    if (j < colCount - 1)
        Calc(b, rowCount, colCount, S, k, i, j + 1);  // далі по стовпцях
    else
        Calc(b, rowCount, colCount, S, k, i + 1, 0);  // перехід на наступний рядок
}
