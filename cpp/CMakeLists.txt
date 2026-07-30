cmake_minimum_required(VERSION 3.16)
project(NatureOfCodeCpp CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Every example lives in its own directory under chapterNN/ or intro/ and
# contains one main .cpp (setup()/draw() sketch) plus any supporting class
# .cpp files. Each such directory becomes its own executable target.
file(GLOB CHAPTER_DIRS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} chapter*  intro)

foreach(CHAPTER_DIR ${CHAPTER_DIRS})
    if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${CHAPTER_DIR})
        file(GLOB EXAMPLE_DIRS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/${CHAPTER_DIR}
             ${CMAKE_CURRENT_SOURCE_DIR}/${CHAPTER_DIR}/*)
        foreach(EXAMPLE_DIR ${EXAMPLE_DIRS})
            set(EXAMPLE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/${CHAPTER_DIR}/${EXAMPLE_DIR})
            if(IS_DIRECTORY ${EXAMPLE_PATH})
                file(GLOB EXAMPLE_SOURCES ${EXAMPLE_PATH}/*.cpp)
                if(EXAMPLE_SOURCES)
                    set(TARGET_NAME ${CHAPTER_DIR}_${EXAMPLE_DIR})
                    add_executable(${TARGET_NAME} ${EXAMPLE_SOURCES})
                    target_link_libraries(${TARGET_NAME} sfml-graphics sfml-window sfml-system)
                endif()
            endif()
        endforeach()
    endif()
endforeach()
