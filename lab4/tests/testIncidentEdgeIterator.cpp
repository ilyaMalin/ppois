#include <UnitTest++/UnitTest++.h>
#include "graph.hpp"
#include "bookShop.hpp"
#include <stdexcept>
#include <utility>
#include <vector>

SUITE(INCIDENTEDGEITERATOR)
{
    TEST(FORWARDCONSTANDISOLATED)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addVertex(3);
        g.addVertex(4);
        g.addVertex(5);
        g.addEdge({2, 1});
        g.addEdge({2, 3});
        g.addEdge({2, 4});

        CHECK(g.incidentEdgesBegin(5) == g.incidentEdgesEnd(5));

        std::vector<std::pair<int, int>> inc;
        for (auto it = g.incidentEdgesBegin(2); it != g.incidentEdgesEnd(2); ++it)
        {
            inc.push_back(*it);
        }
        std::vector<std::pair<int, int>> expected{{2, 1}, {2, 3}, {2, 4}};
        CHECK(inc == expected);

        const graph<int> &cg = g;
        std::vector<std::pair<int, int>> cInc;
        for (auto it = cg.cincidentEdgesBegin(2); it != cg.cincidentEdgesEnd(2); ++it)
        {
            cInc.push_back(*it);
        }
        CHECK(cInc == expected);
    }

    TEST(BIDIRECTIONALANDREVERSE)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addVertex(3);
        g.addEdge({2, 1});
        g.addEdge({2, 3});

        auto it = g.incidentEdgesBegin(2);
        CHECK_EQUAL(2, it->first);
        CHECK_EQUAL(1, it->second);
        auto old = it++;
        CHECK_EQUAL(1, old->second);
        CHECK_EQUAL(3, it->second);

        graph<int>::const_incident_edge_iterator cit = it;
        CHECK(cit == it);
        auto old2 = cit--;
        CHECK_EQUAL(3, old2->second);
        CHECK_EQUAL(1, cit->second);
        CHECK(cit != it);

        std::vector<std::pair<int, int>> rev;
        for (auto rit = g.rincidentEdgesBegin(2); rit != g.rincidentEdgesEnd(2); ++rit)
        {
            rev.push_back(*rit);
        }
        std::vector<std::pair<int, int>> expectedRev{{2, 3}, {2, 1}};
        CHECK(rev == expectedRev);

        const graph<int> &cg = g;
        std::vector<std::pair<int, int>> cRev;
        for (auto rit = cg.crincidentEdgesBegin(2); rit != cg.crincidentEdgesEnd(2); ++rit)
        {
            cRev.push_back(*rit);
        }
        CHECK(cRev == expectedRev);
    }

    TEST(EXCEPTIONS)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addEdge({1, 2});

        CHECK_THROW(g.incidentEdgesBegin(99), std::out_of_range);
        CHECK_THROW(g.incidentEdgesEnd(99), std::out_of_range);
        CHECK_THROW(*g.incidentEdgesEnd(1), std::out_of_range);
        CHECK_THROW(++g.incidentEdgesEnd(1), std::out_of_range);
        CHECK_THROW(--g.incidentEdgesBegin(1), std::out_of_range);

        graph<int>::incident_edge_iterator uninit;
        CHECK_THROW(*uninit, std::out_of_range);
        CHECK_THROW(++uninit, std::out_of_range);
        CHECK_THROW(--uninit, std::out_of_range);
    }

    TEST(BOOKSHOPINCIDENTEDGEITERATOR)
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

        auto it = g.cincidentEdgesBegin(s1);
        CHECK((*it).first == s1);
        CHECK((*it).second == s2);
    }
}
