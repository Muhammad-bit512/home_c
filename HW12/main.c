#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "temp_api.h"
#include "windows.h"

void print_help(const char *prog_name)
{
    printf("Использование: %s [ключи]\n", prog_name);
    printf("Приложение для вывода статистики температуры.\n\n");
    printf("Список поддерживаемых ключей:\n");
    printf("  -h              Вывести описание функционала приложения\n");
    printf("  -f <файл.csv>   Входной файл CSV для обработки\n");
    printf("  -m <номер>      Вывести статистику только за указанный месяц (1-12)\n");
}

int main(int argc, char *argv[])
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    char *filename = NULL;
    int target_month = 0;
    int opt;

    // Разбор аргументов командной строки
    while ((opt = getopt(argc, argv, "hf:m:")) != -1)
    {
        switch (opt)
        {
        case 'h':
            print_help(argv[0]);
            return 0;
        case 'f':
            filename = optarg;
            printf("Указан входной файл: %s\n", filename);
            break;
        case 'm':
            target_month = atoi(optarg);
            if (target_month < 1 || target_month > 12)
            {
                printf("Ошибка: номер месяца должен быть от 1 до 12.\n");
                return 1;
            }
            break;
        default:
            print_help(argv[0]);
            return 1;
        }
    }

    // Создаем массив и наполняем его захардкоженными данными (вперемешку для проверки сортировки)
    sensor_t records[MAX_RECORDS];
    int size = 0;
    create_array(records, &size);

    add_record(records, &size, 2021, 5, 18, 9, 10, 18);
    add_record(records, &size, 2021, 1, 16, 1, 1, -15);
    add_record(records, &size, 2021, 5, 15, 15, 0, 24);
    add_record(records, &size, 2021, 1, 20, 14, 0, -5);
    add_record(records, &size, 2021, 2, 10, 12, 30, 2);

    // Сортируем и печатаем массив
    sort_by_date(records, size);
    print_records(records, size);

    // Выводим статистику
    if (target_month > 0)
    {
        printf("\n=== Статистика за месяц %02d ===\n", target_month);
        print_month_stats(records, size, target_month);
    }
    else
    {
        print_all_months_stats(records, size);
        print_year_stats(records, size);
    }

    return 0;
}
