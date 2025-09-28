#pragma once

#include <vector>

struct MergeInfo {
    int cluster1Index;
    int cluster2Index;
    double distance;
    std::vector<Cluster> currentClusters;
};