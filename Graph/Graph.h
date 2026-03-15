#ifndef GRAPH_H
#define GRAPH_H
#include <iostream>
#include <unordered_set>
#include <unordered_map>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

template <typename T>
class Node {
public:
    T data;
    enum Color { WHITE, GRAY, BLACK };
    Color colour;
    int distance;
    Node<T>* parent;

    Node(T n) : data(n), colour(WHITE), distance(INT_MAX), parent(nullptr) {}
    Node() : data(),colour(WHITE), distance(INT_MAX), parent(nullptr) {}
};
template <typename T, typename L>
class Edge {
public:
    T source;
    T destination;
    L label;
    Edge(T s, T d, L l) : source(s), destination(d), label(l) {}

    bool operator==(const Edge& other) const {
    	return source == other.source && destination == other.destination && label == other.label;
    }
    T getDestination() const {
  		return destination;
	}
};
template <typename T, typename L>
class Graph {
public:
    std::unordered_map<T, Node<T>> allNodes;
    std::unordered_map<T, std::unordered_set<Edge<T, L>>> inEdges;
    std::unordered_map<T, std::unordered_set<Edge<T, L>>> outEdges;

    Node<T>* getNode(const T& data);
    bool addNode(const T& v);
    bool addEdge(const T& source, const T& dest, const L& label);
    std::unordered_set<T> getAllNodes() const;
    std::vector<T> getNextNodes(const T& nodeValue) const;
    std::vector<T> bfs(const T& start);
    void bfs_Print(const T& start);
    void dfs();
    void clean_dfs();
    void dfs_visit(const T& start);
    bool findPath(const T& current, const T& dest,  std::vector<T>& path);
    std::vector<T> findPath(const T& source, const T& dest);
    std::vector<T> dijkstra(const T& start);
    std::unordered_map<T, std::unordered_set<Edge<T, L>>> Floyd_Warshall_init();
    std::unordered_map<T, std::unordered_set<Edge<T, L>>> Floyd_Warshall();
};
template <typename T, typename L>
struct std::hash<Edge<T, L>> {
		size_t operator()(const Edge<T, L>& e) const {
    	size_t h1 = hash<T>()(e.source);
    	size_t h2 = hash<T>()(e.destination);
    	size_t h3 = hash<L>()(e.label);
    	return h1 ^ (h2 << 1) ^ (h3 << 2);
    }
};
template <typename T, typename L>
Node<T>* Graph<T, L>::getNode(const T& data) {
  return allNodes[data];
  }

template <typename T, typename L>
bool Graph<T, L>::addNode(const T& v) {
  if(allNodes.find(v) == allNodes.end()) {
    allNodes[v] = Node<T>(v);
    outEdges[v] = std::unordered_set<Edge<T, L>>();
    inEdges[v] = std::unordered_set<Edge<T, L>>();
    return true;
    }
    return false;
}

template <typename T, typename L>
bool Graph<T, L>::addEdge(const T& source, const T& dest, const L& label) {
  if (allNodes.find(source) != allNodes.end() && allNodes.find(dest) != allNodes.end()) {
      Edge<T, L> edge(source, dest, label);
      outEdges[source].insert(edge);
      inEdges[dest].insert(edge);
    return true;
  }
  return false;
}
template <typename T, typename L>
std::vector<T> Graph<T, L>::getNextNodes(const T& nodeValue) const {
  std::vector<T> nextNodes;
  auto it = outEdges.find(nodeValue);
  if(it != outEdges.end()) {
    for(auto& edge : it->second) {
      nextNodes.push_back(edge.getDestination());
    }
  }
  return nextNodes;
  }
template <typename T, typename L>
std::unordered_set<T> Graph<T, L>::getAllNodes() const {
  std::unordered_set<T> ret_nodes;
  for (const auto& pair : allNodes) {
    ret_nodes.insert(pair.first);
  }
  return ret_nodes;
}
template <typename T, typename L>
std::vector<T> Graph<T, L>::bfs(const T& start) {
  std::vector<int> visited;
  std::queue<T> q;
  std::vector<T> ret;
  q.push(start);
  visited.push_back(start);
  while(!q.empty()) {
    T current = q.front();
    q.pop();
    ret.push_back(current);

    for(auto& nextNode : getNextNodes(current)) {
      if(std::find(visited.begin(), visited.end(), nextNode) == visited.end()) {
        visited.push_back(nextNode);
        q.push(nextNode);
      }
    }
  }
  return ret;
  }
