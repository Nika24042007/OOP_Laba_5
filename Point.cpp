#include <Point.h>

std::size_t Point::alive_count = 0;

Point::Point(double x, double y): x_(x), y_(y) {
    ++alive_count;
}

Point::Point(const Point& other): x_(other.x_), y_(other.y_) {
    ++alive_count;
}

Point::Point(Point&& other) noexcept: x_(other.x_), y_(other.y_){
    ++alive_count;
}

Point& Point::operator=(const Point& other){
    if(&other != this){
        x_ = other.x_;
        y_ = other.y_;
    }
    return *this;
}

Point& Point::operator=(Point&& other) noexcept{
    if(&other != this){
        x_ = other.x_;
        y_ = other.y_;
    }
    return *this;
}

Point::~Point(){
    --alive_count;
}

bool Point::operator<(const Point& other) const{
    if(x_ == other.x_){
        return y_<other.y_;
    }else{
        return x_<other.x_;
    }
}

bool Point::operator==(const Point& other) const{
    return !(*this < other || other < *this);
}