# DSA-Project-2026
# MayDay-404

A console Air Traffic Control game in C++ made for CL2001 Data Structures (Fall 2026). You are the CRO. Survive 30 ticks, 2 actions per turn, and land all planes safely. All data structures are written from scratch (no STL).

## Team
- Saad: Module 1 (Registry + Hash Table), Module 11 (LeaderBoard + files)
- M. Bilal: Module 2 (Queue + Heap), Module 3 (Command History + Undo)
- Qasim: Module 4 (BST), Module 5 (AVL), Module 6 (Airspace Graph)
- Abu Hurraira: Module 7 (BFS/DFS), Module 8 (Dijkstra), Module 9 (MST)
- Module 10 (Game Loop and Menus): all members

## Known Limitations
- Game loop is simplified, not every scenario of the manual is done.
- Flight movement, emergency timers, cyber corridor disabling, missing-flight windows and full undo are not fully connected.
- Small built-in airspace and simple landing flow.
- Leaderboard saves a fixed sample date.
- BST/AVL are not updated when a flight is removed.