#include <iostream>

template <typename T>
void SelectionSort(T array[], int size, bool reverse = 0) {
	if (!reverse) {
        // form 0 to before the last element
		for (int i = 0; i < size - 1; i++) {
            // store the min element index
			int min = i;
            // form i to last element
			for (int j = i + 1; j < size; j++) {
                // min > j
				if (array[min] > array[j]) {
                    // make min equle to j
					min = j;
				}
			}
            // swap
			std::swap(array[i], array[min]);
		}
	}
    // reversed sort
	else {
		for (int i = 0; i < size - 1; i++) {
			int min = i;
			for (int j = i + 1; j < size; j++) {
				if (array[min] < array[j]) {
					min = j;
				}
			}
			std::swap(array[i], array[min]);
		}
	}
}
// time : O(O^2)
// space : O(1)