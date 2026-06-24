#ifndef SHARED_PTR
#define SHARED_PTR


#include <iostream>

template<typename T>
class SharedPtr{
    public:
    SharedPtr(T* init);
    SharedPtr();
    SharedPtr(const SharedPtr<T>& sPtr);


    ~SharedPtr();
    
    SharedPtr& operator= (const SharedPtr& sPtr);
    T& operator* ();
    T* operator-> ();


    T* get();
    void reset(T* ptr = nullptr);
    int count();

    private:
    T* s_ptr;
    int* use_count = nullptr;
};



template<typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args);


#include "shared_ptr.hpp"

#endif //SHARED_PTR