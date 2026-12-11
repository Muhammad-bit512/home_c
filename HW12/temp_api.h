#ifndef TEMP_API_H
#define TEMP_API_H

#include <stdint.h>

#define MAX_RECORDS 100

// Структура записи о температуре
typedef struct
{
    uint16_t year;
    uint8_t month;
    uint8_t day;
    uint8_t hour;
    uint8_t minute;
    int8_t temperature;
} sensor_t;

// Функции работы с массивом структур
void create_array(sensor_t arr[], int *size);
void add_record(sensor_t arr[], int *size, uint16_t year, uint8_t month, uint8_t day, uint8_t hour, uint8_t minute, int8_t temperature);
void sort_by_date(sensor_t arr[], int size);
void print_records(const sensor_t arr[], int size);

// Функции вывода статистики
void print_month_stats(const sensor_t arr[], int size, int month);
void print_all_months_stats(const sensor_t arr[], int size);
void print_year_stats(const sensor_t arr[], int size);

#endif
