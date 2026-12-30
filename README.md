# Campus Network Shortest Path Finder Using BFS

A C implementation of Breadth-First Search (BFS) on an adjacency-list graph to find the shortest path (minimum hops) between buildings in the Sir MVIT campus network.

**Course:** Data Structures & Applications (II Year B.E. - CSE)  
**Institution:** Sir M. Visvesvaraya Institute of Technology, Bengaluru

## Files

- `campus_bfs.c` — Menu-driven C program implementing the campus graph, queue, and BFS shortest-path queries.
- `Shortest_Path_Campus_Network_BFS_Report.docx` — Assignment report documenting the design, algorithm, and results.

## Features

- Represents 9 campus locations and 13 undirected walkways using adjacency lists:
  - Main Gate, Admin Block, CSE Block, Mechanical Block, Central Library, Canteen, Auditorium, Sports Ground, Hostel Block
- Menu options:
  1. Display Campus Map & Direct Walkways
  2. Find Shortest Path Between Two Buildings
  3. Show Shortest Distances from a Building
  4. Exit

## How to Compile & Run

```bash
gcc campus_bfs.c -o campus_bfs
./campus_bfs
```

On Windows (PowerShell/CMD):

```bash
gcc campus_bfs.c -o campus_bfs.exe
.\campus_bfs.exe
```
