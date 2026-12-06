#include <cstdint>
#include <iostream>
#include <vector>

#include "velographx/algorithms.hpp"
#include "velographx/csr_graph.hpp"
#include "velographx/incremental/bfs.hpp"
#include "velographx/storage/dynamic_graph.hpp"

int main() {
  using namespace velographx;

  constexpr VertexId source = 0;

  // Initial directed graph.
  DynamicGraph graph(6, true);
  graph.bulk_load_edges({
      {0, 1}, {1, 2}, {2, 3}, {3, 4}, {0, 5}
  });

  IncrementalBFS incremental_bfs(graph, source, 0.75);

  // Initially, the shortest path to vertex 3 has length 3.
  if (incremental_bfs.distances()[3] != 3) {
    std::cerr << "Unexpected initial BFS distance\n";
    return 1;
  }

  // Remove one edge and insert an alternative route.
  UpdateBatch updates;
  updates.remove(1, 2);
  updates.add(5, 3);
  incremental_bfs.apply(updates);

  // Build an independent reference graph representing the updated state.
  CsrGraph reference_graph(
      std::vector<CsrGraph::Edge>{
          {0, 1}, {2, 3}, {3, 4}, {0, 5}, {5, 3}
      },
      true);

  const auto expected = bfs_distances(reference_graph, source);
  const auto& actual = incremental_bfs.distances();

  // Ensure the update really changed a shortest-path distance.
  if (actual[3] != 2 || actual[4] != 3) {
    std::cerr << "Expected updated distances: vertex 3 = 2, vertex 4 = 3\n";
    return 1;
  }

  // Compare every distance, including unreachable vertices.
  if (actual != expected) {
    std::cerr << "Incremental BFS does not match fresh BFS\n";
    return 1;
  }

  std::cout << "Incremental BFS matches fresh BFS after mixed updates\n";
  return 0;
}
