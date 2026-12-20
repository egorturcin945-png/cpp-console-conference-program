#include <iostream>
#include <iomanip>
#include "conference_program.h"
#include "file_reader.h"
#include "filter.h"
#include "sort.h"

using namespace std;

void output(Report* report)
{
    cout << setw(2) << setfill('0') << report->start.hours << ":"
         << setw(2) << setfill('0') << report->start.minutes << " - "
         << setw(2) << setfill('0') << report->finish.hours << ":"
         << setw(2) << setfill('0') << report->finish.minutes << " ("
         << getDuration(report) << " мин.) | "
         << report->author.last_name << " "
         << report->author.first_name << " "
         << report->author.middle_name << " | "
         << report->topic << '\n';
}

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Лабораторная работа №1. GIT\n";
    cout << "Вариант №2. Программа конференции\n";
    cout << "Автор: Турчин Егор\n\n";

    Report* reports[MAX_FILE_ROWS_COUNT];
    int size = 0;

    try
    {
        read("data.txt", reports, size);

        cout << "===== ВСЕ ДОКЛАДЫ =====\n";
        for (int i = 0; i < size; i++) output(reports[i]);

        int action;
        cout << "\nВыберите действие:\n";
        cout << "1 - Фильтр: доклады Иванова Ивана Ивановича\n";
        cout << "2 - Фильтр: доклады длительностью больше 15 минут\n";
        cout << "3 - Сортировка всех докладов\n";
        cout << "Ваш выбор: ";
        cin >> action;

        if (action == 1 || action == 2)
        {
            int filtered_size = 0;
            Report** filtered = (action == 1)
                ? filter(reports, size, checkByAuthor, filtered_size)
                : filter(reports, size, checkByDuration, filtered_size);

            cout << "\n===== РЕЗУЛЬТАТ ФИЛЬТРАЦИИ =====\n";
            for (int i = 0; i < filtered_size; i++) output(filtered[i]);
            delete[] filtered;
        }
        else if (action == 3)
        {
            int method, criterion;
            cout << "Метод сортировки (1 - Heap sort, 2 - Merge sort): ";
            cin >> method;
            cout << "Критерий (1 - по убыванию длительности, 2 - по фамилии и теме): ";
            cin >> criterion;

            bool (*cmp)(Report*, Report*) = (criterion == 1)
                ? compareByDurationDesc
                : compareByAuthorAndTopicAsc;

            if (method == 1)
                heapSort(reports, size, cmp);
            else
                mergeSort(reports, size, cmp);

            cout << "\n===== ОТСОРТИРОВАННЫЙ СПИСОК =====\n";
            for (int i = 0; i < size; i++) output(reports[i]);
        }

        for (int i = 0; i < size; i++) delete reports[i];
    }
    catch (const char* error)
    {
        cout << error << '\n';
    }

    return 0;
}
