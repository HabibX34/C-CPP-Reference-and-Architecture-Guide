template <typename T, typename D>
int InterpolationSeatch(T arr[], D V, int size) {
    int high = size - 1;
    int low = 0;
    while (V >= arr[low] && V <= arr[high] && low <= high) {
        
        int probe = low + (high - low) * (V - arr[low]) / (arr[high] - arr[low]);
        std::cout << "the porbe is: " << probe << std::endl;
        if (arr[probe] == V) {
            return probe;
        }
        else if (arr[probe] < V) {
            low = probe + 1;
        }
        else {
            high = probe - 1;
        }
    }

    return -1;
}
// time : O(log (log n)) - O(n) [for array like this {1,2,4,8,16,32,64}]
// space : O(1)