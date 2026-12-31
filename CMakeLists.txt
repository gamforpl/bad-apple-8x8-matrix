cmake_minimum_required(VERSION 3.13)
project( arduino_bad_apple )
find_package( OpenCV REQUIRED )
include_directories( ${OpenCV_INCLUDE_DIRS} )
add_executable( conv converter_to_matrix.cpp )
target_link_libraries( conv ${OpenCV_LIBS} )

add_executable( stream stream_to_arduino.cpp )
target_link_libraries(stream serial)