#include <iostream>

int get_sum(int array[], int array_size);
int search_array(int array[], int array_size);
void array_sort(int array[], int size);

int main(){
    
    //! Array
    //? is a data structure(or you can say variable)
    //? that hold multiple values and have the sane data type

    //& how to create an array
    /*
    / 1- choose the data you want to use
    / 2- named it
    / 3- write after the name []
    / 4- =
    / 5- write in {the value you want to use}
    */

    //# Example
    int nums[] = {1,2,3,4,5,6,7,8,9};
    //* here i create a variable that have a multiple values
    std::cout << nums << "\n\n";
    //* when you print an array it will give you memory addres

    //& how to print a value in array
    /// to print a value write after the name of
    /// the variable [here write the index of the value(the first value start with 0)]

    //#Example
    std::cout << "the first value is :" << nums[0] << '\n';
    std::cout << "the last value is :" << nums[8] << "\n\n";

    //& how to create a array and set the valuse latter
    /// dtat_type name[here you need to write how many values in the array]

    //# Example
    int numbers[4];

    //& how to set
    /// to set you need to write the name of the array after that
    /// [here write the number of the value start with 0]
    /// after that write = the value

    //# Example
    numbers[0] = 34;
    numbers[1] = 356;
    numbers[2] = 62;
    numbers[3] = 55;

    std::cout << numbers[2] << "\n\n"; 

    //& how to change a value in an array
    /// is like setting the value

    //# Example
    std::cout << "before the change: " << nums[3] << '\n';
    nums[3] = 20;
    std::cout << "after the change: " << nums[3] << "\n\n";


    //! array size
    //? the size is how many bytes dose the array use

    //& waht is the size of an array
    /// use sizeof()

    //# Example
    std::cout << "the size of numbers array is: " << sizeof(numbers) << " bytes\n\n"; 

    //& how many element in the array
    /// use sizeof(array) / sizeof(one of the element in the array or the array data type) 

    //# Example
    std::cout << (sizeof(nums) / sizeof(nums[0])) << '\n';
    std::cout << (sizeof(nums) / sizeof(int)) << "\n\n";


    //! print array using loops

    //? there is two ways to do it

    //& by using index

    //# Example
    int size1 =(sizeof(nums) / sizeof(nums[0]));
    for(int i = 0; i<size1; i++){
        std::cout << nums[i] << '\n';
    }std::cout << "\n\n\n";


    //& by using foreach loop

    //# Example
    /// to create foreach loop write
    /*
    for(the_array_data_type name: array_name){
        code
    }
    */

    for(int num: nums){
        std::cout << num << '\n';
    }std::cout << "\n\n";

    //! pass an array to function

    //& first create a function
    /// go to function get_sum

    //& create array of numbers
    int array[] = {1,2,3,4,5,6,7,8,9,10};
    int array_size = (sizeof(array) / sizeof(array[0]));
    int sum_array = get_sum(array, array_size);

    std::cout << "the sum of the array is: " << sum_array <<"\n\n";


    //! Search for element in array

    //& first create a function 
    /// go to function search_array
    int Index = search_array(array, array_size);

    //! Sorting using bubble sort algorithm
    //& first create a function
    /// go to function array_sort

    //& create array of numbers
    int nums_array[] = {6,4,8,9,10,1,3,2,5,7};
    int nums_size = (sizeof(nums_array) / sizeof(nums_array[0]));
    for(int num : nums_array){
        std::cout << num << ' ';
    }std::cout << "\n\n";

    array_sort(nums_array,nums_size);

    for(int num : nums_array){
        std::cout << num << ' ';
    }std::cout << "\n\n";

    //! full function
    //? use fill function to fill an array
    /// fill(begin(array name), end(array name + how many value you want to fill)
    /// , value you want to fill in the array)

    //# Example
    std::string foods[10];

    fill(foods, foods+10, "this is fill");
    for(std::string food: foods){
        std::cout << food << '\n';
    }std::cout << "\n\n";

    //! empty?
    //? to knew if the array a have an empty element or not use .empty()

    //# Exmple
    std::string let[5];
    let[0] = "HI";
    let[2] = "IH";
    let[4] = "ih";
    for(int i = 0; i < (sizeof(let) / sizeof(let[0])); i++){
        if(let[i].empty()){
            std::cout << "in index: " << i << " the array is empty\n";
        }else{
            continue;
        }
    }std::cout << "\n\n";

    //! dimensions array
    //? is an array inside an array

    //& like
    /// 2 dimensions array is an array inside an array
    /// or 3 dimensions array is an array inside an array inside an array
    /// 4,5,6,7 to infinite

    //& how to write
    /// first the variable
    /// after the name write [] for how many dimensions you want
    
    /// second set the value there is two ways to do it
    
    /// the first after the value
    /// second set latter

    //# Example for 2D(2 dimensions) array
    int list_numbers[3][3] = {
        {1,2,3},
        {4,5,6},
        {7,8,9}
        };
    std::cout << list_numbers[2][1] << "\n\n";

    //# Example for 3D(3 dimensions) array
    int Llist_numbers[1][3][3];
    Llist_numbers[0][0][0]=1;
    Llist_numbers[0][0][1]=2;
    Llist_numbers[0][0][2]=3;
    Llist_numbers[0][1][0]=4;
    Llist_numbers[0][1][1]=5;
    Llist_numbers[0][1][2]=6;
    Llist_numbers[0][2][0]=7;
    Llist_numbers[0][2][1]=8;
    Llist_numbers[0][2][2]=9;
    return 0;
} 


int get_sum(int array[], int array_size){
    int sum = 0;

    /*
    for(int i=0;i<(sizeof(array) / sizeof(array[0]));i++){
        * when you want to find the size it will give you an error
        * becuse the array in here is a pointer
        sum+=array[i];
    }
    */
    ///  to fix insert the size as parameter
    
    for(int i=0;i<array_size;i++){
        sum+=array[i];
    }return sum;
}


int search_array(int array[], int array_size){
    int element;

    std::cout << "Enter an element: ";
    std::cin >> element;

    for(int i=0;i<array_size;i++){
        if(array[i]==element){
            std::cout << '\n' << element << " is in Index " << i << "\n\n";
            return i;
        }
    }std::cout << '\n' << element << " is not in the array \n\n";
    return -1;
}

void array_sort(int array[], int size){

    for(int i = 0 ; i < size - 1 ; i++ ){

        for(int j = 0 ; j < size - i - 1 ; j++ ){
            //* if you want to sort back use <
            if(array[j] > array[j+1]){
                int temp = array[j];
                array[j] = array[j+1];
                array[j+1] = temp;
            }
        }
    }
}