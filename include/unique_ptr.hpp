template <typename T>
UniquePtr<T>::UniquePtr(T* init) : u_ptr(init) {}


template<typename T>
UniquePtr<T>::UniquePtr(): u_ptr(nullptr) { }

template<typename T>
UniquePtr<T>::~UniquePtr(){
    //delete 先调用析构函数，再释放这一块内存
    delete this->u_ptr;
    this->u_ptr = nullptr;
}

template<typename T>
T& UniquePtr<T>::operator*() const{
    return *(this->u_ptr);
}

template<typename T>
T* UniquePtr<T>::operator-> () const{
    return u_ptr;
}

template<typename T>
UniquePtr<T>::UniquePtr(UniquePtr&& other)
    : u_ptr(other.u_ptr) {
    other.u_ptr = nullptr;
}

template<typename T>
UniquePtr<T>& UniquePtr<T>::operator=(UniquePtr&& other){
    if (this == &other) {
        return *this;
    }

    delete this->u_ptr;

    this->u_ptr = other.u_ptr;
    other.u_ptr = nullptr;

    return *this;
}


template<typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args) {
    return UniquePtr<T>(new T(std::forward<Args>(args)...));
}

template<typename T>
T* UniquePtr<T>::get(){
    return u_ptr;
}

template<typename T>
void UniquePtr<T>::reset(T* ptr = nullptr) {
    delete this->u_ptr;
    this->u_ptr = ptr;
}

template<typename T>
T* UniquePtr<T>::release(){
    T* res = this->get();
    this->u_ptr = nullptr;
    return res;
}