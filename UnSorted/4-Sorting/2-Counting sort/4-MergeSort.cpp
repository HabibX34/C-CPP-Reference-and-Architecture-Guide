#include <iostream>
#include <vector>

template <typename T>
void Merge(std::vector<T>& leftArray, std::vector<T>& rightArray, std::vector<T>& array) {

	int i = 0; // for array
	int l = 0; // for leftArray
	int r = 0; // for rightArray

	while (l < leftArray.size() && r < rightArray.size()) {
		if (leftArray[l] < rightArray[r]) {
			array[i] = leftArray[l];
			l++;
		}
		else {
			array[i] = rightArray[r];
			r++;
		}
		i++;
	}

	while (l < leftArray.size()) {
		array[i] = leftArray[l];
		l++;
		i++;
	}

	while (r < rightArray.size()) {
		array[i] = rightArray[r];
		r++;
		i++;
	}
	return;
}

template <typename T>
void MergeSort(std::vector<T>& array) {
	if (array.size() == 1) return;

	size_t size = array.size();
	std::vector<T> leftArray(array.begin(), array.begin() + size / 2);
	std::vector<T> rightArray(array.begin() + size / 2, array.end());

	MergeSort(leftArray);
	MergeSort(rightArray);
	Merge(leftArray, rightArray, array);
}

// time : O(n)
// space : O(n)