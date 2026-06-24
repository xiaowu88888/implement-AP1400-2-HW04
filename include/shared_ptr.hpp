//++优先级比*更高

template<typename T>
SharedPtr<T>::SharedPtr(T* init) : s_ptr(init), use_count(new int(1)) { }

template<typename T>
SharedPtr<T>::SharedPtr() : s_ptr(nullptr), use_count(new int(1)) { }

template<typename T>
SharedPtr<T>::SharedPtr(const SharedPtr<T>& ptr) : s_ptr(ptr.s_ptr), use_count(ptr.use_count){
    (*use_count)++;
}

template<typename T>
SharedPtr<T>::~SharedPtr(){
    (*this->use_count)--;
    if(*(this->use_count) <= 0) {
        delete this->s_ptr;
        delete this->use_count;
    }
    this->s_ptr = nullptr;
    this->use_count = nullptr;
}

template<typename T>
SharedPtr<T>& SharedPtr<T>::operator=(const SharedPtr<T>& sPtr) {
    if (this == &sPtr) {
        return *this;
    }

    (*this->use_count)--;

    if (*this->use_count <= 0) {
        delete this->s_ptr;
        delete this->use_count;
    }

    this->s_ptr = sPtr.s_ptr;
    this->use_count = sPtr.use_count;

    (*this->use_count)++;

    return *this;
}

template<typename T>
T& SharedPtr<T>::operator*(){
    return *(this->s_ptr);
}

template<typename T>
T* SharedPtr<T>::operator->(){
    return this->s_ptr;
}

template<typename T>
T* SharedPtr<T>::get(){
    return this->s_ptr;
}

template<typename T>
void SharedPtr<T>::reset(T* ptr = nullptr){
    (*this->use_count)--;
    if(*(this->use_count) <= 0){
            delete this->s_ptr;
            delete this->use_count;
    }
    this->s_ptr = ptr;
    this->use_count = new int(1);
}

template<typename T>
int SharedPtr<T>::count(){
    return *(this->use_count);
}


template<typename T, typename... Args>
UniquePtr<T> make_unique(Args&&... args) {
    return UniquePtr<T>(new T(std::forward<Args>(args)...));
}