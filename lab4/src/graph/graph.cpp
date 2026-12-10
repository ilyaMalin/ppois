#include "../../include/graph/graph.hpp"

template <typename T>
graph<T>::graph(const graph &other) : _graph(other._graph) {}

template <typename T>
bool graph<T>::empty() const
{
    return _graph.empty();
}

template <typename T>
void graph<T>::clear()
{
    _graph.clear();
}

template <typename T>
graph<T> &graph<T>::operator=(const graph &other)
{
    if (this != &other)
    {
        _graph = other._graph;
    }

    return *this;
}

template <typename T>
bool graph<T>::operator==(const graph &other) const
{
    return _graph == other._graph;
}

template <typename T>
bool graph<T>::operator!=(const graph &other) const
{
    return !(*this == other);
}

template <typename T>
bool graph<T>::operator<(const graph &other) const
{
    return _graph < other._graph;
}

template <typename T>
bool graph<T>::operator>(const graph &other) const
{
    return other < *this;
}

template <typename T>
bool graph<T>::operator<=(const graph &other) const
{
    return !(other < *this);
}

template <typename T>
bool graph<T>::operator>=(const graph &other) const
{
    return !(*this < other);
}

template <typename U>
std::ostream &operator<<(std::ostream &os, const graph<U> &graph)
{
    if (graph.empty())
    {
        os << "{}";
        return os;
    }

    std::for_each(graph.cbegin(), graph.cend(), [&](const U &vertex)
                  {
        os << vertex << ": [";
        bool first = true;
        std::for_each(graph.cadjacentVerticesBegin(vertex), graph.cadjacentVerticesEnd(vertex), [&](const U &adj)
                      {
            if (!first)
            {
                os << ", ";
            }
            os << adj;
            first = false; });
        os << "]\n"; });

    return os;
}

template <typename T>
void graph<T>::addVertex(const vertex &vertex)
{
    if (containsVertex(vertex))
    {
        throw std::invalid_argument("Vertex already exists in the graph");
    }

    _graph.emplace(vertex, neighbors{});
}

template <typename T>
void graph<T>::addEdge(const edge &edge)
{
    auto itFirst = _graph.find(edge.first);
    auto itSecond = _graph.find(edge.second);

    if (itFirst == _graph.end() || itSecond == _graph.end())
    {
        throw std::invalid_argument("Cannot add edge: one or both vertices do not exist");
    }
    else if (itFirst->second.find(edge.second) != itFirst->second.end())
    {
        throw std::invalid_argument("Edge already exists in the graph");
    }

    itFirst->second.insert(edge.second);
    if (edge.first != edge.second)
    {
        itSecond->second.insert(edge.first);
    }
}

template <typename T>
void graph<T>::removeVertex(const vertex &vertex)
{
    auto it = _graph.find(vertex);
    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot remove vertex: vertex does not exist");
    }

    for (const auto &adj : it->second)
    {
        if (adj != vertex)
        {
            _graph[adj].erase(vertex);
        }
    }

    _graph.erase(it);
}

template <typename T>
void graph<T>::removeVertex(const_vertex_iterator it)
{
    if (it._container != &_graph || it._iterator == _graph.end())
    {
        throw std::out_of_range("Cannot remove vertex: invalid or end vertex iterator");
    }

    vertex target = *it;
    removeVertex(target);
}

template <typename T>
void graph<T>::removeEdge(const edge &edge)
{
    auto itFirst = _graph.find(edge.first);
    auto itSecond = _graph.find(edge.second);

    if (itFirst == _graph.end() || itSecond == _graph.end())
    {
        throw std::out_of_range("Cannot remove edge: one or both vertices do not exist");
    }

    auto edgeIt = itFirst->second.find(edge.second);
    if (edgeIt == itFirst->second.end())
    {
        throw std::out_of_range("Cannot remove edge: edge does not exist");
    }

    itFirst->second.erase(edgeIt);
    if (edge.first != edge.second)
    {
        itSecond->second.erase(edge.first);
    }
}

