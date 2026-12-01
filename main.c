/*
 * Лабораторна робота №6, варіант 2
 * Автор: Шулепа Владислав, група КН-26-1
 *
 * У заданому масиві A, який містить 14 елементів, замінити всі від'ємні
 * елементи, що знаходяться на парних місцях, середнім арифметичним значенням,
 * обчисленим із всіх від'ємних елементів; від'ємні елементи, що знаходяться
 * на непарних місцях, замінити середнім значенням усіх додатних елементів.
 * Заданий і перетворений масиви вивести на друк.
 *
 * Місця (позиції) нумеруються з 1, як у математичному записі: a1, a2, ..., a14.
 * Версія 1: масив A ініціалізується безпосередньо в коді програми.
 */
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define N 14

/* Виведення цілочислового масиву */
void print_int_array(const char *name, const int arr[], int n)
{
    int i;
    printf("%s = { ", name);
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("}\n");
}

/* Виведення дійсного масиву (результат містить середні значення) */
void print_real_array(const char *name, const double arr[], int n)
{
    int i;
    printf("%s = { ", name);
    for (i = 0; i < n; i++)
        printf("%.2f ", arr[i]);
    printf("}\n");
}

/* Середнє арифметичне від'ємних (sign < 0) або додатних (sign > 0) елементів.
   У count повертається кількість таких елементів. */
double average_by_sign(const int a[], int n, int sign, int *count)
{
    int i;
    double sum = 0;
    *count = 0;
    for (i = 0; i < n; i++)
        if ((sign < 0 && a[i] < 0) || (sign > 0 && a[i] > 0)) {
            sum += a[i];
            (*count)++;
        }
    return *count > 0 ? sum / *count : 0.0;
}

/* Формування перетвореного масиву B */
void transform(const int a[], double b[], int n, double avg_neg, double avg_pos)
{
    int i;
    for (i = 0; i < n; i++) {
        int place = i + 1;                 /* номер місця елемента */
        if (a[i] < 0 && place % 2 == 0)
            b[i] = avg_neg;                /* від'ємний на парному місці */
        else if (a[i] < 0)
            b[i] = avg_pos;                /* від'ємний на непарному місці */
        else
            b[i] = a[i];                   /* решта елементів без змін */
    }
}

int main(void)
{
    int A[N] = {12, -5, -9, 4, 15, -10, 7, -3, -8, 6, 9, -14, 2, -7};
    double B[N];
    int cnt_neg, cnt_pos;
    double avg_neg, avg_pos;

#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    avg_neg = average_by_sign(A, N, -1, &cnt_neg);
    avg_pos = average_by_sign(A, N, +1, &cnt_pos);

    print_int_array("Заданий масив A", A, N);
    printf("Від'ємних елементів: %d, їх середнє = %.2f\n", cnt_neg, avg_neg);
    printf("Додатних елементів:  %d, їх середнє = %.2f\n", cnt_pos, avg_pos);

    transform(A, B, N, avg_neg, avg_pos);
    print_real_array("Перетворений масив B", B, N);
    return 0;
}
