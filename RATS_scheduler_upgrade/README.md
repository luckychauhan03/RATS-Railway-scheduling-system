# RATS — Railway Automated Traffic & Scheduling System

Educational C11 discrete-event station simulator. Ten platforms, 50 trains, five-minute clearance after every departure. Not a real railway signalling or safety system.

## Build and run (WSL)
Extract the ZIP, open a WSL terminal in the RATS_scheduler_upgrade directory and run:

```
make clean
make
make test
./rats
```

If GCC or make is missing on Ubuntu: `sudo apt update && sudo apt install build-essential`.

## Menu and demonstration
14 adds 15 sample trains; then select 11, 9 (import routes), 0 (back); 2 displays records; 3 runs FCFS; 4 runs priority; 12 compares independent runs; 5 applies an additional delay (try train 1015, 60 minutes) and automatically reruns the last policy; 8 displays booking history; 10 searches by ID; 11 displays the route graph and traversals (enter Jaipur); 6 saves; 9 exits. Restart and choose 7 to load. Option 15 removes a train. Option 13 displays latest statistics.

## Design
- Platform array and interval bookings: half-open intervals [arrival, departure + 5).
- Doubly linked list: owns train records; 101-slot open-addressed hash index supports ID lookup, rebuilt after deletion.
- Circular FIFO queues: FCFS for ordinary and emergency trains separately. Emergency queue takes precedence. Simultaneous arrivals are ordered by ID.
- Max-heap priority queue: priority 4 > 3 > 2 > 1, then earlier arrival, then lower ID.
- Min-heap event queue: next arrival, departure or clearance release. All events at one time are processed before allocation.
- Adjacency-list graph: undirected links between origin and destination from train records; BFS uses a queue, DFS uses recursion.
- Delay: external delay shifts requested arrival; platform waiting shifts actual arrival and departure together. Dwell duration is preserved. Delay changes trigger complete timetable replay, not live interruption of already occupied platforms.
- Emergency priority is non-preemptive: it cannot displace an occupying train. Both policies enforce emergency priority among waiting trains. FCFS is therefore an emergency-aware FCFS baseline, not pure FCFS.
- Analytics: completed trains, mean/max queue wait, total arrival delay (external + queue), mean emergency wait, occupancy utilization (dwell only divided by ten times elapsed simulation minutes through final clearance), blocked scheduling attempts (not actual collisions), changed platform assignments relative to preceding run.
- File: data/trains.txt, pipe-separated ID, name, origin, destination, planned arrival/departure in minutes, priority, external delay. Older seven-field files can be loaded. Loading merges unique IDs, and a new simulation regenerates computed fields. Graph station names are case-insensitive. Overnight departures supported; day offsets displayed.
- Each simulation begins from original timetable plus external delays. No real-time clock or live network control. Direct route availability is enforced before train admission; track capacity and path optimization are not modeled.

## Tests
`make test` runs assertions for collision-free booking history, five-minute clearance, FCFS/priority ordering, emergency handling, hash collisions and deletion, delay replay, file round-trip, duplicate load, 50-train capacity, overnight operations and empty simulation. A CLI demo and an AddressSanitizer/UndefinedBehaviorSanitizer run were also performed in the development Linux environment. Verify again on your own WSL installation.

## Interactive route network upgrade
Dashboard option 11 opens a session-wide editable undirected adjacency-list graph.
The graph starts empty. Use option 9 in the route submenu to import links from
existing train records (after dashboard option 14 for demo trains), or add stations
and routes manually. Import is explicit: it preserves existing blocked links but
can restore removed links that still occur in train records.

Station names are case-insensitive, trimmed, and internal spaces are collapsed;
1–31 characters after normalization, using ASCII letters/digits, spaces, hyphens,
apostrophes and dots, with at least one alphanumeric character. Maximum 200 stations.
Routes use dynamically allocated linked adjacency nodes, one in each direction.
Blocking affects both directions without deleting the edge. BFS returns a minimum-hop
open path, DFS traverses the reachable open component. Both take O(V+E) time.
Network edits last until program exit; train save/load does not persist the network.
Route closures affect network searches and train scheduling, including delay replay.
Run `make test` for the scheduling regression tests and route-specific assertions.

## Scheduler route validation
The scheduler borrows the current graph read-only. Before inserting arrival events, it verifies that both directions of each train's direct origin/destination edge exist and are open. Missing, invalid, or blocked routes reject the train for that replay, with CANCELLED status, unset actual times and no platform booking. The record remains in the database and may be scheduled again after the route is opened. Emergency trains obey the same check. BFS alternative paths do not authorize a different itinerary. Both policies and comparison use the same graph. Route rejection counts are separate from platform congestion metrics. If a current schedule exists, editing the graph in menu 11 automatically replays it when returning to the dashboard. Delay inputs are retained even when a route is blocked; rescheduling still rejects the train until the route becomes open.

Import train routes explicitly after adding/loading records if desired. Import preserves blocked edges but can recreate deleted links; it is an intentional network editing action, not an automatic scheduler fallback. The network is session-only.

`make test` also runs `tests/test_route_scheduler` for both policies, missing/invalid/blocked routes, emergency rejection, delay replay, route reopening and deletion, null graph, alternate BFS paths, and blocked-edge import preservation.