template <typename T>
void graph<T>::removeEdge(const_edge_iterator it)
{
    if (it._container != &_graph || it._mapIt == _graph.end() || it._setIt == it._mapIt->second.end())
    {
        throw std::out_of_range("Cannot remove edge: invalid or end edge iterator");
    }

    edge target = *it;
    removeEdge(target);
}

template <typename T>
bool graph<T>::containsVertex(const vertex &vertex) const
{
    return _graph.find(vertex) != _graph.end();
}

template <typename T>
bool graph<T>::containsEdge(const edge &edge) const
{
    auto it = _graph.find(edge.first);
    if (it == _graph.end())
    {
        return false;
    }
    return it->second.find(edge.second) != it->second.end();
}

template <typename T>
typename graph<T>::size_type graph<T>::getAmountVertex() const
{
    return _graph.size();
}

template <typename T>
typename graph<T>::size_type graph<T>::getAmountEdge() const
{
    size_type count = 0;
    for (auto it = cedgesBegin(); it != cedgesEnd(); ++it)
    {
        ++count;
    }

    return count;
}

template <typename T>
typename graph<T>::size_type graph<T>::getVertexDegree(const vertex &vertex) const
{
    auto it = _graph.find(vertex);

    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot get vertex degree: vertex does not exist");
    }

    return it->second.size();
}

template <typename T>
typename graph<T>::size_type graph<T>::getEdgeDegree(const edge &edge) const
{
    if (!containsEdge(edge))
    {
        throw std::out_of_range("Cannot get edge degree: edge does not exist");
    }
    else if (edge.first == edge.second)
    {
        return getVertexDegree(edge.first) - 1;
    }

    return getVertexDegree(edge.first) + getVertexDegree(edge.second) - 2;
}

template <typename T>
typename graph<T>::vertex_iterator graph<T>::begin()
{
    return vertex_iterator(&_graph, _graph.begin());
}

template <typename T>
typename graph<T>::vertex_iterator graph<T>::end()
{
    return vertex_iterator(&_graph, _graph.end());
}

template <typename T>
typename graph<T>::const_vertex_iterator graph<T>::begin() const
{
    return const_vertex_iterator(&_graph, _graph.begin());
}

template <typename T>
typename graph<T>::const_vertex_iterator graph<T>::end() const
{
    return const_vertex_iterator(&_graph, _graph.end());
}

template <typename T>
typename graph<T>::const_vertex_iterator graph<T>::cbegin() const
{
    return begin();
}

template <typename T>
typename graph<T>::const_vertex_iterator graph<T>::cend() const
{
    return end();
}

template <typename T>
typename graph<T>::reverse_vertex_iterator graph<T>::rbegin()
{
    return reverse_vertex_iterator(end());
}

template <typename T>
typename graph<T>::reverse_vertex_iterator graph<T>::rend()
{
    return reverse_vertex_iterator(begin());
}

template <typename T>
typename graph<T>::const_reverse_vertex_iterator graph<T>::rbegin() const
{
    return const_reverse_vertex_iterator(end());
}

template <typename T>
typename graph<T>::const_reverse_vertex_iterator graph<T>::rend() const
{
    return const_reverse_vertex_iterator(begin());
}

template <typename T>
typename graph<T>::const_reverse_vertex_iterator graph<T>::crbegin() const
{
    return rbegin();
}

template <typename T>
typename graph<T>::const_reverse_vertex_iterator graph<T>::crend() const
{
    return rend();
}

template <typename T>
typename graph<T>::adjacent_vertex_iterator graph<T>::adjacentVerticesBegin(const vertex &vertex)
{
    auto it = _graph.find(vertex);
    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot get adjacent vertices: vertex does not exist");
    }

    return adjacent_vertex_iterator(&(it->second), it->second.begin());
}

