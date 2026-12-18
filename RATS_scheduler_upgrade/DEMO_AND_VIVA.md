# RATS — Demonstration, report outline and viva

## Demo sequence
1. `make clean && make && make test`, then `./rats`.
2. Option 14: populate 15 trains; option 11, then 9 to import routes, then 0 to return; option 2: inspect records.
3. Option 3: demonstrate FCFS with emergency override. Ten platforms fill at 08:00; the remaining trains wait until capacity is released.
4. Option 4: priority scheduling. Compare which trains are admitted first when capacity returns.
5. Option 12: compare both algorithms on the same input without changing the current results. Average waiting time can be equal even though different trains benefit.
6. Option 5: ID 1015, delay 60. Explain automatic timetable replay and preserved dwell time.
7. Option 8: show clearance-inclusive, non-overlapping bookings.
8. Option 10: ID 1015; hash lookup.
9. Option 11: display adjacency list (4), BFS (7), DFS (8). Block a train route (5) and return to demonstrate automatic rejection; reopen it (6) and return to restore scheduling.
10. Option 6: save, option 9: exit, restart and option 7: load.

## Report outline
Abstract: RATS models automated train scheduling at a ten-platform railway station using discrete-event simulation and eight required data structures/algorithms. It compares emergency-aware FCFS and non-preemptive priority scheduling, checks platform conflicts, and recalculates schedules after delays.

Objectives: safe interval allocation within the simulated model; efficient lookup and event selection; compare waiting and utilization; persistent timetable inputs.

Architecture: terminal menu -> train database and hash index -> event min-heap -> FCFS queues or priority max-heap -> platform array and booking history -> metrics. The scheduler validates direct graph edges before inserting arrival events; graph traversals inspect open paths. File handling saves timetable inputs.

Method: validate each train’s direct route and insert one arrival event per eligible train. Pop earliest timestamp, process clearance releases, departures and arrivals, then allocate available platforms to waiting trains. Generate departure and clearance events on allocation. Repeat until all trains are processed. Delays update inputs and replay the timetable.

Complexity: hash lookup expected O(1), worst O(n); linked-list insertion O(1) excluding lookup; FIFO operations O(1); heap push/pop O(log n); BFS and DFS O(V+E) after graph construction; interval scan O(n) per platform; bounded simulation uses at most three events per train. Graph construction uses linear station lookup and duplicate-edge scans. Memory O(n+V+E) for active structures, with fixed array capacities in the implementation.

Testing: include output of make test and screenshots of both policy runs, booking history and graph traversals. Limitations: non-preemptive, offline replay, single station, route graph does not model track capacity, educational only.

Conclusion: RATS integrates fundamental data structures to simulate railway station scheduling and compare policy outcomes on identical inputs.

## Viva questions and answers
1. Why a doubly linked list? Dynamic records and bidirectional links allow constant-time unlinking once a record is located.
2. Why a hash table? Expected constant-time ID lookup; collisions use linear probing. Deletion rebuilds the small index to avoid broken probe chains.
3. Why two heaps? The event min-heap chooses earliest time; the priority max-heap chooses highest-ranked waiting train.
4. What is FCFS? First-come-first-served among ordinary trains, with an explicit emergency override.
5. Can an emergency train interrupt an occupying train? No; it must have an open direct route and takes the next available platform ahead of lower priority waiting trains.
6. How do you detect conflicts? Intervals overlap if startA < endB and startB < endA. Clearance is included in the end.
7. Why a separate release event? A platform cannot be reused immediately at departure; it needs five minutes of clearance.
8. How are delays handled? Shift input arrival by external delay and replay the complete schedule while preserving planned dwell time.
9. BFS versus DFS? BFS uses a queue and visits level by level; DFS uses recursion to explore a branch before backtracking.
10. Why might priority and FCFS have equal average waiting? With equal dwell lengths and the same demand, they can redistribute waiting without changing its total.
11. What does utilization mean? Total train dwell minutes divided by ten times the elapsed simulation horizon.
12. Is this real railway control? No. It is a single-station educational simulator, not certified signalling software.
