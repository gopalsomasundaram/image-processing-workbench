#ifndef IMAGE_H
#define IMAGE_H

#include <opencv2/opencv.hpp>

class Image{
private:
	cv::Mat img;
public:
	void setImage(const std::string& _path){
		this->img = cv::imread(_path,cv::IMREAD_GRAYSCALE);
		if(img.empty()){
			std::cerr << "Caught exception: " <<std::endl;
		}
	}
	void saveImage(const std::string& name){
		cv::imwrite(name,img);
	}
	cv::Mat& getImage(){
		return img;
	}
};

#endif
