#include"Pool_allocator.h"
#include"Student.h"
int main() {
    PoolAllocator<Student> pools(5);

    Student* stud = new (pools.allocate()) Student("Jan", 22, 15.2);
    Student* stud1 = new (pools.allocate()) Student("Jack", 19, 12.6);

    std::cout << pools.available() << std::endl;

    stud->~Student();
    pools.deallocate(stud);
    std::cout << pools.available() << std::endl;

    PoolAllocator<int> poolss(20);
    int* arr[20];
    for (int i = 0; i < 20; i++) {
        arr[i] = new (poolss.allocate()) int(i);
        std::cout << poolss.available() << std::endl;   
    }

    for (int i = 0; i < 20; i++) {
        std::cout << *(arr[i]) << std::endl;
    }

    for (int i = 0; i < 20; i++) {
        poolss.deallocate(arr[i]);
        std::cout << poolss.available() << std::endl;
    }    
}