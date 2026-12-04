#include <iostream>

bool is_non_decreasing(const double* const arr, const int size);
void read_array(double* const arr, const int size);
void print_result(const bool is_ordered);

int main() {
	const int arr_size = 10;
	double arr[arr_size];

	read_array(arr, arr_size);
	print_result(is_non_decreasing(arr, arr_size));

	return 0;
}

bool is_non_decreasing(const double* const arr, const int size) {
	for (int i = 0; i < size - 1; i++) {
		if (arr[i] > arr[i + 1]) {
			return false;
		}
	}
	return true;
}

void read_array(double* const arr, const int size) {
	for (int i = 0; i < size; i++) {
		std::cout << "Введите элемент номер " << i + 1 << ":" << std::endl;
		std::cin >> arr[i];
	}
}

void print_result(const bool is_ordered) {
	if (is_ordered) {
		std::cout << "Последовательность неубывающая" << std::endl;
	} else {
		std::cout << "Последовательность не является неубывающей" << std::endl;
	}
}

