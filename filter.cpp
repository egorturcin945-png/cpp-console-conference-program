#include "filter.h"
#include <cstring>

int getDuration(Report* report)
{
    int start_min = report->start.hours * 60 + report->start.minutes;
    int finish_min = report->finish.hours * 60 + report->finish.minutes;
    return finish_min - start_min;
}

Report** filter(Report* array[], int size, bool (*check)(Report* element), int& result_size)
{
    Report** result = new Report*[size];
    result_size = 0;
    for (int i = 0; i < size; i++)
    {
        if (check(array[i]))
        {
            result[result_size++] = array[i];
        }
    }
    return result;
}

bool checkByAuthor(Report* element)
{
    return strcmp(element->author.last_name, "Иванов") == 0 &&
           strcmp(element->author.first_name, "Иван") == 0 &&
           strcmp(element->author.middle_name, "Иванович") == 0;
}

bool checkByDuration(Report* element)
{
    return getDuration(element) > 15;
}
