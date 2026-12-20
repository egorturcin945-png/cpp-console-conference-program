#ifndef FILTER_H
#define FILTER_H

#include "conference_program.h"

int getDuration(Report* report);
Report** filter(Report* array[], int size, bool (*check)(Report* element), int& result_size);

bool checkByAuthor(Report* element);
bool checkByDuration(Report* element);

#endif
