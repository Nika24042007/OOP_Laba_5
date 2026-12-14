#pragma once
#include <cstddef>
#include <memory>

#include "Point.h"
#include "Criterion.h"

class Selection;

class Tree{
    private:
        struct Node;
        std::unique_ptr<Node> root_;
        std::size_t size_ = 0;

        static bool help_insert(std::unique_ptr<Node>&, std::shared_ptr<Point>);
        static bool help_pop(std::unique_ptr<Node>&, std::shared_ptr<Point>);
        static std::weak_ptr<Point> help_find(const Node*, const Point&);
        static Node* find_min(Node*);
        static std::size_t help_hieght(const Node*) noexcept;
        static void help_select(const Criterion&, const Node*, Selection&);

    public:
        Tree();
        ~Tree();
        Tree(const Tree&) =delete;
        Tree(Tree&&) noexcept;
        Tree& operator=(const Tree&) =delete;
        Tree& operator=(Tree&&) noexcept;

        bool insert(const Point&);
        bool pop(const Point&);
        std::weak_ptr<Point> find(const Point&);

        std::size_t size()const{return size_;};
        std::size_t hieght() noexcept;

        Selection select(const Criterion&) const;
};