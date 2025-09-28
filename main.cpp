#include "Point.h"
#include "FilePoints.h"
#include "HierarchicalClustering.h"

using namespace std;

int main(){
    vector<Point> data = FilePoints::readFromFile("./input_output/Synth.txt");

    HierarchicalClustering hc = HierarchicalClustering(data);
    vector<Cluster> clusters;

    hc.fit((unsigned)7);

    FilePoints::writeToFile(hc.getClusters(),"./input_output/result_7_synth.txt");
    
    hc.plotDendrogram("./input_output/dendrogram.json");
}