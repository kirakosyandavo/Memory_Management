#include<iostream>
#include<vector>
using namespace std;
struct Chunk{
    Chunk* next;
};
template<typename T>
class PoolAllocator {
public:
    explicit PoolAllocator(size_t Chunks_count);
    ~PoolAllocator();
    
    T* allocate();
    void deallocate(T* ptr);
    
    size_t capacity() const;
    size_t available() const;
    bool is_full() const;
    bool is_empty() const;
    private:
    void* free_list;
    void* pool;
    size_t chunk_count;
    size_t used;
    size_t allignment;
};
template<typename T>
PoolAllocator<T>::PoolAllocator(size_t Chunks_count):chunk_count{Chunks_count},used{0}{
    size_t Block_size = std::max(sizeof(T),sizeof(Chunk));
    allignment = std::max(alignof(Chunk),alignof(T));
    if(Block_size % allignment ! = 0) {
        Block_size=(Block_size / allignment + 1) * allignment;
              }
       pool = ::operator new(Block_size * chunk_count,align_val_t(allignment));
       free_list = pol;
       char*current = (char*)free_list;
       for(size_t i = 0;i < chunk_count-1;i++){
         ((Chunk*)current) -> next = (Chunk*)(current + Block_size);
         current += Block_size;
       }
       ((Chunk*)current)->next = nullptr;
}
template<typename T>
T* PoolAllocator<T>::allocate() {
    if(free_list == nullptr){
     throw runtime_error("no space");
    }
    void* temp = free_list;
    free_list = reinterpret_cast<Chunk*>(free_list)->next;
    used++;
    return reinterpret_cast<T*>(temp);

}
template<typename T>
void PoolAllocator<T>::deallocate(T*ptr) {
reinterpret_cast<Chunk*>(ptr)-> next = reinterpret_cast<Chunk*>(free_list);
free_list=ptr;
used--;
}
template<typename T>
PoolAllocator<T>::~PoolAllocator() {
  ::operator delete(pool,align_val_t(allignment));
}
template<typename T>
 size_t PoolAllocator<T>::capacity() const {
            return chunk_count;
 }
template<typename T> 
size_t PoolAllocator<T>::available() const {
        return chunk_count - used;
    }
template<typename T>   
bool PoolAllocator<T>::is_full() const {
        return used == chunk_count;
 }
template<typename T>
bool PoolAllocator<T>::is_empty() const {
    return used == 0;
}
class Student{
public:
Student(const string& anun,int ages,int grade):name(anun),age(ages),average_grade(grade){}
string show_name(){
    return name;
}
int show_age(){
    return age;
}
private:
string name;
int age;
double average_grade; 
};

int main(){
 PoolAllocator<Student>pools(5);
 Student*stud = new(pools.allocate())Student("Jan",22,15.2);
 Student* stud1 = new(pools.allocate())Student("Jack",19,12.6);
 cout << pools.available() << endl;
 stud->~Student();
 pools.deallocate(stud);
 cout << pools.available() << endl;
PoolAllocator<int>poolss(20);
int*arr[20];
for(int i = 0;i < 20;i++){
   arr[i] = new(poolss.allocate())int(i);
    cout << poolss.available() << endl;   
}
for(int i = 0;i < 20;i++){
    cout<<*(arr[i])<<endl;
}
for(int i = 0;i < 20;i++){
    poolss.deallocate(arr[i]);
     cout << poolss.available() << endl;
}    
}
