#include <iostream>

template <typename T>
void InsertionSort(T array[], int size, bool reverse) {
	if (!reverse) {
		for (int i = 1; i < size; i++) {
			int temp = array[i];
			int j = i - 1;

			while (j >= 0 && array[j] > temp) {
				array[j + 1] = array[j];
				j--;
			}
			array[j + 1] = temp;
		}
	}
	else {
		for (int i = 1; i < size; i++) {
			int temp = array[i];
			int j = i - 1;

			while (j >= 0 && array[j] < temp) {
				array[j + 1] = array[j];
				j--;
			}
			array[j + 1] = temp;
		}
	}
}