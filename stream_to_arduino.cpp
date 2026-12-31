#include <iostream>
#include <libserial/SerialPort.h>
#include <fstream>
#include <stdint.h>
#include <array>
#include <unistd.h>


using namespace std;
using namespace LibSerial;

class Matrix8x8{
    private:
        bool isBitSet(uint8_t number, int bitIndex){
            //takes bit from the right and makes it into a temp number and uses AND operator so if output number is > 0 then its true
            return (number & (1<<(7-bitIndex))) !=0;
        }

    public:
        bool LedMatrix[8][8];

        void printMatrix(){
            for(int row = 0; row<8; row++){
                for(int collumn = 0; collumn<8; collumn++){
                    cout<<LedMatrix[row][collumn];
                }
                cout<<endl;
            }
        }

        void ConvertBackToMatrix(array<uint8_t, 8> byteArray){
            for(int row = 0; row<8; row++){
                uint8_t currentRow = byteArray[row];
                for (int collumn = 0; collumn < 8; collumn++)
                {
                    LedMatrix[row][collumn] = isBitSet(currentRow, collumn);
                }
            }
        }
};

int main() {

    ifstream frameFile("badapple.bin", ios::binary);
    ifstream fpsFile("fps.txt");
    if (!frameFile.is_open() || !fpsFile.is_open()) {
        cout << "Failed to open file!" << endl;
        return 1;
    }

    //reads fps of the vid
    double fps;
    fpsFile>>fps;
    fpsFile.close();

    //opens serial port, change to your port if this dont work
    SerialPort serial;
    serial.Open("/dev/ttyUSB0");
    serial.SetBaudRate(BaudRate::BAUD_115200);

    cout << "arduino restarting" << endl;
    sleep(2);

    string response;
    serial.ReadLine(response);
    cout << "connection: " << response << endl;

    //counts how many lines in the file
    frameFile.seekg(0, ios::end);
    size_t numbersOfLines = frameFile.tellg();
    
    for(int frame = 0; frame < numbersOfLines/8; frame++){
        array<uint8_t, 8> frameArray;

        //moves the "cursor" into start of the next frame
        frameFile.seekg(frame *8, ios::beg);

        //reads 8 bytes and reinterprets it into unit8_t and stores in frameArray
        frameFile.read(reinterpret_cast<char*>(frameArray.data()), 8);

        //makes this array a string bc serial.Write() writes only strings (same thing as saving to a file in converter_to_matrix.cpp)
        string data(reinterpret_cast<const char*>(frameArray.data()), 8);

        //sends 8 bytes of data to arduino
        serial.Write(data);

        usleep(1000000/fps);
    }
        
    serial.Close();

    return 0;
}
