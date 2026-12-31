//this program needs to have a badapple.mp4 file in the same directory so it can convert it into 8x8 binary matrix located in badapple.bin file that it creates
//should work with other files but they have to be named badapple.mp4

#include <iostream>
#include <opencv2/opencv.hpp>
#include <fstream>
#include <stdint.h>
#include <array>

using namespace std;
using namespace cv;

const string VID_PATH = "badapple.mp4";

class Matrix8x8{
    public:
        bool LedMatrix[8][8];

        array<uint8_t, 8> ConvertTo8Bytes(){
            //returns an array of 8 elements with rows converted to 8bit numbers
            array<uint8_t, 8> converted{};
            for(int row = 0; row<8; row++){
                uint8_t convertedRow = 0;
                for(int collumn = 0; collumn<8; collumn++){
                    if (LedMatrix[row][collumn])
                    {
                        convertedRow |= (1 << (7-collumn));
                    }
                }
                converted[row] = convertedRow;
            }
            return converted;
        }

        void printMatrix(){
            for(int row = 0; row<8; row++){
                for(int collumn = 0; collumn<8; collumn++){
                    cout<<LedMatrix[row][collumn];
                }
                cout<<endl;
            }
        }
};

bool returnClass(Mat normalres, int currentSegmentCollumn, int currentSegmentRow ){
    //this function takes a matrix of pixels in greyscale from a frame and counts how many there are brighter and darker pixels
    //after that it returns 1 if more whites bc 1 is LED on or 0 if black
    
    //currentSegmentCollumn is which collumn on the matrix we are working now so it will take this segment of 60x45 pixels from the frame and return correct class
    //same applies with currentSegmentRow

    //calculates width and height of 1 img segment
    int width = normalres.cols/8; 
    int height = normalres.rows/8;

    int whiteVote = 0;
    int blacVote = 0;


    for(int collumn = 0 + currentSegmentCollumn*width; collumn < width + currentSegmentCollumn*width; collumn++){
        for(int row = 0 + currentSegmentRow*height; row < height + currentSegmentRow*height; row++){

            //test values for 127, 80, 160, 190
            if (normalres.at<uchar>(row, collumn)>80)
            {
                whiteVote++;
            }else{
                blacVote++;
            }
        }
    }

    //you can modify how much more each side must have votes for better effect, i leave it deafult
    if (whiteVote>blacVote)
    {
        return 1;
    }else{
        return 0;
    }
}

Matrix8x8 lowerRes(Mat normalRes){
    //returns Matrix8x8 class object with lowered resolution of the frame provided

    Matrix8x8 matrix;
    
    //a lot of 'matrix' in 3 lines
    for(int matrixCollumn = 0; matrixCollumn<8; matrixCollumn++){
        for(int matrixRow = 0; matrixRow<8; matrixRow++){
            matrix.LedMatrix[matrixRow][matrixCollumn] = returnClass(normalRes, matrixCollumn, matrixRow);
        }
    }

    return matrix;
}

int main() {  
    //opens badapple file
    VideoCapture vidFile(VID_PATH);
    
    //ios::binary tells to open it in binary mode not text, so we write bytes, not numbers or characters
    //by using this 0/1 in file will not take 1byte of memory bc they are not characters but bits
    ofstream saveFile("badapple.bin", ios::binary);

    //checks if opening file worked
    if (!vidFile.isOpened())
    {
        cerr << "Cannot open video!" << endl;
        return -1;
    }

    //saves the fps of the file
    double fps = vidFile.get(CAP_PROP_FPS);
    ofstream fpsFile("fps.txt");
    fpsFile<<fps;
    fpsFile.close();

    Mat frame;

    while (vidFile.read(frame))
    {
        Mat grayscaleFrame;
        
        //converts frame into grayscale
        cvtColor(frame, grayscaleFrame, COLOR_BGR2GRAY);

        Matrix8x8 frame8x8 = lowerRes(grayscaleFrame);
        array<uint8_t, 8> binaryFrame = frame8x8.ConvertTo8Bytes();

        //write() needs pointer to data and numbers of bytes
        //binaryFrame.data() returns pointer to first element of array
        //reinterpret_cast tells compiler to interpret this memory as a pointer to characters (idk why)
        //https://stackoverflow.com/questions/51004250/saving-an-array-to-file-in-c
        saveFile.write(reinterpret_cast<const char*>(binaryFrame.data()), binaryFrame.size());
    }

    vidFile.release();
    saveFile.close();

    return 0;
}
