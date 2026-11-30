#ifndef GRAPHALGORITHMS_H
#define GRAPHALGORITHMS_H

#include <string>
#include "CampusGraph.h"

// prints every building reachable from startName in BFS order with distance, then "Reachable: X of Y buildings". Unknown start prints an error.
void bfsReachable(const CampusGraph& g, const std::string& startName);

// prints a fewest connections path from startName to destName, one building per line, then the connection count.
// Handles unknown buildings, same start and destination (0 connections), and no path.
void shortestPath(const CampusGraph& g, const std::string& startName, const std::string& destName);

// prints total buildings, total connections, every building tied for
// highest degree, isolated buildings (or None), and connected component count.
void connectivityReport(const CampusGraph& g);

#endif
