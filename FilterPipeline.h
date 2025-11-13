#ifndef FILTERPIPELINE_H
#define FILTEREPIPELINE_H

#include "Filters.h"
#include <string>

class FilterPipeline{
	std::vector<std::unique_ptr<Filters>>filter_stack;
public:
	using FilterCreator = std::function<std::unique_ptr<Filters>()>;
	std::map<std::string, FilterCreator> FilterRegistry = {
		{"blur", [](){ return std::make_unique<Blur>(); }},
		{"g_blur", [](){ return std::make_unique<GaussianBlur>(); }},
		{"m_blur", [](){ return std::make_unique<MedianBlur>(); }},
		{"b_lur", [](){ return std::make_unique<BilateralFilter>(); }},
		{"thresh", [](){ return std::make_unique<global_threshold>(); }},
		{"thresh_inv", [](){ return std::make_unique<global_threshold_inv>(); }},
		{"thresh_trunc", [](){ return std::make_unique<global_threshold_trunc>(); }},
		{"thresh_tozero", [](){ return std::make_unique<global_threshold_tozero>(); }},
		{"thresh_tozero_inv", [](){ return std::make_unique<global_threshold_tozero_inverse>(); }},
		{"adaptive_thresh_mean", [](){ return std::make_unique<adaptive_threshold_mean>(); }},
		{"adaptive_thresh_gaussian", [](){ return std::make_unique<adaptive_threshold_gaussian>(); }},
		{"otsu", [](){ return std::make_unique<otsu_threshold>(); }},
		{"triangle_thresh", [](){ return std::make_unique<triangle_threshold>(); }},
		{"sobel_x", [](){ return std::make_unique<sobel_x>(); }},
		{"sobel_y", [](){ return std::make_unique<sobel_y>(); }},
		{"sobel_xy", [](){ return std::make_unique<sobel_xy>(); }},
		{"canny", [](){ return std::make_unique<canny>(); }},
		{"line_detection", [](){ return std::make_unique<line_detection>(); }},
		{"project3d", [](){ return std::make_unique<project3d>(); }},
		{"FaceLandmarkFilter", [](){ return std::make_unique<FaceLandmarkFilter>(); }}
	};
	void addFilters(std::vector<std::string> config){
		for(const auto& name : config){
			auto it = FilterRegistry.find(name);
			if(it != FilterRegistry.end()){
				filter_stack.push_back(it->second());
			}
		}
	}
	void applyAll(cv::Mat& img){
		for(auto& f : filter_stack){
			f->apply(img);
		}
	}
};

#endif
