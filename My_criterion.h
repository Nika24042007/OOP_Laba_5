#pragma once
#include "Criterion.h"
#include "Point.h"

class Mycriterion: public Criterion{
    public:
        Mycriterion() =default;

        bool chek(const Point&) const override;
};