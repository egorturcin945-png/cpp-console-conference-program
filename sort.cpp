#include "sort.h"
#include "filter.h"
#include <cstring>
#include <algorithm>

bool compareByDurationDesc(Report* a, Report* b)
{
    return getDuration(a) > getDuration(b);
}

bool compareByAuthorAndTopicAsc(Report* a, Report* b)
{
    int cmp = strcmp(a->author.last_name, b->author.last_name);
    if (cmp != 0)
        return cmp < 0;
    return strcmp(a->topic, b->topic) < 0;
}

void heapify(Report* array[], int n, int i, bool (*compare)(Report*, Report*))
{
    int extreme = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && !compare(array[left], array[extreme]))
        extreme = left;

    if (right < n && !compare(array[right], array[extreme]))
        extreme = right;

    if (extreme != i)
    {
        std::swap(array[i], array[extreme]);
        heapify(array, n, extreme, compare);
    }
}

void heapSort(Report* array[], int size, bool (*compare)(Report*, Report*))
{
    for (int i = size / 2 - 1; i >= 0; i--)
        heapify(array, size, i, compare);

    for (int i = size - 1; i > 0; i--)
    {
        std::swap(array[0], array[i]);
        heapify(array, i, 0, compare);
    }
}

void merge(Report* array[], int left, int mid, int right, bool (*compare)(Report*, Report*))
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Report** L = new Report*[n1];
    Report** R = new Report*[n2];

    for (int i = 0; i < n1; i++) L[i] = array[left + i];
    for (int j = 0; j < n2; j++) R[j] = array[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        if (compare(L[i], R[j]))
            array[k++] = L[i++];
        else
            array[k++] = R[j++];
    }

    while (i < n1) array[k++] = L[i++];
    while (j < n2) array[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSortRecursive(Report* array[], int left, int right, bool (*compare)(Report*, Report*))
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSortRecursive(array, left, mid, compare);
        mergeSortRecursive(array, mid + 1, right, compare);
        merge(array, left, mid, right, compare);
    }
}

void mergeSort(Report* array[], int size, bool (*compare)(Report*, Report*))
{
    if (size > 1)
        mergeSortRecursive(array, 0, size - 1, compare);
}
