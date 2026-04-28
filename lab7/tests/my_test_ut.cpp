#include <unrolled_list.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <list>

TEST(UnrolledLinkedList, IteratorTraversalWithFullNodes) {
    constexpr size_t node_size = 5;
    unrolled_list<int, node_size> ul;
    std::list<int> sl;

    for (int i = 0; i < node_size * 3; i++) {
        ul.push_back(i);
        sl.push_back(i);
    }

    auto ul_it = ul.begin();
    auto sl_it = sl.begin();
    while (sl_it != sl.end()) {
        ASSERT_EQ(*ul_it, *sl_it);
        ++ul_it;
        ++sl_it;
    }

    auto ul_rit = ul.rbegin();
    auto sl_rit = sl.rbegin();
    while (sl_rit != sl.rend()) {
        ASSERT_EQ(*ul_rit, *sl_rit);
        ++ul_rit;
        ++sl_rit;
    }
}


TEST(UnrolledLinkedList, BoundaryInsertions) {
    unrolled_list<int> ul;


    ul.insert(ul.begin(), 5);
    ASSERT_EQ(ul.front(), 5);


    ul.clear();
    ul.insert(ul.end(), 10);
    ASSERT_EQ(ul.back(), 10);


    ul.insert(ul.begin(), 3);
    ASSERT_EQ(ul.front(), 3);


    ul.insert(ul.end(), 15);
    ASSERT_EQ(ul.back(), 15);
}


TEST(UnrolledLinkedList, ReverseIteratorOperations) {
    unrolled_list<int> ul;
    std::list<int> sl;

    for (int i = 0; i < 10; i++) {
        ul.push_back(i);
        sl.push_back(i);
    }

    auto ul_rit = ul.rbegin();
    auto sl_rit = sl.rbegin();

    while (sl_rit != sl.rend()) {
        ASSERT_EQ(*ul_rit, *sl_rit);
        ++ul_rit;
        ++sl_rit;
    }

    --ul_rit;
    --sl_rit;
    ASSERT_EQ(*ul_rit, *sl_rit);
}
