#include <iostream>
#include <vector>

template <typename T>
int partition(std::vector<T>& array, int Start, int End) {
	int pivot = array[End];
	int i = Start - 1;
	for (int j = Start; j <= End - 1; j++) {
		if (array[j] < pivot) {
			i++;
			std::swap(array[i], array[j]);
		}
	}
	i++;
	std::swap(array[i], array[End]);

	return i;
}

template <typename T>
void QuickSort(std::vector<T>& array, int Start, int End) {
	
	if (End <= Start) return;

	int pivot = partition(array, Start, End);
	QuickSort(array, Start, pivot -1);
	QuickSort(array, pivot +1, End);
}
// time O(n log n), worst case: O(n^2) if already sorted
// space O(log n)