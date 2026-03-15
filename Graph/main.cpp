#include <iostream>
#include "Graph.h"

void test3() {
    Graph<char, int> g;

    // Add nodes
    g.addNode('A');
    g.addNode('B');
    g.addNode('C');
    g.addNode('D');
    g.addNode('E');

    // Add directed, weighted edges
    g.addEdge('A', 'B', 1);
    g.addEdge('A', 'C', 4);
    g.addEdge('A', 'D', 3);
    g.addEdge('B', 'E', 1);
    g.addEdge('D', 'E', 1);

    // Run Dijkstra from 'A'
    std::vector<char> discovered = g.dijkstra('A');

    // Print distances from 'A'
    std::cout << "Shortest distances from A:" << std::endl;
    for (char node : {'A', 'B', 'C', 'D', 'E'}) {
        std::cout << "  to " << node << ": " << g.allNodes[node].distance << std::endl;
    }

    // Reconstruct shortest path from A to E
    std::vector<char> pathToE;
    Node<char>* curr = &g.allNodes['E'];
    while (curr != nullptr) {
        pathToE.push_back(curr->data);
        curr = curr->parent;
    }
    std::reverse(pathToE.begin(), pathToE.end());

    // Print path from A to E
    std::cout << "Shortest path from A to E: ";
    for (char node : pathToE) {
        std::cout << node << " ";
    }
    std::cout << std::endl;
}

/*void test2()
{
    Graph<std::string, int> graph;
    graph.addNode("A");
    graph.addNode("B");
    graph.addNode("C");
    graph.addNode("D");
    graph.addNode("E");

    graph.addEdge("A", "B", 1);
    graph.addEdge("A", "C", 1);
    graph.addEdge("A", "D", 1);
    graph.addEdge("A", "E", 1);

    std::cout << "Graph:" << std::endl;
    for (const auto& node : graph.getAllNodes())
    {
        std::cout << "\t" << node << " -> ";
        for (const auto& next : graph.getNextNodes(node))
        {
            std::cout << next << ", ";
        }
        std::cout << "/" << std::endl;
    }
    graph.bfs_Print("B");
}
*/
void test1()
{
    Graph<int, int> graph;

    graph.addNode(1);
    graph.addNode(2);
    graph.addNode(3);
    graph.addNode(4);
    graph.addNode(7);
    graph.addNode(9);
    graph.addNode(11);

    graph.addEdge(1, 2, 1);
    graph.addEdge(1, 3, 1);
    graph.addEdge(2, 3, 1);
    graph.addEdge(2, 11, 1);
    graph.addEdge(3, 4, 1);
    graph.addEdge(4, 7, 1);
    graph.addEdge(7, 9, 1);
    graph.addEdge(9, 11, 1);
    graph.addEdge(11, 1, 1);

    std::cout << "Graph:" << std::endl;
    for (const auto& node : graph.getAllNodes())
    {
        std::cout << "\t" << node << " -> ";
        for (const auto& next : graph.getNextNodes(node))
        {
            std::cout << next << ", ";
        }
        std::cout << "/" << std::endl;
    }
    graph.bfs_Print(1);
}
int main() {
  test1();
  //test2();
  test3();
  return 0;
  }
