# BAD APPLE ON 8x8 MATRIX
Program for converting video into 8x8 matrix and then streaming it to arduino uno and playing it on matrix (in this case  [Bad Apple!!](https://www.youtube.com/watch?v=FtutLA63Cp8))

## USAGE
Run `conv` to convert video into .bin file (`badapple.bin`) that has the matrix of this video, this will also make fps.txt with framerate of video (video must be named badapple.mp4 but you can change it in `converter_to_matrix.cpp` under `VID_PATH` at the top)

Run `stream` to connect with arduino and start streaming frames to it so it can display them

it isnt ideal so after a while it desyncs with orginal video, it is a litlle bit slower

## INSTALLATION
for ubuntu based systems
```bash
    git clone https://github.com/gamforpl/bad-apple-8x8-matrix.git

    cd bad-apple-8x8-matrix

    sudo apt update
    sudo apt install build-essential cmake pkg-config libopencv-dev libserial-dev

    cmake .
    make
```
also you need [arduino IDE](https://www.arduino.cc/en/software/#ide) to upload `reciverArduino.ino`

## Connection
i dont have a schematic but i conected the 1088BS directly to the arduino UNO R3 like this:
| UNO PIN | LED PIN |
|---------|---------|
| A5      | 1       |
| A4      | 2       |
| A3      | 3       |
| A2      | 4       |
| 13      | 5       |
| 12      | 6       |
| 11      | 7       |
| 10      | 8       |
| 9       | 9       |
| 8       | 10      |
| 7       | 11      |
| 6       | 12      |
| 5       | 13      |
| 4       | 14      |
| 3       | 15      |
| 2       | 16      |

## VIDEO
Youtube video showcase: https://youtu.be/sOSdD2CCZEM
