# Campus Graph Search
Dimitri Kalyuzhnyi

Buildings: A B C D E F. Ids: 0 1 2 3 4 5. Walkways: A-B, A-C, B-D, C-E, D-E, E-F. Each walkway is two-way and counts as one step.


## Plan

A walkway pair (u, v) becomes two neighbor entries: append v to u's list and append u to v's list. Insert the walkways in the order above.


## Design

A DFS call returns to its caller when every neighbor is already visited. The caller continues at its next neighbor.


## Campus graph


A ----- B ----- D
|               |
C ------------- E ----- F


The BFS queue holds building ids that have been reached and still need their neighbors expanded. It starts as [A]. Record a parent when a building is first reached: if u is being processed and neighbor v is new, set parent[v] = u before pushing v onto the queue.

## Prediction

Hand trace from A, using neighbor lists in insertion order: A: B, C; B: A, D; C: A, E; D: B, E; E: C, D, F; F: E.

BFS queue after processing A: [B, C]. After B: [C, D]. After C: [D, E].

Predicted BFS path from A to F: A-C-E-F.

Predicted DFS order: A, B, D, E, C, F.

The first DFS call that finishes is C. The call that resumes is E.


## How to Compile

From the repo root:

```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests
```


## How to Run

```
./campus_search
./student_tests
```

Validator (separate from the two programs above):

```
python3 validate.py
```


## Actual results

Neighbors are stored in sorted ID order, so the original campus matches the hand trace above.

**Original campus, A to F**
- Input: 6 vertices, walkways A-B, A-C, B-D, C-E, D-E, E-F. Start A, goal F.
- Expected BFS: A → C → E → F (3 walkways)
- Actual BFS: A → C → E → F (3 walkways)
- Expected DFS: A, B, D, E, C, F
- Actual DFS: A, B, D, E, C, F
- Result: pass

**Close C–E in both directions, A to F**
- Input: same campus but drop C-E. Start A, goal F.
- Expected BFS: A → B → D → E → F (4 walkways)
- Actual BFS: A → B → D → E → F (4 walkways)
- Expected DFS: A, B, D, E, F, C
- Actual DFS: A, B, D, E, F, C
- Result: pass

**Close E–F in the original campus, A to F**
- Input: original walkways without E-F. Start A, goal F.
- Expected BFS: Empty path
- Actual BFS: Empty path
- Expected DFS: A, B, D, E, C
- Actual DFS: A, B, D, E, C
- Result: pass

**Original campus, A to A**
- Input: original campus. Start A, goal A.
- Expected BFS: A (0 walkways)
- Actual BFS: A (0 walkways)
- Expected DFS: A, B, D, E, C, F
- Actual DFS: A, B, D, E, C, F
- Result: pass

**Own check: original campus, F to A**
- Input: original campus. Start F, goal A.
- Expected BFS: F → E → C → A (3 walkways)  ids 5, 4, 2, 0
- Actual BFS: 5, 4, 2, 0
- Result: pass

Student tests: 9/9 pass.

## Assignment 5 Validator

Ran `python3 validate.py` from the repo root (separate from main / student tests).

```
PASS campus adjacency lists
PASS BFS campus path
PASS DFS campus visit order
PASS BFS detour
PASS DFS detour
PASS sort, deduplicate, and retain isolated vertices
PASS unreachable goal
PASS start equals goal
PASS DFS from isolated vertex
PASS changed start and goal
PASS empty graph construction
```

Validator result: pass (all 11 public checks). Those public checks are only part of the rubric.


## Analysis Questions

**Why does C remain ahead of D after BFS processes B? How does this affect the parent of E?**

A already queued C before B runs. B only appends D at the back, so the queue is [C, D]. C is dequeued first and discovers E, so parent[E] = C. D never becomes E’s parent.

**What does the DFS call for C do when it finds both neighbors marked? Which call resumes on the original map?**

C’s neighbors are A and E, both already visited, so that call records C and returns. E is the caller that resumes and then goes to F.

**Give the time and auxiliary space bounds for your BFS and DFS, using V for vertices and E for edges.**

BFS: time O(V + E). Extra space O(V) for visited, parent, the queue, and the path vector.

DFS: time O(V + E). Extra space O(V) for visited, the recursion stack, and the order vector.


## AI use

Cursor helped with tests/student_tests.cpp and with fixing the second loop in the buildGraph function in GraphSearch.cpp.

The first pass of that loop just left neighbors in insertion order. That matched the hand trace, but the spec wants each list sorted with duplicates removed, including reverse repeats of the same walkway. Cursor’s version (sort then unique + erase) is what I kept. I did not keep a “check before you push” version of the same idea; doing it once at the end is simpler and still handles both directions.

Tests: I used Cursor to draft the checks, then cut them down. I rejected copying public_tests.cpp. The file only covers construction, the required campus cases, and one extra input (start at F instead of A). campus neighbors is the check for the sort/dedup choice: A’s list has to be {1, 2} and E’s {2, 3, 5}, not whatever order the edges were typed in.

Reviewing the BFS code, the thing I actually learned is why you mark a vertex when it enters the queue, not when it leaves. If you wait, C and D can both push E, and E’s parent is no longer decided by first discovery. That is the same reason C stays ahead of D and becomes the parent of E on the original map.
