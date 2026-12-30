#include <iostream>
#include <libserial/SerialPort.h>


int main() {

    LibSerial::SerialPort serial;

    serial.Open("/dev/ttyACM0");
    serial.SetBaudRate(LibSerial::BaudRate::BAUD_9600);

    serial.Write("Hello Arduino!\n");

    std::string response;
    serial.ReadLine(response);

    std::cout << response << std::endl;

    serial.Close();

    return 0;
}
