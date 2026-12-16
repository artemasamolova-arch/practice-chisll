#include <iostream>
#include <iomanip>
#include <Windows.h>

using namespace std;


// разделенные разности
void Differences(double x[], double y[], double dd[][4], int n) 
{
    for (int i = 0; i < n; ++i)
    {
        dd[i][0] = y[i];
    }
    //нулевой порядок

    for (int k = 1; k < n; ++k) 
    { 
        for (int i = 0; i < n - k; ++i) 
        {
            dd[i][k] = (dd[i + 1][k - 1] - dd[i][k - 1]) / (x[i + k] - x[i]);
        }
        // тут k - номер порядка начиная с 1,ну так как я нулевой выше сделал,хотя по сути это можно одним циклом сделать
    }
}

//многочлен ньютона
double newton(double t, double x[], double dd[][4], int n) 
{
    double res = dd[0][n - 1];
    for (int k = n - 2; k >= 0; --k) {
        res = res * (t - x[k]) + dd[0][k];
    }
    return res;
}


void bisection(double a, double b, int iters, double x[], double dd[][4], int n, double limit,double &root,double &err) 
{
    double c = a;
    for (int i = 0; i < iters; ++i) 
    {
        c = 0.5 * (a + b);
        double fc = newton(c, x, dd, n) - limit;
        double fa = newton(a, x, dd, n) - limit;
        if (fc * fa <= 0)
            b = c;
        else
            a = c;
    }

    root = 0.5 * (a + b);
    err = 0.5 * (b - a);
    
    //бисекция. прогнать!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    cout << fixed << setprecision(4);

    double t[4] = { 0, 1, 2, 3 };
    double E[4] = { 2, 8, 10, 8 };
    double dd[4][4] = { 0 };
    int n = 4;

    // первое задание
    Differences(t, E, dd, n);

    cout << "Таблица разделённых разностей:\n";
    cout << "x\t y\t 1-пор.\t 2-пор.\t 3-пор.\n";
    for (int i = 0; i < n; ++i) 
    {
        cout << t[i] << "\t " << E[i] << "\t";
        for (int k = 1; k < n - i; ++k) 
        {
            cout << dd[i][k] << "\t";
        }
        cout << "\n";
    }//старался покрасивше 

    cout << "\nКоэффициенты a_k:\n";
    for (int k = 0; k < n; ++k)
    {
        cout << "a" << k << " = " << dd[0][k] << "\n";
    }

    double val15 = newton(1.5, t, dd, n);
    cout << "\nЗадание 1:\nE(1.5) = " << val15 << endl;

    // второе задание
    double root, err;
    
    bisection(1.0, 2.0, 3, t, dd, n, 9.0,root,err);
    
    cout << "\nЗадание 2:\nкорень t = " << root << " +/- " << err << " \n\n\n\n\n";

    return 0;
}