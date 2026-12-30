#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#define NOMINMAX
#include <windows.h>
#include <time.h>
#include <stdlib.h>

int rand10(int max)
{
    return 1 + rand()%max;
}

double rand_double(double min, double max)
{
    return min + (max-min)*rand()/RAND_MAX;
}

int *integers(int n, int max)
{
    static int a[10000];
    for (int i = 0; i < n; i++) a[i] = rand10(max);
    return a;
}

double *numbers(int n, double d)
{
    static double a[10000];
    for (int i = 0; i < n; i++) a[i] = rand_double(-d,d);
    return a;
}

int *sort(int *start, int *end, int k, int l)
{
    if (k < 1 || k > l || l > end-start) return NULL;
    for (int *p = start+k-1; p < start+l; p++)
        for (int *q = p+1; q < start+l; q++)
            if (*p < *q) {
                int t = *p;
                *p = *q;
                *q = t;
            }
    return start;
}

void hist(int *a, int n, int low, int high)
{
    int count[30] = {0}, max = 0;
    int width = low < -9999 || high > 99999 ? 12 : 6;
    for (int i = 0; i < n; i++) {
        int j = a[i]-low;
        count[j]++;
        if (count[j] > max) max = count[j];
    }
    for (int r = 15; r > 0; r--) {
        for (int i = 0; i <= high-low; i++)
            printf("%*c", width, count[i]*15/max >= r ? '*' : ' ');
        puts("");
    }
    for (int i = 0; i <= high-low; i++) printf("%*d", width, low+i);
    puts("");
    for (int i = 0; i <= high-low; i++) printf("%*d", width, count[i]);
    puts("");
}

int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    int guess, x, y, n, low, high, k, l;
    srand((unsigned)time(NULL));
    x = rand10(10);
    printf("Угадайте число (1-10): ");
    if (scanf("%d",&guess) != 1 || guess < 1 || guess > 10) return 1;
    if (guess == x) puts("Верно!");
    else printf("Загадано число %d\n", x);
    x = rand10(6);
    y = rand10(6);
    printf("Кости: у вас %d, у компьютера %d\n", x,y);
    if (x == y) puts("Ничья");
    else if (x > y) puts("Вы выиграли");
    else puts("Выиграл компьютер");

    printf("Количество (1-10000), минимум и максимум (до 30 значений): ");
    if (scanf("%d%d%d",&n,&low,&high) != 3 || n < 1 || n > 10000 ||
        high < low || (double)high-low >= 30) return 1;
    int *a = integers(n, high-low+1);
    double d;
    printf("Граница d для вещественных чисел от -d до d: ");
    if (scanf("%lf",&d) != 1 || !(d > 0 && d <= 1e100)) return 1;
    printf("Отдельные значения: %d и %.3f\n",low+(rand10(high-low+1)-1),rand_double(-d,d));
    puts("Целые и вещественные числа");
    double *b = numbers(n,d);
    for (int i = 0; i < n; i++) {
        a[i] = low+(a[i]-1);
        printf("%d %8.3f\n", a[i], b[i]);
    }
    puts("Гистограмма, значения и частоты");
    hist(a,n,low,high);
    printf("Вариант 23. Упорядочить по убыванию с позиции K по L (1..%d): ",n);
    if (scanf("%d%d",&k,&l) != 2 || !sort(a,a+n,k,l)) return 1;
    puts("Массив после сортировки");
    for (int i = 0; i < n; i++) printf("%d ", a[i]);
    puts("");
    return 0;
}
