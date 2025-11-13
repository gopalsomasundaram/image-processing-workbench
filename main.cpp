#include <opencv2/opencv.hpp>
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include "Image.h"
#include "Filters.h"
#include "FilterPipeline.h"
#include <nlohmann/json.hpp>
using json = nlohmann::json;

int main(int argc, char* argv[]){
	if(argc < 2){
        std::cerr << "Usage: " << argv[0] << " config.json\n";
        return 1;
    }

    std::string configFile = argv[1];

    // Load JSON
    std::ifstream f(configFile);
    if(!f.is_open()){
        std::cerr << "Could not open config file: " << configFile << "\n";
        return 1;
    }

    json j;
    try {
        j = json::parse(f);
    } catch(std::exception &e){
        std::cerr << "JSON parse error: " << e.what() << "\n";
        return 1;
    }

    // Read image path
    if(!j.contains("image_path")){
        std::cerr << "Missing field: image_path\n";
        return 1;
    }
    std::string imagePath = j["image_path"];

    // Read output path
    std::string outputPath = "output.png";
    if(j.contains("output_path"))
        outputPath = j["output_path"];

    // Read filters
    std::vector<std::string> filters;
    if(j.contains("filters")){
        for(auto &fstr : j["filters"])
            filters.push_back(fstr.get<std::string>());
    }

    Image obj;
    obj.setImage(imagePath);

    FilterPipeline pip;
    pip.addFilters(filters);
    pip.applyAll(obj.getImage());

    obj.saveImage(outputPath);

    cv::waitKey(0);
    cv::destroyAllWindows();
	return 0;
}
