cmake_minimum_required(VERSION 3.18)
project(cir3_projet C)

set(CMAKE_C_STANDARD 99)

add_executable(cir3_projet main.c amp.c amp.h ams.c ams.h frame.c frame.h usb.c usb.h autotests.c autotests.h define.h)
