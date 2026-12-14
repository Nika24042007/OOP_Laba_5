#include <gtest/gtest.h>
#include "Point.h"
#include "Tree.h"
#include "Selection.h"
#include "My_criterion.h"
#include "All_criterion.h"



TEST(TreeTest, InsertAndDuplicate) {
    Tree t;
    EXPECT_EQ(t.size(), 0);

    EXPECT_TRUE(t.insert(Point(1.0, 2.0)));
    EXPECT_EQ(t.size(), 1);

    EXPECT_TRUE(t.insert(Point(3.0, 4.0)));
    EXPECT_EQ(t.size(), 2);
    EXPECT_FALSE(t.insert(Point(1.0, 2.0)));
    EXPECT_EQ(t.size(), 2);
}
TEST(TreeTest, FindReturnsRealRecord) {
    Tree t;
    t.insert(Point(5.0, 7.0));

    auto wp = t.find(Point(5.0, 7.0));
    auto sp = wp.lock();
    ASSERT_NE(sp, nullptr);
    EXPECT_DOUBLE_EQ(sp->x(), 5.0);
    EXPECT_DOUBLE_EQ(sp->y(), 7.0);
}

TEST(TreeTest, FindMissing) {
    Tree t;
    t.insert(Point(1.0, 1.0));

    auto wp = t.find(Point(99.0, 99.0));
    EXPECT_TRUE(wp.expired());
}

TEST(TreeTest, FindAfterDelete) {
    Tree t;
    t.insert(Point(2.0, 3.0));
    EXPECT_TRUE(t.pop(Point(2.0, 3.0)));

    auto wp = t.find(Point(2.0, 3.0));
    EXPECT_TRUE(wp.expired());
}


TEST(TreeTest, Height) {
    Tree empty;
    EXPECT_EQ(empty.hieght(), 0);

    Tree leaf;
    leaf.insert(Point(1.0, 1.0));
    EXPECT_EQ(leaf.hieght(), 1);
    Tree deep;
    deep.insert(Point(5.0, 5.0));
    deep.insert(Point(3.0, 3.0));
    deep.insert(Point(7.0, 7.0));
    deep.insert(Point(2.0, 2.0));
    EXPECT_GE(deep.hieght(), 3);
}

TEST(TreeTest, InorderAscending) {
    Tree t;
    t.insert(Point(5.0, 5.0));
    t.insert(Point(2.0, 3.0));
    t.insert(Point(8.0, 1.0));
    t.insert(Point(1.0, 9.0));
    t.insert(Point(3.0, 0.0));

    Allcriterion all;
    Selection s = t.select(all);
    ASSERT_EQ(s.size(), 5);
    for (std::size_t i = 1; i < s.size(); ++i) {
        auto prev = s[i - 1].lock();
        auto curr = s[i].lock();
        ASSERT_NE(prev, nullptr);
        ASSERT_NE(curr, nullptr);
        EXPECT_TRUE(*prev < *curr);
    }
}



TEST(TreeTest, DeleteLeaf) {
    Tree t;
    t.insert(Point(5.0, 5.0));
    t.insert(Point(2.0, 2.0));
    EXPECT_EQ(t.size(), 2);

    EXPECT_TRUE(t.pop(Point(2.0, 2.0)));
    EXPECT_EQ(t.size(), 1);
    EXPECT_TRUE(t.find(Point(2.0, 2.0)).expired());
    Allcriterion all;
    Selection s = t.select(all);
    ASSERT_EQ(s.size(), 1);
    auto sp = s[0].lock();
    ASSERT_NE(sp, nullptr);
    EXPECT_DOUBLE_EQ(sp->x(), 5.0);
}
TEST(TreeTest, DeleteOneChild) {
    Tree t;
    t.insert(Point(5.0, 5.0));
    t.insert(Point(3.0, 3.0));
    t.insert(Point(2.0, 2.0));
    EXPECT_TRUE(t.pop(Point(3.0, 3.0)));
    EXPECT_EQ(t.size(), 2);

    auto sp = t.find(Point(2.0, 2.0)).lock();
    ASSERT_NE(sp, nullptr);
    EXPECT_DOUBLE_EQ(sp->x(), 2.0);
}

TEST(TreeTest, DeleteTwoChildren) {
    Tree t;
    t.insert(Point(5.0, 5.0));
    t.insert(Point(3.0, 3.0));
    t.insert(Point(7.0, 7.0));
    t.insert(Point(2.0, 2.0));
    t.insert(Point(4.0, 4.0));
    t.insert(Point(6.0, 6.0));
    t.insert(Point(8.0, 8.0));

    EXPECT_TRUE(t.pop(Point(5.0, 5.0)));
    EXPECT_EQ(t.size(), 6);
    Allcriterion all;
    Selection s = t.select(all);
    ASSERT_EQ(s.size(), 6);
    for (std::size_t i = 1; i < s.size(); ++i) {
        auto a = s[i - 1].lock();
        auto b = s[i].lock();
        ASSERT_NE(a, nullptr);
        ASSERT_NE(b, nullptr);
        EXPECT_TRUE(*a < *b);
    }
}

