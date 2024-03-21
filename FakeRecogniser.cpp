#include "opencv2/opencv.hpp"
#include "recogniser.h"
#include "table.h"

Table FakeRecogniser::recognise(Mat* image) {
    int rows = 5;
    int cols = 3;
    std::vector<std::vector<bool>> table = {
        {true, false, false},
        {false, true, false},
        {false, false, true},
        {true, false, false},
        {false, true, false}
    };
    return Table(rows, cols, table);
}