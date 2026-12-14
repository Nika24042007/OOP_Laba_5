#include "Tree.h"
#include "Selection.h"
#include <utility>
#include <cstddef>
#include <memory>

struct Tree::Node{
    std::unique_ptr<Node> left_;
    std::unique_ptr<Node> right_;
    std::shared_ptr<Point> p_;
};
Tree::Tree() = default;

Tree::~Tree() = default;

Tree::Tree(Tree&& other) noexcept: root_(std::move(other.root_)), size_(other.size_){
    other.size_= 0;
}

Tree& Tree::operator=(Tree&& other) noexcept{
    if(&other != this){
        root_ = std::move(other.root_);
        size_ = other.size_;
        other.size_ = 0;
    }
    return *this;
}

bool Tree::insert(const Point& p){
    auto put = std::make_shared<Point>(p);
    bool succes = help_insert(root_, put);
    if(succes){
        ++size_;
    }
    return succes;
}

bool Tree::help_insert(std::unique_ptr<Node>& node, std::shared_ptr<Point> p){
    if(!node){
        node = std::make_unique<Node>();
        node->p_ = std::move(p);
        return true;
    }

    if(*node->p_ < *p){
        return help_insert(node->right_, p);
    }else if(*p < *node->p_){
        return help_insert(node->left_, p);
    }else{
        return false;
    }
}

bool Tree::pop(const Point& p){
    auto remove = std::make_shared<Point>(p);
    bool succes = help_pop(root_, remove);
    if(succes){
        --size_;
    }
    return succes;
}

bool Tree::help_pop(std::unique_ptr<Node>& node, std::shared_ptr<Point> p){
    if(!node){
        return false;
    }
    if(*node->p_ < *p){
        return help_pop(node->right_, p);
    }else if(*p < *node->p_){
        return help_pop(node->left_, p);
    }else{
        if(!node->left_ && !node->right_){
            node.reset();
        }else if(!node->right_){
            node = std::move(node->left_);
        }else if(!node->left_){
            node = std::move(node->right_);
        }else{
            Node* min_node = find_min(node->right_.get());
            node->p_ = min_node->p_;
            help_pop(node->right_, min_node->p_);
        }
    }
    return true;
}

Tree::Node* Tree::find_min(Node* node){
    while(node->left_){
        node = node->left_.get();
    }
    return node;
}

std::weak_ptr<Point> Tree::find(const Point& p){
    return help_find(root_.get(), p);
}

std::weak_ptr<Point> Tree::help_find(const Node* node, const Point& p){
    if(!node){
        return {};
    }
    if(p < *node->p_){
        return help_find(node->left_.get(), p);
    }else if(*node->p_ < p){
        return help_find(node->right_.get(), p);
    }else{
        return node->p_;
    }
}

std::size_t Tree::hieght() noexcept{
    return help_hieght(root_.get());
}

std::size_t Tree::help_hieght(const Node* node) noexcept{
    if(!node){
        return 0;
    }
    std::size_t right_h = help_hieght(node->right_.get());
    std::size_t left_h = help_hieght(node->left_.get());

    return 1+std::max(right_h, left_h);
}

Selection Tree::select(const Criterion& c) const{
    Selection res;
    help_select(c, root_.get(), res);
    return res;
}

void Tree::help_select(const Criterion& c, const Node* node, Selection& res){
    if (!node){
        return;
    }

    help_select(c, node->left_.get(), res);
    if(c.chek(*node->p_)){
        res.push_back(node->p_);
    }
    help_select(c, node->right_.get(), res);
}