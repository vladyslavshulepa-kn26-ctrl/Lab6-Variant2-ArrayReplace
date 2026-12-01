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
 * Особливі випадки (пункт 8 завдання):
 *   - усі елементи від'ємні (додатних немає)  -> усі елементи замінюються на 0;
 *   - усі елементи додатні (від'ємних немає)  -> усі елементи замінюються на 1.
 * Гілка feature/c-formatted-output: елементи масивів виводяться в рядок
 * у вигляді таблиці (рядок номерів місць і рядок значень) з використанням
 * форматованого виводу printf (ширина поля 7 символів).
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
    printf("%s:\n  місце |", name);
    for (i = 0; i < n; i++)
        printf("%7d", i + 1);
    printf("\n  знач. |");
    for (i = 0; i < n; i++)
        printf("%7d", arr[i]);
    printf("\n");
}

/* Виведення дійсного масиву (результат містить середні значення) */
void print_real_array(const char *name, const double arr[], int n)
{
    int i;
    printf("%s:\n  місце |", name);
    for (i = 0; i < n; i++)
        printf("%7d", i + 1);
    printf("\n  знач. |");
    for (i = 0; i < n; i++)
        printf("%7.2f", arr[i]);
    printf("\n");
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

/* Формування перетвореного масиву B з урахуванням особливих випадків */
void transform(const int a[], double b[], int n, double avg_neg, double avg_pos,
               int cnt_neg, int cnt_pos)
{
    int i;
    if (cnt_pos == 0 && cnt_neg > 0) {     /* усі елементи від'ємні */
        printf("Особливий випадок: додатних елементів немає -> заміна на 0\n");
        for (i = 0; i < n; i++) b[i] = 0;
        return;
    }
    if (cnt_neg == 0) {                    /* усі елементи додатні */
        printf("Особливий випадок: від'ємних елементів немає -> заміна на 1\n");
        for (i = 0; i < n; i++) b[i] = 1;
        return;
    }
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

/* Обробка одного масиву: обчислення, перетворення, виведення */
void process(const char *title, const int A[], int n)
{
    double B[N];
    int cnt_neg, cnt_pos;
    double avg_neg = average_by_sign(A, n, -1, &cnt_neg);
    double avg_pos = average_by_sign(A, n, +1, &cnt_pos);

    printf("--- %s ---\n", title);
    print_int_array("Заданий масив A", A, n);
    printf("Від'ємних елементів: %d, їх середнє = %.2f\n", cnt_neg, avg_neg);
    printf("Додатних елементів:  %d, їх середнє = %.2f\n", cnt_pos, avg_pos);
    transform(A, B, n, avg_neg, avg_pos, cnt_neg, cnt_pos);
    print_real_array("Перетворений масив B", B, n);
    printf("\n");
}

int main(void)
{
    int A[N]     = {12, -5, -9, 4, 15, -10, 7, -3, -8, 6, 9, -14, 2, -7};
    int A_neg[N] = {-4, -11, -2, -7, -15, -1, -6, -9, -3, -12, -8, -5, -10, -13};
    int A_pos[N] = {3, 8, 14, 1, 6, 11, 5, 9, 2, 13, 7, 4, 10, 12};

#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    process("Основна послідовність", A, N);
    process("Тест 1: усі елементи від'ємні", A_neg, N);
    process("Тест 2: усі елементи додатні", A_pos, N);
    return 0;
}
