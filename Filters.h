#ifndef FILTERS_H
#define FILTERS_H

#include <opencv2/opencv.hpp>
#include <vector>
#include "Image.h"
#include <dlib/opencv.h>
#include <dlib/image_processing.h>
#include <dlib/image_processing/frontal_face_detector.h>

class Filters{
public:
	virtual void apply(cv::Mat &img) = 0;
	virtual ~Filters() {}
};

class Blur : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::blur(img,img,cv::Size(5,5));
	}
};
class GaussianBlur : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::GaussianBlur(img,img,cv::Size(5,5),0);
	}
};
class MedianBlur : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::medianBlur(img,img,5);
	}
};
class BilateralFilter : public Filters{
	void apply(cv::Mat &img) override{
		cv::bilateralFilter(img, img, 9, 75 ,75);
	}
};


//THRESHOLDING 
const int DEFAULT_VAL = 128;

class global_threshold : public Filters{
public:
	void apply(cv::Mat &img)override{
		cv::threshold(img,img,DEFAULT_VAL,255,cv::THRESH_BINARY);
	}
};
class global_threshold_inv : public Filters{
public:
	void apply(cv::Mat &img )override{
		cv::threshold(img,img,DEFAULT_VAL,255,cv::THRESH_BINARY_INV);
	}
};
class global_threshold_trunc : public Filters{
public:
	void apply(cv::Mat &img ) override{
		cv::threshold(img,img,DEFAULT_VAL,255,cv::THRESH_TRUNC);
	}
};
class global_threshold_tozero : public Filters{
public:
	void apply(cv::Mat &img ) override{
		cv::threshold(img,img,DEFAULT_VAL,255,cv::THRESH_TOZERO);
	}
};
class global_threshold_tozero_inverse : public Filters{
public:
	void apply(cv::Mat &img ) override{
		cv::threshold(img,img,DEFAULT_VAL,255,cv::THRESH_TOZERO_INV);
	}
};
class adaptive_threshold_mean : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::adaptiveThreshold(img,img,255,cv::ADAPTIVE_THRESH_MEAN_C,cv::THRESH_BINARY,7,2);
	}
};

class adaptive_threshold_gaussian : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::adaptiveThreshold(img,img,255,cv::ADAPTIVE_THRESH_GAUSSIAN_C,cv::THRESH_BINARY,7,2);
	}
};
class otsu_threshold : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::threshold(img,img,DEFAULT_VAL,255,cv::THRESH_OTSU);
	}
};

class triangle_threshold : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::threshold(img,img,DEFAULT_VAL,255,cv::THRESH_TRIANGLE);
	}
};
class sobel_x : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::Sobel(img,img,CV_8U,1,0,5);
	}
};
class sobel_y : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::Sobel(img,img,CV_8U,0,1,5);
	}
};
class sobel_xy : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::Sobel(img,img,CV_8U,1,1,5);
	}
};
class canny : public Filters{
public:
	void apply(cv::Mat &img) override{
		cv::Canny(img,img,100,200,3,false);
	}
};
class line_detection : public Filters{
public:
	void apply(cv::Mat &img) override{
		
        cv::Mat edges;
        // Use Canny edge detector
        // thresholds 50 and 150 are common defaults.
        cv::Canny(img, edges, 50, 150, 3);

        // This vector will store the detected line segments [x1, y1, x2, y2]
        std::vector<cv::Vec4i> lines;

        // 2. Apply Probabilistic Hough Line Transform
        /**
         * @param edges The input 8-bit single-channel binary edge map.
         * @param lines The output vector of found line segments.
         * @param rho Distance resolution of the accumulator in pixels (1 is standard).
         * @param theta Angle resolution of the accumulator in radians (1 degree is standard).
         * @param threshold Accumulator threshold. Only lines with more votes are returned.
         * @param minLineLength Minimum line length. Shorter lines are rejected.
         * @param maxLineGap Maximum allowed gap between line segments to link them.
         */
        cv::HoughLinesP(edges, lines, 1, CV_PI / 180, 20, 5, 5);

        // 3. Convert to BGR for Color Drawing
        if (img.channels() == 1) {
            cv::cvtColor(img, img, cv::COLOR_GRAY2BGR);
        }

        // 4. Draw Detected Lines
        for (size_t i = 0; i < lines.size(); i++) {
            cv::Vec4i l = lines[i];
            cv::line(img, cv::Point(l[0], l[1]), cv::Point(l[2], l[3]), cv::Scalar(0, 0, 255), 2, cv::LINE_AA);
        }
	}
};
class project3d : public Filters{
	void apply(cv::Mat &img) override {
		
        if (img.empty()) return;

        cv::Mat gray;

        // Convert only if needed
        if (img.channels() == 3)
            cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
        else
            gray = img.clone();

        gray.convertTo(gray, CV_32F);

        int rows = gray.rows;
        int cols = gray.cols;

        float heightScale = 0.5f;   // Height exaggeration

        // Output visualization
        cv::Mat projected = cv::Mat::zeros(rows, cols, CV_32F);

        // Camera / projection
        float f = 200;   // focal length
        float ox = cols / 2.0f;
        float oy = rows / 2.0f;

        for(int y = 0; y < rows; y++)
        {
            for(int x = 0; x < cols; x++)
            {
                float z = gray.at<float>(y, x) * heightScale;

                // perspective projection
                float xp = (f * (x - ox)) / (f + z) + ox;
                float yp = (f * (y - oy)) / (f + z) + oy;

                int ix = cvRound(xp);
                int iy = cvRound(yp);

                if(ix >= 0 && ix < cols && iy >= 0 && iy < rows)
                {
                    projected.at<float>(iy, ix) = std::max(projected.at<float>(iy, ix), z);
                }
            }
        }

        // Normalize & display
        cv::normalize(projected, projected, 0, 255, cv::NORM_MINMAX);

        projected.convertTo(projected, CV_8U);

        cv::applyColorMap(projected, img, cv::COLORMAP_JET);
	}
};
class FaceLandmarkFilter : public Filters
{
public:
    FaceLandmarkFilter()
    {
        detector = dlib::get_frontal_face_detector();

        try {
            dlib::deserialize("shape_predictor_68_face_landmarks.dat") >> predictor;
        }
        catch (...) {
            std::cerr << "[ERROR] Unable to load landmark model file: "
                      << "shape_predictor_68_face_landmarks.dat\n";
        }
    }

    void apply(cv::Mat& img) override
    {
        if (img.empty()) return;

        cv::Mat gray;
        if (img.channels() == 3)
            cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
        else
            gray = img.clone();

        dlib::cv_image<unsigned char> dlib_img(gray);

        // Detect faces
        std::vector<dlib::rectangle> faces = detector(dlib_img);
        if (faces.empty()) return;

        // For each detected face
        for (auto &face : faces)
        {
            dlib::full_object_detection shape = predictor(dlib_img, face);

            // Draw ALL 68 landmark points
            for (int i = 0; i < shape.num_parts(); ++i)
            {
                cv::Point p(shape.part(i).x(), shape.part(i).y());
                cv::circle(img, p, 2, cv::Scalar(0, 255, 0), -1);
            }

            // Optional bounding box
            cv::rectangle(
                img,
                cv::Point(face.left(), face.top()),
                cv::Point(face.right(), face.bottom()),
                cv::Scalar(255, 0, 0), 2
            );
        }
    }

private:
    dlib::frontal_face_detector detector;
    dlib::shape_predictor predictor;
};
#endif
