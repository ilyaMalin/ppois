#include <UnitTest++/UnitTest++.h>
#include "graph.hpp"
#include "bookShop.hpp"
#include <stdexcept>
#include <utility>
#include <vector>

SUITE(EDGEITERATOR)
{
    TEST(EMPTYANDDEDUPLICATED)
    {
        graph<int> emptyG;
        CHECK(emptyG.edgesBegin() == emptyG.edgesEnd());
        const graph<int> &cEmptyG = emptyG;
        CHECK(cEmptyG.edgesBegin() == cEmptyG.edgesEnd());

        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addVertex(3);
        g.addVertex(4);
        g.addEdge({1, 2});
        g.addEdge({1, 3});
        g.addEdge({2, 4});
        g.addEdge({3, 3});

        std::vector<std::pair<int, int>> edges;
        for (auto it = g.edgesBegin(); it != g.edgesEnd(); ++it)
        {
            edges.push_back(*it);
        }
        std::vector<std::pair<int, int>> expected{{1, 2}, {1, 3}, {2, 4}, {3, 3}};
        CHECK(edges == expected);

        const graph<int> &cg = g;
        std::vector<std::pair<int, int>> constEdges;
        for (auto it = cg.cedgesBegin(); it != cg.cedgesEnd(); ++it)
        {
            constEdges.push_back(*it);
        }
        CHECK(constEdges == expected);
    }

    TEST(BIDIRECTIONALANDREVERSE)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addVertex(3);
        g.addEdge({1, 2});
        g.addEdge({1, 3});
        g.addEdge({2, 3});

        auto eit = g.edgesBegin();
        CHECK_EQUAL(1, eit->first);
        CHECK_EQUAL(2, eit->second);
        auto old = eit++;
        CHECK_EQUAL(2, old->second);
        CHECK_EQUAL(3, eit->second);
        auto old2 = eit--;
        CHECK_EQUAL(3, old2->second);
        CHECK_EQUAL(2, eit->second);

        graph<int>::const_edge_iterator ceit = eit;
        CHECK(ceit == eit);
        CHECK(ceit != g.cedgesEnd());

        std::vector<std::pair<int, int>> revEdges;
        for (auto rit = g.redgesBegin(); rit != g.redgesEnd(); ++rit)
        {
            revEdges.push_back(*rit);
        }
        std::vector<std::pair<int, int>> expectedRev{{2, 3}, {1, 3}, {1, 2}};
        CHECK(revEdges == expectedRev);

        const graph<int> &cg = g;
        std::vector<std::pair<int, int>> cRevEdges;
        for (auto rit = cg.credgesBegin(); rit != cg.credgesEnd(); ++rit)
        {
            cRevEdges.push_back(*rit);
        }
        CHECK(cRevEdges == expectedRev);
    }

    TEST(ERASEANDEXCEPTIONS)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addEdge({1, 2});

        auto it = g.edgesBegin();
        g.removeEdge(it);
        CHECK_EQUAL(0u, g.getAmountEdge());
        CHECK(!g.containsEdge({1, 2}));
        CHECK_THROW(g.removeEdge(g.edgesEnd()), std::out_of_range);

        graph<int>::edge_iterator uninit;
        CHECK_THROW(*uninit, std::out_of_range);
        CHECK_THROW(++uninit, std::out_of_range);
        CHECK_THROW(--uninit, std::out_of_range);
        CHECK_THROW(*g.edgesEnd(), std::out_of_range);
        CHECK_THROW(++g.edgesEnd(), std::out_of_range);
        CHECK_THROW(--g.edgesBegin(), std::out_of_range);
    }

    TEST(BOOKSHOPEDGEITERATOR)
    {
        bookShop s1(1);
        s1.setBook("A", 1.0f);
        bookShop s2(2);
        s2.setBook("B", 2.0f);
        s2.setBook("C", 3.0f);

        graph<bookShop> g;
        g.addVertex(s1);
        g.addVertex(s2);
        g.addEdge({s1, s2});

        auto it = g.cedgesBegin();
        CHECK((*it).first == s1);
        CHECK((*it).second == s2);
        ++it;
        CHECK(it == g.cedgesEnd());
    }
}
