#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>
#ifdef _WIN32
#include <windows.h>
#endif

typedef struct {
    char surname[50], name[50], patronymic[50];
    char job[80], sex[20];
    int d, m, y;
} Employee;

void task_1();
void task_2();
void task_3();

int main()
{
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian_Russia.1251");
#else
    setlocale(LC_ALL, "ru_RU.UTF-8");
#endif
    setlocale(LC_NUMERIC, "C");
    task_1();
    task_2();
    task_3();
    return 0;
}

void task_1()
{
    FILE* f;
    int n;
    printf("Задание 1\n1 - создать файл, 2 - добавить число: ");
    if (scanf("%d", &n) != 1 || (n != 1 && n != 2))
        return;
    if (n == 1)
        f = fopen("number.txt", "w");
    else
        f = fopen("number.txt", "a");
    if (f == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }
    if (n == 1)
        fprintf(f, "%d\n", 8);
    else
        fprintf(f, "%.2f\n", 12.56);
    fclose(f);
    printf("Число записано в number.txt\n");
}

double func(double x)
{
    return fabs(exp(x) - 2) - x * x;
}

void task_2()
{
    FILE* f;
    double a, b, h, x;
    int n;
    printf("\nЗадание 2\nf(x) = |exp(x) - 2| - x*x\n");
    printf("Введите начало, конец и шаг: ");
    if (scanf("%lf%lf%lf", &a, &b, &h) != 3 || h <= 0 || a > b || a + h == a) {
        printf("Неверный интервал или шаг\n");
        return;
    }
    printf("1 - новый файл, 2 - дозапись: ");
    if (scanf("%d", &n) != 1 || (n != 1 && n != 2))
        return;
    if (n == 1)
        f = fopen("temp.txt", "w");
    else
        f = fopen("temp.txt", "a");
    if (f == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }
    fprintf(f, "x\tf(x)\n");
    for (x = a; x <= b + 0.000000001; x += h) {
        fprintf(f, "%.3f\t%.3f\n", x, func(x));
    }
    fclose(f);
    printf("Таблица записана в temp.txt\n");
}

void task_3()
{
    FILE* f;
    Employee a[10];
    int n, i;
    printf("\nЗадание 3 (вариант 8)\nКоличество сотрудников (5-10): ");
    if (scanf("%d", &n) != 1 || n < 5 || n > 10) {
        printf("Неверное количество\n");
        return;
    }
    for (i = 0; i < n; i++) {
        printf("\nСотрудник %d\nФамилия, имя, отчество: ", i + 1);
        if (scanf("%49s%49s%49s", a[i].surname, a[i].name, a[i].patronymic) != 3)
            return;
        printf("Должность (без пробелов): ");
        if (scanf("%79s", a[i].job) != 1) return;
        printf("Пол: ");
        if (scanf("%19s", a[i].sex) != 1) return;
        printf("Дата приема (день месяц год): ");
        if (scanf("%d%d%d", &a[i].d, &a[i].m, &a[i].y) != 3) return;
    }
    f = fopen("employees.txt", "w");
    if (f == NULL) {
        printf("Ошибка открытия файла\n");
        return;
    }
    for (i = 0; i < n; i++) {
        fprintf(f, "%s %s %s %s %s %d %d %d\n",
            a[i].surname, a[i].name, a[i].patronymic,
            a[i].job, a[i].sex, a[i].d, a[i].m, a[i].y);
    }
    fclose(f);
    printf("Данные записаны в employees.txt\n");
}