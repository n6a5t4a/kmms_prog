#include <cstdlib>
#include <iostream>

void generate_array(int* const arr, const int size);
void print_array(const int* const arr, const int size);
void reverse_array(int* const arr, const int size);

int main() {
	const int arr_size = 20;
	int arr[arr_size];

	generate_array(arr, arr_size);
	print_array(arr, arr_size);

	reverse_array(arr, arr_size);
	print_array(arr, arr_size);

	return 0;
}

void generate_array(int* const arr, const int size) {
	for (int i = 0; i < size; i++) {
		arr[i] = std::rand() % size;
	}
}

void print_array(const int* const arr, const int size) {
	const char format = ' ';
	for (int i = 0; i < size; i++) {
		std::cout << arr[i] << format;
	}
	std::cout << std::endl;
}

void reverse_array(int* const arr, const int size) {
	for (int i = 0; i < size / 2; i++) {
		const int opposite_index = size - 1 - i;
		const int temp = arr[i];
		arr[i] = arr[opposite_index];
		arr[opposite_index] = temp;
	}
}
