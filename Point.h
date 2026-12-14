#pragma once
#include <ostream>

class Point{
    private:
        double x_, y_;

        static std::size_t alive_count;
    public:
        Point(double, double);
        Point(const Point&);
        Point(Point&&) noexcept;
        Point& operator=(const Point&);
        Point& operator=(Point&&) noexcept;
        ~Point();

        double x()const{return x_;};
        double y()const{return y_;};
        static std::size_t alive() { return alive_count; }

        bool operator<(const Point&) const;
        bool operator==(const Point&) const;

};