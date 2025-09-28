#include "FilePoints.h"

using namespace std;

vector<Point> FilePoints::readFromFile(string filename){
    vector<Point> points;
    ifstream in(filename);
    if (!in.is_open())
        throw runtime_error("Could not open the file.");

    string line;
    while (getline(in, line)) {
        istringstream iss(line);
        vector<double> coords;
        double value;

        while (iss >> value) {
            coords.push_back(value);
        }

        if (!coords.empty())
            points.emplace_back(coords);
        else
            cerr << "Error while reading line: " << line << "\n";
    }

    return points;     
}

void FilePoints::writeToFile(const vector<Cluster> &clusters, string filename){
    ofstream out(filename);
    if (!out.is_open())
        throw std::runtime_error("Could not open the file.");

    for (size_t i = 0; i < clusters.size(); ++i) {
        out << "Cluster " << i + 1 << "\n";
        for (const auto& point : clusters[i].elements) {
            for (size_t j = 0; j < point.coordinates.size(); ++j) {
                out << point.coordinates[j];
                if (j < point.coordinates.size() - 1) {
                    out << ", ";
                }
            }
            out << "\n";
        }
        out << endl;
    }
}
