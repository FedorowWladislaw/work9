#include <iostream>
#include <cmath>
#include <stdexcept>
#include <typeinfo>
#include <type_traits>

template<typename T>
class MyArray {
private:
    T* arr;
    int length;
    
public:
    MyArray(int size) {
        length = size;
        arr = new T[length];
    }
    
    ~MyArray() {
        delete[] arr;
    }
    
    int size() const {
        return length;
    }
    
    void set(int index, T value) {
        if (index < 0 || index >= length) {
            throw std::out_of_range("Invalid index");
        }
        arr[index] = value;
    }
    
    void setChecked(int index, T value) {
        if (typeid(T) == typeid(int) || typeid(T) == typeid(float) || 
            typeid(T) == typeid(double) || typeid(T) == typeid(long)) {
            if (index < 0 || index >= length) {
                throw std::out_of_range("Invalid index");
            }
            arr[index] = value;
        } else {
            set(index, value);
        }
    }
    
    T get(int index) const {
        if (index < 0 || index >= length) {
            throw std::out_of_range("Invalid index");
        }
        return arr[index];
    }
    
    friend std::ostream& operator<<(std::ostream& os, const MyArray& array) {
        for (int i = 0; i < array.length; i++) {
            os << array.arr[i];
            if (i < array.length - 1) {
                os << " ";
            }
        }
        return os;
    }
    
    template<typename U = T>
    typename std::enable_if<std::is_arithmetic<U>::value, double>::type
    distance(const MyArray& other) const {
        if (length != other.length) {
            throw std::invalid_argument("Arrays have different sizes");
        }
        
        double sum = 0;
        for (int i = 0; i < length; i++) {
            double diff = static_cast<double>(arr[i]) - static_cast<double>(other.arr[i]);
            sum += diff * diff;
        }
        
        return sqrt(sum);
    }
    
    template<typename U = T>
    typename std::enable_if<!std::is_arithmetic<U>::value, double>::type
    distance(const MyArray& other) const {
        throw std::bad_typeid();
    }
};

int main() {
    MyArray<int> numbers1(3);
    MyArray<int> numbers2(3);
    
    numbers1.setChecked(0, 10);
    numbers1.setChecked(1, 20);
    numbers1.setChecked(2, 30);
    
    numbers2.setChecked(0, 40);
    numbers2.setChecked(1, 50);
    numbers2.setChecked(2, 60);
    
    std::cout << numbers1 << std::endl;
    std::cout << numbers2 << std::endl;
    
    try {
        double dist = numbers1.distance(numbers2);
        std::cout << dist << std::endl;
    } catch (const std::exception& e) {
        std::cout << e.what() << std::endl;
    }
    
    MyArray<std::string> words1(2);
    MyArray<std::string> words2(2);
    
    words1.set(0, "cat");
    words1.set(1, "dog");
    
    words2.set(0, "mouse");
    words2.set(1, "hamster");
    
    std::cout << words1 << std::endl;
    
    try {
        double dist = words1.distance(words2);
        std::cout << dist << std::endl;
    } catch (const std::bad_typeid&) {
        std::cout << "bad_typeid" << std::endl;
    }
    
    MyArray<double> arr1(2);
    MyArray<double> arr2(3);
    
    arr1.setChecked(0, 1.5);
    arr1.setChecked(1, 2.5);
    
    arr2.setChecked(0, 3.5);
    arr2.setChecked(1, 4.5);
    arr2.setChecked(2, 5.5);
    
    try {
        double dist = arr1.distance(arr2);
        std::cout << dist << std::endl;
    } catch (const std::invalid_argument& e) {
        std::cout << e.what() << std::endl;
    }
    
    return 0;
}