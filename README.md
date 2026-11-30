# Campus Graph Search

Buildings: A B C D E F. Ids: 0 1 2 3 4 5. Walkways: A-B, A-C, B-D, C-E, D-E, E-F. Each walkway is two-way and counts as one step.


## Plan

A walkway pair (u, v) becomes two neighbor entries: append v to u's list and append u to v's list. Insert the walkways in the order above.

The BFS queue holds building ids that have been reached and still need their neighbors expanded. It starts as [A].

Record a parent when a building is first reached: if u is being processed and neighbor v is new, set parent[v] = u before pushing v onto the queue.

A DFS call returns to its caller when every neighbor is already visited. The caller continues at its next neighbor.


## Campus graph

```text
A ----- B ----- D
|               |
C ------------- E ----- F
```


## Prediction

Hand trace from A, using neighbor lists in insertion order: A: B, C; B: A, D; C: A, E; D: B, E; E: C, D, F; F: E.

BFS queue after processing A: `[B, C]`. After B: `[C, D]`. After C: `[D, E]`.

Predicted BFS path from A to F: A-C-E-F.

Predicted DFS order: A, B, D, E, C, F.

The first DFS call that finishes is C. The call that resumes is E.


## Actual results


