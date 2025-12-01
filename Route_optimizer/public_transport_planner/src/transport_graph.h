#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <limits>
#include <iostream>
#include <algorithm>
#include <cctype>

// Helper function to convert string to lowercase while preserving spaces
std::string normalizeStationName(const std::string& name) {
    std::string result = name;
    // Convert to lowercase
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

class TransportGraph {
public:
    struct Edge {
        std::string to;
        double time;    // in minutes
        double cost;    // in currency units
        std::string transportType; // bus, train, metro, etc.
    };

    // Add a new station
    void addStation(const std::string& station) {
        std::string normalized = normalizeStationName(station);
        stations.insert(normalized);
        std::cout << "Registered station: '" << station << "' as '" << normalized << "'\n";
    }

    // Add a new route between stations
    void addRoute(const std::string& from, const std::string& to, 
                 double time, double cost, const std::string& transportType) {
        std::string normFrom = normalizeStationName(from);
        std::string normTo = normalizeStationName(to);
        
        // Add normalized stations if they don't exist
        if (stations.find(normFrom) == stations.end()) {
            stations.insert(normFrom);
        }
        if (stations.find(normTo) == stations.end()) {
            stations.insert(normTo);
        }
        
        edges[normFrom].push_back({normTo, time, cost, transportType});
        edges[normTo].push_back({normFrom, time, cost, transportType}); // Assuming bidirectional routes
    }

    // Find optimal route using Dijkstra's algorithm
    std::vector<Edge> findOptimalRoute(const std::string& start, const std::string& end, 
                                       double timeWeight, double costWeight) {
        std::string normStart = normalizeStationName(start);
        std::string normEnd = normalizeStationName(end);
        
        std::cout << "Normalized start: '" << start << "' -> '" << normStart << "'\n";
        std::cout << "Normalized end: '" << end << "' -> '" << normEnd << "'\n";
        
        if (stations.find(normStart) == stations.end()) {
            std::cout << "Error: Start station '" << start << "' not found in graph\n";
            return {};
        }
        if (stations.find(normEnd) == stations.end()) {
            std::cout << "Error: End station '" << end << "' not found in graph\n";
            return {};
        }
        std::unordered_map<std::string, double> distances;
        std::unordered_map<std::string, std::vector<Edge>> paths;
        std::priority_queue<std::pair<double, std::string>, 
                          std::vector<std::pair<double, std::string>>, 
                          std::greater<std::pair<double, std::string>>> pq;

        // Debug output
        std::cout << "Finding route from " << start << " to " << end << "\n";
        std::cout << "Registered stations: ";
        for (const auto& station : stations) {
            std::cout << station << " ";
        }
        std::cout << "\n";

        // Initialize distances
        for (const auto& station : stations) {
            distances[station] = std::numeric_limits<double>::max();
        }
        distances[start] = 0;

        pq.push({0, start});

        while (!pq.empty()) {
            std::pair<double, std::string> top = pq.top();
            pq.pop();
            double currentDist = top.first;
            std::string currentStation = top.second;

            std::cout << "Current station: " << currentStation << ", Distance: " << currentDist << "\n";

            if (currentStation == end) {
                std::cout << "Found destination!\n";
                break;
            }

            for (const auto& edge : edges[currentStation]) {
                double newDist = currentDist + 
                               (edge.time * timeWeight + edge.cost * costWeight);

                if (newDist < distances[edge.to]) {
                    distances[edge.to] = newDist;
                    paths[edge.to] = paths[currentStation];
                    paths[edge.to].push_back(edge);
                    pq.push(std::make_pair(newDist, edge.to));
                    std::cout << "Added edge from " << currentStation << " to " << edge.to << " with distance " << newDist << "\n";
                }
            }
        }

        // Debug output for final path
        if (paths.find(end) != paths.end()) {
            std::cout << "Final path found:\n";
            for (const auto& edge : paths[end]) {
                std::cout << "From " << edge.to << ", Time: " << edge.time << ", Cost: " << edge.cost << ", Transport: " << edge.transportType << "\n";
            }
        } else {
            std::cout << "No path found between " << start << " and " << end << "\n";
        }

        return paths[end];
    }

public:
    const std::unordered_set<std::string>& getStations() const {
        return stations;
    }

private:
    std::unordered_set<std::string> stations;
    std::unordered_map<std::string, std::vector<Edge>> edges;
};