template <typename T>
typename graph<T>::adjacent_vertex_iterator graph<T>::adjacentVerticesEnd(const vertex &vertex)
{
    auto it = _graph.find(vertex);
    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot get adjacent vertices: vertex does not exist");
    }

    return adjacent_vertex_iterator(&(it->second), it->second.end());
}

template <typename T>
typename graph<T>::const_adjacent_vertex_iterator graph<T>::adjacentVerticesBegin(const vertex &vertex) const
{
    auto it = _graph.find(vertex);
    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot get adjacent vertices: vertex does not exist");
    }

    return const_adjacent_vertex_iterator(&(it->second), it->second.begin());
}

template <typename T>
typename graph<T>::const_adjacent_vertex_iterator graph<T>::adjacentVerticesEnd(const vertex &vertex) const
{
    auto it = _graph.find(vertex);
    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot get adjacent vertices: vertex does not exist");
    }

    return const_adjacent_vertex_iterator(&(it->second), it->second.end());
}

template <typename T>
typename graph<T>::const_adjacent_vertex_iterator graph<T>::cadjacentVerticesBegin(const vertex &vertex) const
{
    return adjacentVerticesBegin(vertex);
}

template <typename T>
typename graph<T>::const_adjacent_vertex_iterator graph<T>::cadjacentVerticesEnd(const vertex &vertex) const
{
    return adjacentVerticesEnd(vertex);
}

template <typename T>
typename graph<T>::reverse_adjacent_vertex_iterator graph<T>::radjacentVerticesBegin(const vertex &vertex)
{
    return reverse_adjacent_vertex_iterator(adjacentVerticesEnd(vertex));
}

template <typename T>
typename graph<T>::reverse_adjacent_vertex_iterator graph<T>::radjacentVerticesEnd(const vertex &vertex)
{
    return reverse_adjacent_vertex_iterator(adjacentVerticesBegin(vertex));
}

template <typename T>
typename graph<T>::const_reverse_adjacent_vertex_iterator graph<T>::radjacentVerticesBegin(const vertex &vertex) const
{
    return const_reverse_adjacent_vertex_iterator(adjacentVerticesEnd(vertex));
}

template <typename T>
typename graph<T>::const_reverse_adjacent_vertex_iterator graph<T>::radjacentVerticesEnd(const vertex &vertex) const
{
    return const_reverse_adjacent_vertex_iterator(adjacentVerticesBegin(vertex));
}

template <typename T>
typename graph<T>::const_reverse_adjacent_vertex_iterator graph<T>::cradjacentVerticesBegin(const vertex &vertex) const
{
    return radjacentVerticesBegin(vertex);
}

template <typename T>
typename graph<T>::const_reverse_adjacent_vertex_iterator graph<T>::cradjacentVerticesEnd(const vertex &vertex) const
{
    return radjacentVerticesEnd(vertex);
}

template <typename T>
typename graph<T>::edge_iterator graph<T>::edgesBegin()
{
    if (_graph.empty())
    {
        return edgesEnd();
    }

    return edge_iterator(&_graph, _graph.begin(), _graph.begin()->second.begin(), true);
}

template <typename T>
typename graph<T>::edge_iterator graph<T>::edgesEnd()
{
    return edge_iterator(&_graph, _graph.end(), typename neighbors::const_iterator{}, false);
}

template <typename T>
typename graph<T>::const_edge_iterator graph<T>::edgesBegin() const
{
    if (_graph.empty())
    {
        return edgesEnd();
    }

    return const_edge_iterator(&_graph, _graph.begin(), _graph.begin()->second.begin(), true);
}

template <typename T>
typename graph<T>::const_edge_iterator graph<T>::edgesEnd() const
{
    return const_edge_iterator(&_graph, _graph.end(), typename neighbors::const_iterator{}, false);
}

template <typename T>
typename graph<T>::const_edge_iterator graph<T>::cedgesBegin() const
{
    return edgesBegin();
}

template <typename T>
typename graph<T>::const_edge_iterator graph<T>::cedgesEnd() const
{
    return edgesEnd();
}

