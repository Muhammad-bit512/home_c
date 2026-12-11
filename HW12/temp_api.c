#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "temp_api.h"

// Создание (инициализация) массива структур
void create_array(sensor_t arr[], int *size)
{
    *size = 0;
    memset(arr, 0, MAX_RECORDS * sizeof(sensor_t));
}

// Добавление одной записи в массив
void add_record(sensor_t arr[], int *size, uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, int8_t temperature)
{
    if (*size >= MAX_RECORDS)
    {
        printf("Ошибка: массив переполнен!\n");
        return;
    }
    arr[*size].year = year;
    arr[*size].month = month;
    arr[*size].day = day;
    arr[*size].hour = hour;
    arr[*size].minute = minute;
    arr[*size].temperature = temperature;
    (*size)++;
}

// Вспомогательная функция сравнения дат для сортировки
static int compare_dates(const void *a, const void *b)
{
    const sensor_t *s1 = (const sensor_t *)a;
    const sensor_t *s2 = (const sensor_t *)b;

    if (s1->year != s2->year)
        return s1->year - s2->year;
    if (s1->month != s2->month)
        return s1->month - s2->month;
    if (s1->day != s2->day)
        return s1->day - s2->day;
    if (s1->hour != s2->hour)
        return s1->hour - s2->hour;
    return s1->minute - s2->minute;
}

// Сортировка массива по дате и времени
void sort_by_date(sensor_t arr[], int size)
{
    qsort(arr, size, sizeof(sensor_t), compare_dates);
}

// Печать всего массива на экран
void print_records(const sensor_t arr[], int size)
{
    printf("=== Список записей ===\n");
    for (int i = 0; i < size; i++)
    {
        printf("%04d-%02d-%02d %02d:%02d | t = %d°C\n",
               arr[i].year, arr[i].month, arr[i].day,
               arr[i].hour, arr[i].minute, arr[i].temperature);
    }
}

// Статистика за указанный месяц
void print_month_stats(const sensor_t arr[], int size, int month)
{
    int sum = 0;
    int count = 0;
    int min_t = 100;
    int max_t = -100;

    for (int i = 0; i < size; i++)
    {
        if (arr[i].month == month)
        {
            int t = arr[i].temperature;
            sum += t;
            if (t < min_t)
                min_t = t;
            if (t > max_t)
                max_t = t;
            count++;
        }
    }

    if (count == 0)
    {
        printf("Месяц %02d: нет данных\n", month);
    }
    else
    {
        printf("Месяц %02d | Средняя: %6.2f°C | Мин: %3d°C | Макс: %3d°C\n",
               month, (double)sum / count, min_t, max_t);
    }
}

// Статистика по каждому месяцу
void print_all_months_stats(const sensor_t arr[], int size)
{
    printf("\n=== Статистика по месяцам ===\n");
    for (int m = 1; m <= 12; m++)
    {
        print_month_stats(arr, size, m);
    }
}

// Статистика за весь год
void print_year_stats(const sensor_t arr[], int size)
{
    if (size == 0)
    {
        printf("\nНет данных за год.\n");
        return;
    }

    int sum = 0;
    int min_t = 100;
    int max_t = -100;

    for (int i = 0; i < size; i++)
    {
        int t = arr[i].temperature;
        sum += t;
        if (t < min_t)
            min_t = t;
        if (t > max_t)
            max_t = t;
    }

    printf("\n=== Статистика за год ===\n");
    printf("Среднегодовая: %.2f°C | Минимальная: %d°C | Максимальная: %d°C\n",
           (double)sum / size, min_t, max_t);
}
