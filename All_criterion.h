#pragma once
#include "Criterion.h"
#include "Point.h"

class Allcriterion: public Criterion{
    public:
        Allcriterion() =default;

        bool chek(const Point&) const override;
};