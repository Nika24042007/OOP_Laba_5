#include "Selection.h"
#include <memory>

Selection::Selection(): data_(nullptr), size_(0), capacity_(0){}

Selection::Selection(const Selection& other):data_(nullptr), size_(other.size_), capacity_(other.capacity_){
    if(other.data_){
        data_ = std::make_unique<std::weak_ptr<Point>[]>(capacity_);
        for(std::size_t i = 0; i < size_; ++i){
            data_[i] = other.data_[i];
        }
    }
}

Selection::Selection(Selection&& other) noexcept: data_(std::move(other.data_)), size_(other.size_), capacity_(other.capacity_){
    other.size_ = 0;
    other.capacity_ = 0;
}

Selection& Selection::operator=(const Selection& other){
    if(&other != this){
        Selection tmp(other);

        std::swap(data_, tmp.data_);
        std::swap(size_, tmp.size_);
        std::swap(capacity_, tmp.capacity_);


    }
    return *this;
}

Selection& Selection::operator=(Selection&& other) noexcept{
    if(&other != this){
        data_.reset();

        data_ = std::move(other.data_);
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.size_= 0;
        other.capacity_ = 0;

    }
    return *this;
}

Selection::~Selection(){}

std::weak_ptr<Point> Selection::operator[](std::size_t idx)const{
    return data_[idx];
}

void Selection::push_back(std::weak_ptr<Point> node){
    if(size_ == capacity_){
        std::size_t new_capacity_ = capacity_ ? capacity_ * 2 : 1;
        auto new_data_ = std::make_unique<std::weak_ptr<Point>[]>(new_capacity_);
        for(std::size_t i = 0; i < size_; ++i){
            new_data_[i] = data_[i];
        }
        data_ = std::move(new_data_);
        capacity_ = new_capacity_;
    }
    data_[size_] = node;
    ++size_;
}

bool Selection::empty() const {
    return (size_ == 0);
}