# Route network demonstration
1. Launch `./rats`, select dashboard 14, then 11, then submenu 9 (import).
2. Select 4 to display the adjacency list.
3. Select 1, enter Mumbai. Select 2, enter Mumbai and Jaipur.
4. Select 7, enter Mumbai and Kota. Expected path: Mumbai -> Jaipur -> Kota.
5. Select 5, enter Jaipur and Mumbai. Both directions are blocked.
6. Select 7, enter Mumbai and Kota. Expected: No open path found.
7. Select 6, enter Mumbai and Jaipur. Select 8, enter Mumbai to show DFS.
8. Select 3, enter Mumbai and Jaipur. Select 4 to verify both edges removed.
9. Select 0 to return; select 12 to compare scheduling policies.

BFS uses a FIFO queue and parent array to reconstruct the shortest path by number
of edges. DFS uses recursion and a visited array to avoid cycles. Both skip blocked
edges. The scheduler validates the direct route against this graph. Block an imported train route and return to the dashboard to replay any existing schedule; affected trains receive no booking.
