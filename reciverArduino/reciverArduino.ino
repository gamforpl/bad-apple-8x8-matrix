#include <stdint.h>

const int cols[] = {2,3,7,12,8,A2,A3,5};
const int rows[] = {13,A4,11,A5,6,10,4,9};

using namespace std;

class Matrix8x8{
    private:
        bool isBitSet(uint8_t number, int bitIndex){
            //takes bit from the right and makes it into a temp number and uses AND operator so if output number is > 0 then its true
            return (number & (1<<(7-bitIndex))) !=0;
        }

    public:
        bool LedMatrix[8][8];

        Matrix8x8(uint8_t byteArray[]){
          ConvertBackToMatrix(byteArray);
        }

        void printMatrix(){
            for(int row = 0; row<8; row++){
                for(int collumn = 0; collumn<8; collumn++){
                    Serial.print(LedMatrix[row][collumn]);
                }
                Serial.println();
            }
        }

        void ConvertBackToMatrix(uint8_t byteArray[]){
            for(int row = 0; row<8; row++){
                uint8_t currentRow = byteArray[row];
                for (int collumn = 0; collumn < 8; collumn++)
                {
                    LedMatrix[row][collumn] = isBitSet(currentRow, collumn);
                }
            }
        }
};

void setup() {
    for(int i = 0; i<8; i++){
      pinMode(cols[i], OUTPUT);
      pinMode(rows[i], OUTPUT);

      //off state
      digitalWrite(cols[i], HIGH);
      digitalWrite(rows[i], LOW);
    }
    Serial.begin(115200);
    Serial.println("connected");
    
}

void displayFrame(Matrix8x8 frameMatrix){
  for (int row = 0; row < 8; row++)
  {
    turnLedOff();
    for(int collumn = 0; collumn <8; collumn++){
      if (frameMatrix.LedMatrix[row][collumn])
      {
        digitalWrite(rows[row], 1);
        digitalWrite(cols[collumn], 0);
      }
    }
  }
}

void turnLedOff(){
  for (int row = 0; row < 8; row++)
  {
    for (int col = 0; col < 8; col++)
    {
      digitalWrite(cols[col], 1);
      digitalWrite(rows[row], 0);
    }
  }
}
uint8_t noFrame[8] = {0,0,0,0,0,0,0,0};
Matrix8x8 currentFrame(noFrame);

void loop() {
    if (Serial.available() >= 8) { //checks if serial has avaliable min 8 bytes (1 frame for us)
        uint8_t frame[8];
        Serial.readBytes(frame, 8); //reads 8 bytes and stores it into frame

        // Matrix8x8 frameMatrix(frame);
        currentFrame.ConvertBackToMatrix(frame);
        
    }
  displayFrame(currentFrame);
}
