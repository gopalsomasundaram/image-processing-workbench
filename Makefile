OPENCV_FLAGS := $(shell pkg-config --cflags --libs opencv4)
CC := g++
TARGET := app
$(TARGET) : main.cpp Image.h Filters.h FilterPipeline.h
	$(CC) main.cpp -o $(TARGET) $(OPENCV_FLAGS) -ldlib -llapack -lblas -lcblas 


clean:
	rm -f $(TARGET)
