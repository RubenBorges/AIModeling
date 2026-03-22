cmake_minimum_required(VERSION 3.29)
set(CMAKE_C_STANDARD 17)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

project(YOLOv26_OpenVINO VERSION 1.0 LANGUAGES CXX C)
include(GNUInstallDirs)

#if(NOT CMAKE_CROSSCOMPILING)
#	find_package(Python3 QUIET COMPONENTS Interpreter)
	#if(Python3_Interpreter_FOUND)
#		execute_process(
#			COMMAND ${Python3_EXECUTABLE} -c "from openvino.utils import get_cmake_path; print(get_cmake_path(), end='')"
#			OUTPUT_VARIABLE OpenVINO_DIR_PY
#			ERROR_QUIET)
#	endif()
#endif()

find_package(OpenVINO REQUIRED)# COMPONENTS Runtime PATHS "${OpenVINO_DIR_PY}")
# Instead of find_package(OpenCV REQUIRED)
# Explicitly list only the modules you actually need for YOLO
find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui videoio dnn)
set(PROJECT_SOURCES yl26.cpp DirectoryCrawler.cpp DirectoryCrawler.hpp)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_executable(YOLOv26_OpenVINO ${PROJECT_SOURCES})

target_link_libraries(YOLOv26_OpenVINO PRIVATE 
    openvino::runtime 
    ${OpenCV_LIBS}
)

target_compile_features(YOLOv26_OpenVINO PUBLIC cxx_std_26)
