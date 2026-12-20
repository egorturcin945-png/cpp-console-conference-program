#ifndef SORT_H
#define SORT_H

#include "conference_program.h"

bool compareByDurationDesc(Report* a, Report* b);
bool compareByAuthorAndTopicAsc(Report* a, Report* b);

void heapSort(Report* array[], int size, bool (*compare)(Report*, Report*));
void mergeSort(Report* array[], int size, bool (*compare)(Report*, Report*));

#endif
