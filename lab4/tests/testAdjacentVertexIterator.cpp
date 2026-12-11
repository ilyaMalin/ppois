#include <UnitTest++/UnitTest++.h>
#include "graph.hpp"
#include "bookShop.hpp"
#include <stdexcept>

SUITE(ADJACENTVERTEXITERATOR)
{
    TEST(FORWARD_CONST_AND_ISOLATED)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addVertex(3);

        CHECK(g.adjacentVerticesBegin(1) == g.adjacentVerticesEnd(1));

        const graph<int> &cg = g;

        CHECK(cg.adjacentVerticesBegin(1) == cg.adjacentVerticesEnd(1));
        CHECK(cg.cadjacentVerticesBegin(1) == cg.cadjacentVerticesEnd(1));
    }

    TEST(BIDIRECTIONAL_AND_REVERSE)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);

        auto it = g.adjacentVerticesBegin(1);
        auto end = g.adjacentVerticesEnd(1);

        CHECK(it == end);

        CHECK(g.radjacentVerticesBegin(1) ==
              g.radjacentVerticesEnd(1));

        const graph<int> &cg = g;

        CHECK(cg.radjacentVerticesBegin(1) ==
              cg.radjacentVerticesEnd(1));

        CHECK(cg.cradjacentVerticesBegin(1) ==
              cg.cradjacentVerticesEnd(1));
    }

    TEST(EXCEPTIONS)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);

        CHECK_THROW(g.adjacentVerticesBegin(99), std::out_of_range);
        CHECK_THROW(g.adjacentVerticesEnd(99), std::out_of_range);

        CHECK_THROW(*g.adjacentVerticesEnd(1), std::out_of_range);
        CHECK_THROW(++g.adjacentVerticesEnd(1), std::out_of_range);
        CHECK_THROW(--g.adjacentVerticesBegin(1), std::out_of_range);

        graph<int>::adjacent_vertex_iterator uninit;

        CHECK_THROW(*uninit, std::out_of_range);
        CHECK_THROW(uninit.operator->(), std::out_of_range);
        CHECK_THROW(++uninit, std::out_of_range);
        CHECK_THROW(--uninit, std::out_of_range);
    }

    TEST(BOOKSHOP_ADJACENT_VERTEX_ITERATOR)
    {
        bookShop s1(1);
        s1.setBook("A", 1.0f);

        bookShop s2(2);
        s2.setBook("B", 2.0f);

        graph<bookShop> g;
        g.addVertex(s1);
        g.addVertex(s2);

        CHECK(g.adjacentVerticesBegin(s1) ==
              g.adjacentVerticesEnd(s1));

        const graph<bookShop> &cg = g;

        CHECK(cg.cadjacentVerticesBegin(s1) ==
              cg.cadjacentVerticesEnd(s1));
    }
}