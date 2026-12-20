#include "file_reader.h"
#include <fstream>
#include <cstring>

Time convertTime(char* str)
{
    Time result;
    char* context = nullptr;
    char* str_number = strtok_s(str, ":", &context);
    result.hours = atoi(str_number);
    str_number = strtok_s(nullptr, ":", &context);
    result.minutes = atoi(str_number);
    return result;
}

void read(const char* file_name, Report* array[], int& size)
{
    std::ifstream file(file_name);
    if (file.is_open())
    {
        size = 0;
        char tmp_buffer[MAX_STRING_SIZE];
        while (!file.eof())
        {
            Report* item = new Report;
            file >> tmp_buffer;
            if (file.fail())
            {
                delete item;
                break;
            }
            item->start = convertTime(tmp_buffer);
            file >> tmp_buffer;
            item->finish = convertTime(tmp_buffer);
            file >> item->author.last_name;
            file >> item->author.first_name;
            file >> item->author.middle_name;

            file.ignore(1);
            file.getline(item->topic, MAX_STRING_SIZE);

            array[size++] = item;
        }
        file.close();
    }
    else
    {
        throw "Ошибка открытия файла";
    }
}
