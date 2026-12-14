#include "My_criterion.h"
#include "Point.h"

bool Mycriterion::chek(const Point& a) const {
    return a.x() > 0.0 && a.y() > 0.0;
}