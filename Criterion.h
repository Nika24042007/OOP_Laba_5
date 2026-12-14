#pragma once
#include "Point.h"

class Criterion{
    public:
        Criterion() =default;
        virtual ~Criterion() =default;
        Criterion(const Criterion&) =delete;
        Criterion(Criterion&&) =delete;
        Criterion& operator=(const Criterion&) =delete;
        Criterion& operator=(Criterion&&) =delete;

        virtual bool chek(const Point&) const = 0;
};