TEST(TreeTest, DeleteMissing) {
    Tree t;
    t.insert(Point(1.0, 1.0));
    EXPECT_EQ(t.size(), 1);

    EXPECT_FALSE(t.pop(Point(99.0, 99.0)));
    EXPECT_EQ(t.size(), 1);
}

TEST(TreeTest, SelectionByMyCriterion) {
    Tree t;
    t.insert(Point( 2.0,  3.0));
    t.insert(Point(-1.0,  4.0));
    t.insert(Point( 5.0,  1.0));
    t.insert(Point( 4.0, -2.0));
    t.insert(Point( 1.0,  2.0));

    Mycriterion my;
    Selection s = t.select(my);
    ASSERT_EQ(s.size(), 3);

    auto a = s[0].lock();
    auto b = s[1].lock();
    auto c = s[2].lock();
    ASSERT_NE(a, nullptr);
    ASSERT_NE(b, nullptr);
    ASSERT_NE(c, nullptr);
    EXPECT_TRUE(*a < *b);
    EXPECT_TRUE(*b < *c);

    EXPECT_DOUBLE_EQ(a->x(), 1.0); EXPECT_DOUBLE_EQ(a->y(), 2.0);
    EXPECT_DOUBLE_EQ(b->x(), 2.0); EXPECT_DOUBLE_EQ(b->y(), 3.0);
    EXPECT_DOUBLE_EQ(c->x(), 5.0); EXPECT_DOUBLE_EQ(c->y(), 1.0);
}

TEST(TreeTest, SelectionEmpty) {
    Tree t;
    t.insert(Point(-1.0, -2.0));
    t.insert(Point(-3.0, -4.0));

    Mycriterion my;
    Selection s = t.select(my);
    EXPECT_EQ(s.size(), 0);
    EXPECT_TRUE(s.empty());
}

TEST(TreeTest, TwoDifferentCriteria) {
    Tree t;
    t.insert(Point( 2.0,  3.0));
    t.insert(Point(-1.0,  4.0));
    t.insert(Point( 5.0,  1.0));

    Mycriterion my;
    Allcriterion all;
    Selection s1 = t.select(my);
    Selection s2 = t.select(all);
    EXPECT_EQ(s1.size(), 2);
    EXPECT_EQ(s2.size(), 3);
}

TEST(TreeTest, SelectIsConst) {
    Tree t;
    t.insert(Point(1.0, 2.0));
    t.insert(Point(3.0, 4.0));

    std::size_t size_before = t.size();
    std::size_t h_before = t.hieght();

    Mycriterion my;
    Selection s = t.select(my);
    (void)s;
    EXPECT_EQ(t.size(), size_before);
    EXPECT_EQ(t.hieght(), h_before);
}

TEST(TreeTest, SelectionCopyAndMove) {
    Tree t;
    t.insert(Point(1.0, 2.0));
    t.insert(Point(3.0, 4.0));

    Mycriterion my;
    Selection s1 = t.select(my);
    ASSERT_EQ(s1.size(), 2);

    Selection s2(s1);
    EXPECT_EQ(s2.size(), 2);
    EXPECT_EQ(s1.size(), 2);

    Selection s3(std::move(s1));
    EXPECT_EQ(s3.size(), 2);
    EXPECT_EQ(s1.size(), 0);
    EXPECT_TRUE(s1.empty());
}

TEST(TreeTest, SelectionExpiredAfterDelete) {
    Tree t;
    t.insert(Point(2.0, 3.0));
    t.insert(Point(5.0, 1.0));

    Mycriterion my;
    Selection s = t.select(my);
    ASSERT_EQ(s.size(), 2);

    EXPECT_FALSE(s[0].expired());
    EXPECT_FALSE(s[1].expired());
    EXPECT_TRUE(t.pop(Point(2.0, 3.0)));
    EXPECT_EQ(s.size(), 2);
    EXPECT_TRUE(s[0].expired());
    EXPECT_FALSE(s[1].expired());
}

TEST(TreeTest, AliveCounterAfterDestroy) {
    std::size_t before = Point::alive();
    {
        Tree t;
        t.insert(Point(1.0, 1.0));
        t.insert(Point(2.0, 2.0));
        t.insert(Point(3.0, 3.0));
        EXPECT_EQ(Point::alive(), before + 3);
    }
    EXPECT_EQ(Point::alive(), before);
}
TEST(TreeTest, AliveCounterAfterDelete) {
    std::size_t before = Point::alive();
    Tree t;
    t.insert(Point(1.0, 1.0));
    t.insert(Point(2.0, 2.0));
    EXPECT_EQ(Point::alive(), before + 2);

    EXPECT_TRUE(t.pop(Point(1.0, 1.0)));
    EXPECT_EQ(Point::alive(), before + 1);

    // Неудалённый ключ счётчик не меняет
    EXPECT_FALSE(t.pop(Point(99.0, 99.0)));
    EXPECT_EQ(Point::alive(), before + 1);
}