#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include "transport_graph.h"



bool loadTransportData(TransportGraph& graph, const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening transport data file: " << filename << "\n";
        return false;
    }

    std::string line;
    std::getline(file, line); // Skip header
    
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        
        // Debug output
        std::cout << "Processing line: '" << line << "'\n";
        
        std::string from, to, transportType;
        double time, cost;
        
        // Read first two strings
        if (!std::getline(ss, from, ',') || !std::getline(ss, to, ',')) {
            std::cerr << "Error reading station names in line: '" << line << "'\n";
            continue;
        }
        
        // Read numbers
        if (!(ss >> time)) {
            std::cerr << "Error reading time in line: '" << line << "'\n";
            continue;
        }
        ss.ignore(); // Skip comma
        
        if (!(ss >> cost)) {
            std::cerr << "Error reading cost in line: '" << line << "'\n";
            continue;
        }
        ss.ignore(); // Skip comma
        
        // Read transport type
        if (!std::getline(ss, transportType, '\n')) {
            std::cerr << "Error reading transport type in line: '" << line << "'\n";
            continue;
        }
        
        // Debug output
        std::cout << "Found route: " << from << " -> " << to << " (" << time << " min, " << cost << " rupees, " << transportType << ")\n";
        
        // Normalize station names
        from = normalizeStationName(from);
        to = normalizeStationName(to);
        
        // Register stations first
        graph.addStation(from);
        graph.addStation(to);
        
        // Then add the route
        graph.addRoute(from, to, time, cost, transportType);
    }
    
    return true;
}

void printRoute(const std::vector<TransportGraph::Edge>& route) {
    double totalTime = 0;
    double totalCost = 0;
    int transfers = route.size() - 1;

    std::cout << "\nOptimal Route:\n";
    std::cout << "----------------\n";

    for (const auto& edge : route) {
        totalTime += edge.time;
        totalCost += edge.cost;
        std::cout << "From: " << edge.to << "\n";
        std::cout << "Transport: " << edge.transportType << "\n";
        std::cout << "Time: " << std::fixed << std::setprecision(1) 
                  << edge.time << " minutes\n";
        std::cout << "Cost: " << std::fixed << std::setprecision(2)
                  << edge.cost << "\n\n";
    }

    std::cout << "Total Time: " << std::fixed << std::setprecision(1)
              << totalTime << " minutes\n";
    std::cout << "Total Cost: " << std::fixed << std::setprecision(2)
              << totalCost << "\n";
    std::cout << "Number of Transfers: " << transfers << "\n";
}

int main() {
    TransportGraph graph;
    
    // Load transport data
    if (!loadTransportData(graph, "../data/transport_data.csv")) {
        std::cerr << "Failed to load transport data\n";
        return 1;
    }
    
    // Debug: Show all registered stations
    std::cout << "\nRegistered stations in the graph:\n";
    for (const auto& station : graph.getStations()) {
        std::cout << "- " << station << "\n";
    }

    std::string startStation, endStation, buffer;
    double timeWeight, costWeight;

    // Clear any previous input
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // For all inputs, use getline and parse appropriately
    std::cout << "Enter starting station: ";
    std::getline(std::cin, startStation);
    startStation = normalizeStationName(startStation);
    
    std::cout << "Enter destination station: ";
    std::getline(std::cin, endStation);
    endStation = normalizeStationName(endStation);
    
    std::cout << "\nEnter weights for optimization (0-1):\n";
    std::cout << "Time importance (0-1): ";
    std::getline(std::cin, buffer);
    try {
        timeWeight = std::stod(buffer);
    } catch (const std::exception& e) {
        std::cerr << "Error: Invalid time weight input. Please enter a number between 0 and 1.\n";
        return 1;
    }

    std::cout << "Cost importance (0-1): ";
    std::getline(std::cin, buffer);
    try {
        costWeight = std::stod(buffer);
    } catch (const std::exception& e) {
        std::cerr << "Error: Invalid cost weight input. Please enter a number between 0 and 1.\n";
        return 1;
    }

    // Normalize weights
    double totalWeight = timeWeight + costWeight;
    timeWeight /= totalWeight;
    costWeight /= totalWeight;

    // Find optimal route
    auto route = graph.findOptimalRoute(startStation, endStation, timeWeight, costWeight);
    
    if (!route.empty()) {
        printRoute(route);
    } else {
        std::cout << "No route found between " << startStation << " and " << endStation << "\n";
    }

    return 0;
}

