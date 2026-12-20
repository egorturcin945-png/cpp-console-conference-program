#include "processing.h"

Time process(Report* array[], int size)
{
    int max_duration = 0;

    for (int i = 0; i < size; i++)
    {
        int start_min = array[i]->start.hours * 60 + array[i]->start.minutes;
        int finish_min = array[i]->finish.hours * 60 + array[i]->finish.minutes;
        int duration = finish_min - start_min;

        if (duration > max_duration)
        {
            max_duration = duration;
        }
    }

    Time result;
    result.hours = max_duration / 60;
    result.minutes = max_duration % 60;
    return result;
}

