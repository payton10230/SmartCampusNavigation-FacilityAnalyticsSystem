SmartCampusNavigation-FacilityAnalyticsSystem

This program reads a list of departments, facilities, buildings, connections to let the user read, search, and organize them through the main menu, also allowing report of given lists.
The program has a custom hash table for managing facilities, a graph for the buildings and connections, and a tree for the department and it's hierarchy.

Module Overview:
Facility.h: the record (ID, name, building, category)
HashTable.h: custom hash table
FacilityManager.h: loads facilities.txt, ID lookup through hash table, name and category search, and category report
CampusGraph.h/.cpp: graph, display methods, BFS reachability, shortest path, and connectivity report
GraphLoader.h/.cpp: loads buildings.txt and connections.txt
GraphAlgorithims.h/.cpp: functions for computing BFS functions over graphs
DepTree.h/.cpp: department tree, including its loader, traversals, search, and statistics
main.cpp: loads the four files in order and runs the menu

HASH FUNCTION:

COLLISION STRATEGY:

GRAPH REPRESENTATION:


Directory:
/data/
    buildings.txt
    connections.txt
    departments.txt
    facilities.txt
/include/
    CampusGraph.h
    DepTree.h
    Facility.h
    FacilityManager.h
    GraphAlgorithims.h
    GraphLoader.h
    HashTable.h
/src/
    CampusGraph.cpp
    DepTree.cpp
    GraphAlgorithims.cpp
    GraphLoader.cpp
    main.cpp
/testdata/
    /empty_dep/
        buildings.txt
        connections.txt
        facilities.txt
    /root-only_dep/
        buildings.txt
        connections.txt
        departments.txt
        facilities.txt
.gitignore
CONTRIBUTIONS.txt
design_document.txt
README.txt
test_results.txt


Build to compile program:
g++ -std=c++11 -Wall -Wextra -Iinclude src/main.cpp src/DepTree.cpp src/CampusGraph.cpp src/GraphLoader.cpp -o campus

Run command:
./campus (default)
./campus testdata/... (using named data directory testdata/)

