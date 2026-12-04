"""Demonstrate incremental BFS after a dynamic graph update."""

import velographx as vx


graph = vx.Graph(vertices=5, directed=True)
initial_edges = vx.UpdateBatch()
initial_edges.add(0, 1)
initial_edges.add(1, 2)
initial_edges.add(2, 3)
initial_edges.add(3, 4)
graph.apply(initial_edges)

bfs = vx.IncrementalBFS(graph, source=0)
print("before update:", bfs.distances)

update = vx.UpdateBatch()
update.add(0, 3)
# The shortcut lowers the distances to vertices 3 and 4.
bfs.apply(update)
print("after update:", bfs.distances)
