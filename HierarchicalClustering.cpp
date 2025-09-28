#include "HierarchicalClustering.h"
#include "json.hpp"

#include <iostream>
#include <fstream>

using json = nlohmann::json;

HierarchicalClustering::HierarchicalClustering(): points({}) {}

HierarchicalClustering::HierarchicalClustering(std::vector<Point> &ps): points(ps) {}

void HierarchicalClustering:: initialize_clusters(){
    for(const auto& point: points)
        clusters.push_back(Cluster(point));
}

double HierarchicalClustering::cal_distance(const Point &p1, const Point &p2){
    double sum = 0.0;
    size_t dimensions = p1.coordinates.size();

    for (size_t i = 0; i < dimensions; ++i) {
        sum += pow(p1.coordinates[i] - p2.coordinates[i], 2);
    }

    return sqrt(sum);
}

double HierarchicalClustering::cal_clusterDistance(const Cluster &c1, const Cluster &c2){
    double totalDistance = 0.0;
    int count = 0;

    for (const auto& p1 : c1.elements) {
        for (const auto& p2 : c2.elements) {
            totalDistance += cal_distance(p1,p2);
            count++;
        }
    }

    return totalDistance / count;
}

void HierarchicalClustering::fit(double threshold){
    if(points.size() <= 0){
        std::cerr << "ERROR. There arent any point";
        return;
    }
    
    clusters.clear();
    mergeHistory.clear();
    initialize_clusters();

    while (clusters.size() > 1) {
        double minDistance = std::numeric_limits<double>::max();
        int c1Index = -1;
        int c2Index = -1;

        for (size_t i = 0; i < clusters.size(); ++i) {
            for (size_t j = i + 1; j < clusters.size(); ++j) {
                double distance = cal_clusterDistance(clusters[i],clusters[j]);
                if (distance < minDistance) {
                    minDistance = distance;
                    c1Index = (int)i;
                    c2Index = (int)j;
                }
            }
        }

        // If the minimum distance is less than the threshold, we combine the clusters
        if (minDistance < threshold) {
            for (const auto& point : clusters[(unsigned)c2Index].elements) 
                clusters[(unsigned)c1Index].elements.push_back(point);

            MergeInfo mergeInfo = {c1Index, c2Index, minDistance, clusters};
            mergeHistory.push_back(mergeInfo);
            clusters.erase(clusters.begin() + c2Index);
        } 
        else 
            break; // We stop if the minimum distance is greater than the threshold
    }
}

void HierarchicalClustering::fit(unsigned int cluster_count){
    if(points.size() <= 0){
        std::cerr << "ERROR. There arent any point";
        return;
    }

    clusters.clear();
    mergeHistory.clear();
    initialize_clusters();

    while ((unsigned)clusters.size() != cluster_count) {
        double minDistance = std::numeric_limits<double>::max();
        int c1Index = -1;
        int c2Index = -1;

        for (size_t i = 0; i < clusters.size(); ++i) {
            for (size_t j = i + 1; j < clusters.size(); ++j) {
                double distance = cal_clusterDistance(clusters[i],clusters[j]);
                if (distance < minDistance) {
                    minDistance = distance;
                    c1Index = (int)i;
                    c2Index = (int)j;
                }
            }
        }

        for (const auto& point : clusters[(unsigned)c2Index].elements) 
            clusters[(unsigned)c1Index].elements.push_back(point);

        MergeInfo mergeInfo = {c1Index, c2Index, minDistance, clusters};
        mergeHistory.push_back(mergeInfo);
        clusters.erase(clusters.begin() + c2Index);
    }
}

std::vector<Cluster> HierarchicalClustering::getClusters(){
    return clusters;
}

std::vector<Point> HierarchicalClustering::getPoints(){
    return points;
}

void HierarchicalClustering::setPoints(const std::vector<Point> &ps){
    points = ps;
}

double HierarchicalClustering::ave_clusterDistance(){
    double ave_dist = 0;
    double temp_dist = 0;

    for(const auto &c : clusters){
        temp_dist = 0;
        for(size_t i = 0; i < c.elements.size(); ++i){
            for(size_t j = i+1; j < c.elements.size(); ++j)
                temp_dist += pow(cal_distance(c.elements[i],c.elements[j]),2);
        }
        ave_dist += temp_dist/c.elements.size();
    }

    return ave_dist;
}

void HierarchicalClustering::plotDendrogram(std::string filename) {
    json j;
    for (const auto& merge : mergeHistory) {
        json mergeInfo;
        mergeInfo["cluster1"] = merge.cluster1Index;
        mergeInfo["cluster2"] = merge.cluster2Index;
        mergeInfo["distance"] = merge.distance;

        json currentClusters;
        for (const auto& cluster : merge.currentClusters) {
            json clusterJson;
            for (const auto& point : cluster.elements) {
                clusterJson.push_back(point.coordinates);
            }
            currentClusters.push_back(clusterJson);
        }
        mergeInfo["currentClusters"] = currentClusters;

        j.push_back(mergeInfo);
    }

    std::ofstream out(filename);
    out << j.dump(4); 
    out.close();
}

