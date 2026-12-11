#include <UnitTest++/UnitTest++.h>
#include "graph.hpp"
#include "bookShop.hpp"
#include <sstream>
#include <stdexcept>
#include <string>

SUITE(GRAPH)
{
    TEST(EMPTYGRAPH)
    {
        graph<int> g;
        CHECK(g.empty());
        CHECK_EQUAL(0u, g.getAmountVertex());
        CHECK_EQUAL(0u, g.getAmountEdge());

        std::ostringstream emptyOut;
        emptyOut << g;
        CHECK_EQUAL("{}", emptyOut.str());
    }

    TEST(ADDANDCONTAINS)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addVertex(3);

        CHECK(!g.empty());
        CHECK_EQUAL(3u, g.getAmountVertex());
        CHECK(g.containsVertex(1));
        CHECK(g.containsVertex(2));
        CHECK(!g.containsVertex(99));

        CHECK_THROW(g.addVertex(1), std::invalid_argument);

        g.addEdge({1, 2});
        g.addEdge({2, 3});
        g.addEdge({1, 1});

        CHECK_EQUAL(3u, g.getAmountEdge());
        CHECK(g.containsEdge({1, 2}));
        CHECK(g.containsEdge({2, 1}));
        CHECK(g.containsEdge({1, 1}));
        CHECK(!g.containsEdge({1, 3}));
        CHECK(!g.containsEdge({99, 1}));

        CHECK_THROW(g.addEdge({1, 2}), std::invalid_argument);
        CHECK_THROW(g.addEdge({1, 99}), std::invalid_argument);
        CHECK_THROW(g.addEdge({99, 1}), std::invalid_argument);

        std::ostringstream out;
        out << g;
        CHECK(!out.str().empty());
    }

    TEST(DEGREES)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addVertex(3);
        g.addEdge({1, 2});
        g.addEdge({2, 3});
        g.addEdge({1, 1});

        CHECK_EQUAL(2u, g.getVertexDegree(1));
        CHECK_EQUAL(2u, g.getVertexDegree(2));
        CHECK_EQUAL(1u, g.getVertexDegree(3));
        CHECK_THROW(g.getVertexDegree(99), std::out_of_range);

        CHECK_EQUAL(2u, g.getEdgeDegree({1, 2}));
        CHECK_EQUAL(1u, g.getEdgeDegree({1, 1}));
        CHECK_THROW(g.getEdgeDegree({1, 3}), std::out_of_range);
    }

    TEST(COPYASSIGNCOMPARE)
    {
        graph<int> g;
        g.addVertex(1);
        g.addVertex(2);
        g.addEdge({1, 2});

        graph<int> copyG(g);
        CHECK(g == copyG);
        CHECK(!(g != copyG));
        CHECK(g <= copyG);
        CHECK(g >= copyG);
        CHECK(!(g < copyG));
        CHECK(!(g > copyG));

        graph<int> assignedG;
        assignedG = g;
        CHECK(assignedG == g);

        assignedG.addVertex(3);
        CHECK(g != assignedG);
        CHECK(g < assignedG);
        CHECK(g <= assignedG);
        CHECK(assignedG > g);
        CHECK(assignedG >= g);

        assignedG.clear();
        CHECK(assignedG.empty());
        CHECK_EQUAL(0u, assignedG.getAmountVertex());
        CHECK_EQUAL(0u, assignedG.getAmountEdge());
    }

    TEST(REMOVALS)
    {
        graph<std::string> g;
        g.addVertex("A");
        g.addVertex("B");
        g.addVertex("C");
        g.addEdge({"A", "B"});
        g.addEdge({"B", "C"});
        g.addEdge({"A", "C"});

        g.removeEdge({"A", "C"});
        CHECK(!g.containsEdge({"A", "C"}));
        CHECK(!g.containsEdge({"C", "A"}));
        CHECK_EQUAL(2u, g.getAmountEdge());

        CHECK_THROW(g.removeEdge({"A", "C"}), std::out_of_range);
        CHECK_THROW(g.removeEdge({"A", "Z"}), std::out_of_range);

        g.removeVertex("C");
        CHECK(!g.containsVertex("C"));
        CHECK_EQUAL(2u, g.getAmountVertex());
        CHECK_EQUAL(1u, g.getAmountEdge());

        CHECK_THROW(g.removeVertex("Z"), std::out_of_range);
    }

    TEST(BOOKSHOPGRAPH)
    {
        bookShop s1(2);
        s1.setBook("Dune", 15.5f);

        bookShop s2(2);
        s2.setBook("1984", 12.0f);
        s2.setBook("Foundation", 18.0f);

        bookShop s3(1);
        s3.setBook("Solaris", 10.0f);

        graph<bookShop> g;
        g.addVertex(s1);
        g.addVertex(s2);
        g.addVertex(s3);
        g.addEdge({s1, s2});
        g.addEdge({s2, s3});

        CHECK_EQUAL(3u, g.getAmountVertex());
        CHECK_EQUAL(2u, g.getAmountEdge());
        CHECK(g.containsVertex(s1));
        CHECK(g.containsEdge({s2, s1}));
        CHECK_EQUAL(2u, g.getVertexDegree(s2));
        CHECK_EQUAL(1u, g.getEdgeDegree({s1, s2}));

        std::ostringstream out;
        out << g;
        CHECK(!out.str().empty());

        g.removeVertex(s2);
        CHECK(!g.containsVertex(s2));
        CHECK_EQUAL(0u, g.getAmountEdge());
    }
}
