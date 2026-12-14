#pragma once
#include <cstddef>
#include <memory>

#include "Point.h"



class Selection{
    private:
        std::unique_ptr<std::weak_ptr<Point>[]> data_;
        std::size_t size_;
        std::size_t capacity_;

    public:

        Selection();
        Selection(const Selection&);
        Selection(Selection&&) noexcept;
        Selection& operator=(const Selection&);
        Selection& operator=(Selection&&) noexcept;
        ~Selection();

        std::weak_ptr<Point> operator[](std::size_t)const;
        void push_back(std::weak_ptr<Point>);
        bool empty() const;

        std::size_t size() const {return size_;};
};