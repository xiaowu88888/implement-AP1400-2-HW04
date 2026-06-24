#ifndef UNIQUE_PTR
#define UNIQUE_PTR

#include <iostream>

template<typename T>
class UniquePtr{
public:
    explicit UniquePtr(T* init);
    UniquePtr();
    UniquePtr(const UniquePtr& ptr) = delete;
    UniquePtr(UniquePtr&& other);
    
    ~UniquePtr();

    UniquePtr& operator= (const UniquePtr& ptr) = delete;
    UniquePtr& operator= (UniquePtr&& ptr); 

    T& operator* () const;
    T* operator-> () const;

    T* get();
    void reset(T* ptr = nullptr);
    T* release();


private:
    T* u_ptr;
};


\
template<typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args);



#include "unique_ptr.hpp"


#endif //UNIQUE_PTR