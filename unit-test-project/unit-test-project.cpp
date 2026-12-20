#include <iostream>
#include <cstring>
#include <cassert>
#include "../main-project/conference_program.h"
#include "../main-project/processing.h"

using namespace std;

// Вспомогательная функция для быстрого создания тестового доклада
Report* createReport(int start_h, int start_m, int finish_h, int finish_m)
{
    Report* r = new Report;
    r->start = { start_h, start_m };
    r->finish = { finish_h, finish_m };
    strcpy(r->author.last_name, "Иванов");
    strcpy(r->author.first_name, "Иван");
    strcpy(r->author.middle_name, "Иванович");
    strcpy(r->topic, "Тестовая тема");
    return r;
}

// Тест 1: Самый длинный доклад находится в середине списка (1 час 15 минут -> 01:15)
void testMaxDurationInMiddle()
{
    int size = 3;
    Report* reports[3];
    reports[0] = createReport(9, 0, 9, 20);    // 20 мин
    reports[1] = createReport(10, 0, 11, 15);  // 1 ч 15 мин (максимум)
    reports[2] = createReport(12, 0, 12, 45);  // 45 мин

    Time actual = process(reports, size);

    assert(actual.hours == 1);
    assert(actual.minutes == 15);

    for (int i = 0; i < size; i++) delete reports[i];
    cout << "[OK] Test 1 (Max duration in middle) passed!\n";
}

// Тест 2: Один доклад с переходом через границу часа (09:50 - 10:15 -> 00:25)
void testSingleReportOverHourBoundary()
{
    int size = 1;
    Report* reports[1];
    reports[0] = createReport(9, 50, 10, 15); // 25 мин

    Time actual = process(reports, size);

    assert(actual.hours == 0);
    assert(actual.minutes == 25);

    delete reports[0];
    cout << "[OK] Test 2 (Over hour boundary) passed!\n";
}

// Тест 3: Несколько докладов одинаковой максимальной длительности (2 часа 00 минут -> 02:00)
void testEqualMaxDurations()
{
    int size = 3;
    Report* reports[3];
    reports[0] = createReport(9, 0, 11, 0);    // 2 ч 00 мин
    reports[1] = createReport(11, 30, 12, 0);  // 30 мин
    reports[2] = createReport(13, 15, 15, 15); // 2 ч 00 мин

    Time actual = process(reports, size);

    assert(actual.hours == 2);
    assert(actual.minutes == 0);

    for (int i = 0; i < size; i++) delete reports[i];
    cout << "[OK] Test 3 (Equal max durations) passed!\n";
}

int main()
{
    cout << "Running unit tests...\n";
    testMaxDurationInMiddle();
    testSingleReportOverHourBoundary();
    testEqualMaxDurations();
    cout << "All tests passed successfully!\n";
    return 0;
}
