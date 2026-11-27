#include <iostream>
#include <cmath>

double calculate_average( const int arr[], const int size);
void generate_array(int arr[], const int size);
void print_array(const int arr[], const int size);
void process_array(
    int arr[], 
    const int size,
    const char* title,
    const char* average_title
);

int main()
{
    const int size = 10;
    int arr1[size], arr2[size], arr3[size];

    process_array(arr1, size,
        "Первая последовательность",
        "Среднее первой последовательности = "
    );

    process_array(arr2, size,
        "Вторая последовательность",
        "Среднее второй последовательности = "
    );

    process_array(arr3, size,
        "Третья последовательность",
        "Среднее третьей последовательности = "
    );

    return 0;
}

double calculate_average(const int arr[], const int size)
{
    int summ = 0;
    for (int i = 0; i < size; i++)
    {
        summ = summ + arr[i];
    }
    return double(summ) / size;
}

void generate_array(int arr[], const int size)
{
    for (int i = 0; i < size; i++)
    {
        arr[i] = rand() % 10;
    }
}

void print_array(const int arr[], const int size)
{
    for (int i = 0; i < size; i++)
    {
        std::cout << arr[i] << ' ';
    }
    std::cout << std::endl;
}

void process_array(
    int arr[], 
    const int size,
    const char* title,
    const char* average_title
) {
    std::cout << title << std::endl;
    generate_array(arr, size);
    print_array(arr, size);
    std::cout << average_title << calculate_average(arr, size) << std::endl;
}