template <typename T>
typename graph<T>::reverse_edge_iterator graph<T>::redgesBegin()
{
    return reverse_edge_iterator(edgesEnd());
}

template <typename T>
typename graph<T>::reverse_edge_iterator graph<T>::redgesEnd()
{
    return reverse_edge_iterator(edgesBegin());
}

template <typename T>
typename graph<T>::const_reverse_edge_iterator graph<T>::redgesBegin() const
{
    return const_reverse_edge_iterator(edgesEnd());
}

template <typename T>
typename graph<T>::const_reverse_edge_iterator graph<T>::redgesEnd() const
{
    return const_reverse_edge_iterator(edgesBegin());
}

template <typename T>
typename graph<T>::const_reverse_edge_iterator graph<T>::credgesBegin() const
{
    return redgesBegin();
}

template <typename T>
typename graph<T>::const_reverse_edge_iterator graph<T>::credgesEnd() const
{
    return redgesEnd();
}

template <typename T>
typename graph<T>::incident_edge_iterator graph<T>::incidentEdgesBegin(const vertex &vertex)
{
    auto it = _graph.find(vertex);
    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot get incident edges: vertex does not exist");
    }

    return incident_edge_iterator(vertex, &(it->second), it->second.begin());
}

template <typename T>
typename graph<T>::incident_edge_iterator graph<T>::incidentEdgesEnd(const vertex &vertex)
{
    auto it = _graph.find(vertex);
    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot get incident edges: vertex does not exist");
    }

    return incident_edge_iterator(vertex, &(it->second), it->second.end());
}

template <typename T>
typename graph<T>::const_incident_edge_iterator graph<T>::incidentEdgesBegin(const vertex &vertex) const
{
    auto it = _graph.find(vertex);
    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot get incident edges: vertex does not exist");
    }

    return const_incident_edge_iterator(vertex, &(it->second), it->second.begin());
}

template <typename T>
typename graph<T>::const_incident_edge_iterator graph<T>::incidentEdgesEnd(const vertex &vertex) const
{
    auto it = _graph.find(vertex);
    if (it == _graph.end())
    {
        throw std::out_of_range("Cannot get incident edges: vertex does not exist");
    }

    return const_incident_edge_iterator(vertex, &(it->second), it->second.end());
}

template <typename T>
typename graph<T>::const_incident_edge_iterator graph<T>::cincidentEdgesBegin(const vertex &vertex) const
{
    return incidentEdgesBegin(vertex);
}

template <typename T>
typename graph<T>::const_incident_edge_iterator graph<T>::cincidentEdgesEnd(const vertex &vertex) const
{
    return incidentEdgesEnd(vertex);
}

template <typename T>
typename graph<T>::reverse_incident_edge_iterator graph<T>::rincidentEdgesBegin(const vertex &vertex)
{
    return reverse_incident_edge_iterator(incidentEdgesEnd(vertex));
}

template <typename T>
typename graph<T>::reverse_incident_edge_iterator graph<T>::rincidentEdgesEnd(const vertex &vertex)
{
    return reverse_incident_edge_iterator(incidentEdgesBegin(vertex));
}

template <typename T>
typename graph<T>::const_reverse_incident_edge_iterator graph<T>::rincidentEdgesBegin(const vertex &vertex) const
{
    return const_reverse_incident_edge_iterator(incidentEdgesEnd(vertex));
}

template <typename T>
typename graph<T>::const_reverse_incident_edge_iterator graph<T>::rincidentEdgesEnd(const vertex &vertex) const
{
    return const_reverse_incident_edge_iterator(incidentEdgesBegin(vertex));
}

template <typename T>
typename graph<T>::const_reverse_incident_edge_iterator graph<T>::crincidentEdgesBegin(const vertex &vertex) const
{
    return rincidentEdgesBegin(vertex);
}

template <typename T>
typename graph<T>::const_reverse_incident_edge_iterator graph<T>::crincidentEdgesEnd(const vertex &vertex) const
{
    return rincidentEdgesEnd(vertex);
}