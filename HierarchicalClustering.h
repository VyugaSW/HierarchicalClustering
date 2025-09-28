#pragma once

#include <iostream>
#include <vector>
#include <cmath>
#include <limits>

#include "Point.h"
#include "Cluster.h"
#include "MergeInfo.h"

class HierarchicalClustering{
    private:
        std::vector<Cluster> clusters;
        std::vector<Point> points;
        std::vector<MergeInfo> mergeHistory;

        // Creating clusters
        void initialize_clusters();
        
        // The specified metric (Euclidean distance in this case)
        double cal_distance(const Point &p1, const Point &p2);

        // Calculating the average distance between clusters
        double cal_clusterDistance(const Cluster& c1, const Cluster &c2);

    public:

        HierarchicalClustering();

        HierarchicalClustering(std::vector<Point> &points);

        // Clustering
        void fit(double threshold);

        void fit(unsigned int cluster_count);

        std::vector<Cluster> getClusters();

        std::vector<Point> getPoints();

        void setPoints(const std::vector<Point> &ps);

        double ave_clusterDistance();

        // Save merge history
        void plotDendrogram(std::string filename);
};