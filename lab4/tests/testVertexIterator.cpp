#include <UnitTest++/UnitTest++.h>
#include "graph.hpp"
#include "bookShop.hpp"
#include <stdexcept>
#include <vector>

SUITE(VERTEXITERATOR)
{
    TEST(FORWARDANDCONST)
    {
        graph<int> g;
        g.addVertex(10);
        g.addVertex(20);
        g.addVertex(30);

        std::vector<int> forward;
        for (auto it = g.begin(); it != g.end(); ++it)
        {
            forward.push_back(*it);
        }
        int expected[] = {10, 20, 30};
        CHECK_ARRAY_EQUAL(expected, forward, 3);

        std::vector<int> constForward;
        for (auto it = g.cbegin(); it != g.cend(); ++it)
        {
            constForward.push_back(*it);
        }
        CHECK_ARRAY_EQUAL(expected, constForward, 3);

        const graph<int> &cg = g;
        CHECK(cg.begin() == g.cbegin());
        CHECK(cg.end() == g.cend());
    }

    TEST(BIDIRECTIONALANDCONVERSION)
    {
        graph<int> g;
        g.addVertex(10);
        g.addVertex(20);
        g.addVertex(30);

        auto it = g.begin();
        CHECK_EQUAL(10, *it);
        auto old = it++;
        CHECK_EQUAL(10, *old);
        CHECK_EQUAL(20, *it);

        graph<int>::const_vertex_iterator cit = it;
        CHECK(cit == it);
        CHECK_EQUAL(20, *(cit.operator->()));

        auto old2 = cit--;
        CHECK_EQUAL(20, *old2);
        CHECK_EQUAL(10, *cit);
        CHECK(cit != it);
    }

    TEST(REVERSETRAVERSAL)
    {
        graph<int> g;
        g.addVertex(10);
        g.addVertex(20);
        g.addVertex(30);

        std::vector<int> rev;
        for (auto rit = g.rbegin(); rit != g.rend(); ++rit)
        {
            rev.push_back(*rit);
        }
        int expected[] = {30, 20, 10};
        CHECK_ARRAY_EQUAL(expected, rev, 3);

        const graph<int> &cg = g;
        std::vector<int> constRev;
        for (auto rit = cg.crbegin(); rit != cg.crend(); ++rit)
        {
            constRev.push_back(*rit);
        }
        CHECK_ARRAY_EQUAL(expected, constRev, 3);
        CHECK(cg.rbegin() == cg.crbegin());
        CHECK(cg.rend() == cg.crend());
    }

    TEST(ERASEANDEXCEPTIONS)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);

        auto it = g.begin();
        g.removeVertex(it);
        CHECK_EQUAL(1u, g.getAmountVertex());
        CHECK(!g.containsVertex(1));

        CHECK_THROW(g.removeVertex(g.end()), std::out_of_range);

        graph<int>::vertex_iterator uninit;
        CHECK_THROW(*uninit, std::out_of_range);
        CHECK_THROW(uninit.operator->(), std::out_of_range);
        CHECK_THROW(++uninit, std::out_of_range);
        CHECK_THROW(--uninit, std::out_of_range);
        CHECK_THROW(*g.end(), std::out_of_range);
        CHECK_THROW(++g.end(), std::out_of_range);
        CHECK_THROW(--g.begin(), std::out_of_range);
    }

    TEST(BOOKSHOPVERTEXITERATOR)
    {
        bookShop s1(1);
        s1.setBook("Alpha", 5.0f);
        bookShop s2(2);
        s2.setBook("Beta", 10.0f);
        s2.setBook("Gamma", 12.0f);

        graph<bookShop> g;
        g.addVertex(s2);
        g.addVertex(s1);

        auto it = g.cbegin();
        CHECK(*it == s1);
        ++it;
        CHECK(*it == s2);
    }
}
