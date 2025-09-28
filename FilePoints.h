#pragma once

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>


#include "Point.h"
#include "Cluster.h"

class FilePoints{
    public:
        // Read a list of points from txt file
        static std::vector<Point> readFromFile(std::string filename);

        // Write to a txt file
        static void writeToFile(const std::vector<Cluster> &clusters, std::string filename);

};