template <typename T, typename L>
void Graph<T, L>::clean_dfs() {
  for(auto& it : allNodes) {
    it.second.color = Node<T>::WHITE;
  }
}
template <typename T, typename L>
void Graph<T, L>::bfs_Print(const T& start) {
  std::vector<T> ret = bfs(start);
  for (auto it : ret) {
   std::cout << it << ' ';
  }
  std::cout << std::endl;
 }

 template <typename T, typename L>
 void Graph<T, L>::dfs() {
    for (const auto& it : allNodes) {
        if (it.second.colour == Node<T>::WHITE) {
            dfs_visit(it.first);
        }
    }
}
template <typename T, typename L>
void Graph<T, L>::dfs_visit(const T& start) {
    allNodes[start].colour = Node<T>::GRAY;
    for (const auto& it : getNextNodes(start)) {
        if (allNodes[it].colour == Node<T>::WHITE) {
            dfs_visit(it);
        }
    }
    allNodes[start].colour = Node<T>::BLACK;
}
template <typename T, typename L>
bool Graph<T, L>::findPath(const T& current, const T& dest, std::vector<T>& path) {
  allNodes[current].colour = Node<T>::GRAY;
  if(current == dest) {
    path.push_back(current);
    return true;
  }
  for(auto& it : getNextNodes(current)) {
    if(allNodes[it].colour == Node<T>::WHITE) {
      if(findPath(it, dest, path)) {
        path.push_back(it);
        return true;
      }
    }
  }
  allNodes[current].colour = Node<T>::BLACK;
  return false;
}
template <typename T, typename L>
std::vector<T> Graph<T, L>::findPath(const T& source, const T& dest) {
  std::vector<T> path;
  clean_dfs();
  if (findPath(source, dest, path)) {
    std::reverse(path.begin(), path.end());
  }
  return path;
}
Graph<int, int> Graph_presentation(std::vector<std::vector<int>> graph) {
  Graph<int, int> retGraph;
  for (int i = 0; i < graph.size(); ++i) {
    retGraph.addNode(i);
  }
  for(int i = 0; i < graph.size(); i++) {
    for(int j = 0; j < graph[i].size(); j++) {
      if(graph[i][j] == 1) {
        retGraph.addEdge(i, j, graph[i][j]);
      }
    }
  }
  return retGraph;
  }
template <typename T, typename L>
std::vector<T> Graph<T, L>::dijkstra(const T& start) {
    for (auto& it : allNodes) {
        it.second.parent = nullptr;
        it.second.distance = INT_MAX;
    }

    allNodes[start].distance = 0;
    std::priority_queue<std::pair<int, T>, std::vector<std::pair<int, T>>, std::greater<>> pq;
    pq.push({0, start});

    std::unordered_set<T> visited;

    while (!pq.empty()) {
        T curr = pq.top().second;
        pq.pop();

        if (visited.count(curr)) continue;
        visited.insert(curr);

        for (const auto& edge : outEdges[curr]) {
            T neighbour = edge.getDestination();
            int weight = edge.label;
            int newDist = allNodes[curr].distance + weight;

            if (newDist < allNodes[neighbour].distance) {
                allNodes[neighbour].distance = newDist;
                allNodes[neighbour].parent = &allNodes[curr];
                pq.push({newDist, neighbour});
            }
        }
    }

    std::vector<T> discovered;
    for (const T& node : visited) {
        discovered.push_back(node);
    }

    return discovered;
}

template <typename T, typename L>
std::unordered_map<T, std::unordered_set<Edge<T, L>>> Graph<T, L>::Floyd_Warshall_init() {
  std::unordered_map<T, std::unordered_set<Edge<T, L>>> ret;
  for (auto& i : allNodes) {
    for(auto& j : allNodes) {
      if(i.first == j.first) {
        ret[i.first][j.first] = 0;
      }
      ret[i.first][j.first] == INT_MAX;
    }
  }
}
template <typename T, typename L>
std::unordered_map<T, std::unordered_set<Edge<T, L>>> Graph<T, L>::Floyd_Warshall() {
    auto dist = Floyd_Warshall_init();

    for (const auto& k : allNodes) {
        for (const auto& i : allNodes) {
            for (const auto& j : allNodes) {
                if (dist[i.first][k.first] != INT_MAX &&
                    dist[k.first][j.first] != INT_MAX &&
                    dist[i.first][j.first] > dist[i.first][k.first] + dist[k.first][j.first]) {

                    dist[i.first][j.first] = dist[i.first][k.first] + dist[k.first][j.first];
                }
            }
        }
    }

    return dist;
}



#endif // GRAPH_H




