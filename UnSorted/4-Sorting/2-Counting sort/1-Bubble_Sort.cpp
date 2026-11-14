#include <iostream>

template <typename T>
void BubbleSort(T array[], int size, bool reverse = 0) {
	if (!reverse) {
        // form 0 to before the last element
		for (int i = 0; i < size - 1; i++) {
            // form 0 to (before the last element - i)
			for (int j = 0; j < size - i - 1; j++) {
                // arr[j] > arr[the next element]
				if (array[j] > array[j + 1]) {
                    // swap them
					std::swap(array[j], array[j + 1]);
				}
			}
		}
	}
    // reversed sort
	else {
		for (int i = 0; i < size - 1; i++) {
			for (int j = 0; j < size - i - 1; j++) {
				if (array[j] < array[j + 1]) {
					std::swap(array[j], array[j + 1]);
				}
			}
		}
	}
}
// time : O(O^2)
// space : O(1)