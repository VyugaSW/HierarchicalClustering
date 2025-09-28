#pragma once

#include <vector>

#include "Point.h"

struct Cluster{
    std::vector<Point> elements;
     
    Cluster(const Point &intial_point);
};