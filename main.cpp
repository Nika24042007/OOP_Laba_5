#include <iostream>
#include "Point.h"
#include "Tree.h"
#include "Selection.h"
#include "My_criterion.h"
#include "All_criterion.h"

int main() {
    std::cout << "alive_count: " << Point::alive() << "\n";

    Tree t;
    t.insert(Point( 2.0,  3.0));
    t.insert(Point( 5.0,  1.0));
    t.insert(Point(-1.0,  4.0));
    t.insert(Point(-3.0, -2.0));
    t.insert(Point( 1.0,  2.0));
    t.insert(Point( 4.0, -1.0));

    std::cout << "Tree_size: " << t.size()<< " hieght: " << t.hieght() << "\n";
    std::cout << "alive_count: " << Point::alive() << "\n";

    Allcriterion all;
    Selection all_sel = t.select(all);
    std::cout << "Selection_size_all:" << all_sel.size() << "\n";
    for (std::size_t i = 0; i < all_sel.size(); ++i) {
        if (auto sp = all_sel[i].lock()) {
            std::cout << sp->x() << " " << sp->y() << "\n";
        }
    }
    std::cout << "\n";

    Mycriterion my;
    Selection sel = t.select(my);
    std::cout << "Selection_size_my: " << sel.size() << "\n";
    for (std::size_t i = 0; i < sel.size(); ++i) {
        if (auto sp = sel[i].lock()) {
            std::cout << sp->x() << " " << sp->y() << "\n";
        }
    }
    std::cout << "\n";

    t.pop(Point(2.0, 3.0));
    std::cout << "Size_tree: " << t.size() << "\n";
    std::cout << "alive_count: " << Point::alive() << "\n";

    for (std::size_t i = 0; i < sel.size(); ++i) {
        if (auto sp = sel[i].lock()) {
            std::cout << sp->x() << " " << sp->y() << "\n";
        } else {
            std::cout << "Run_out\n";
        }
    }
    return 0;
}
