// Blake Turman
#ifndef MAP_PERFORMANCE_ANALYSIS_HPP
#define MAP_PERFORMANCE_ANALYSIS_HPP

#include "avl_map.hpp"
#include "USCity.hpp"

#include <map>
#include <list>
#include <iostream>
#include <fstream>
#include <random>
#include <chrono>


class MapPerformanceAnalysis {

    public:
        // constructor
        MapPerformanceAnalysis(const std::string& filePath = "data/uszips.csv") {
            zipcodeFilePath = filePath;
        }

        // destructor
        ~MapPerformanceAnalysis() {
            if (zipcodeFile.is_open()) {
                zipcodeFile.close();
            }
        }

        // copy constructor
        MapPerformanceAnalysis(const MapPerformanceAnalysis& other) : 
        zipcodeFilePath(other.zipcodeFilePath), zipcodeFile(), USCitiesAvlMap(other.USCitiesAvlMap),
        USCitiesStdMap(other.USCitiesStdMap), zipcodesList(other.zipcodesList) {
            for (size_t i = 0; i < RANDOMIZE_ARRAY_SIZE; ++i) {
                randomZipcodes[i] = other.randomZipcodes[i];
            }
        }

        // copy assignment
        MapPerformanceAnalysis& operator=(const MapPerformanceAnalysis& rhs) {
            if (this != &rhs) {
                zipcodeFilePath = rhs.zipcodeFilePath;
                zipcodeFile = std::ifstream();
                USCitiesAvlMap = rhs.USCitiesAvlMap;
                USCitiesStdMap = rhs.USCitiesStdMap;
                zipcodesList = rhs.zipcodesList;

                for (size_t i = 0; i < RANDOMIZE_ARRAY_SIZE; ++i) {
                    randomZipcodes[i] = rhs.randomZipcodes[i];
                }
            }

            return *this;
        }

        // move constructor
        MapPerformanceAnalysis(MapPerformanceAnalysis&& other) noexcept : 
        zipcodeFilePath(std::move(other.zipcodeFilePath)), zipcodeFile(std::move(other.zipcodeFile)), 
        USCitiesAvlMap(std::move(other.USCitiesAvlMap)), USCitiesStdMap(std::move(other.USCitiesStdMap)), 
        zipcodesList(std::move(other.zipcodesList)) {
            for (size_t i = 0; i < RANDOMIZE_ARRAY_SIZE; ++i) {
                    randomZipcodes[i] = std::move(other.randomZipcodes[i]);
            }
        }

        // move assignment
        MapPerformanceAnalysis& operator=(MapPerformanceAnalysis&& rhs) noexcept {
            if (this != &rhs) {
                zipcodeFilePath = std::move(rhs.zipcodeFilePath); 
                zipcodeFile = std::move(rhs.zipcodeFile);
                USCitiesAvlMap = std::move(rhs.USCitiesAvlMap);
                USCitiesStdMap = std::move(rhs.USCitiesStdMap);
                zipcodesList = std::move(rhs.zipcodesList);

                for (size_t i = 0; i < RANDOMIZE_ARRAY_SIZE; ++i) {
                    randomZipcodes[i] = std::move(rhs.randomZipcodes[i]);
                }
            }

            return *this;
        }
    
        void run();

    private:
        std::string zipcodeFilePath;
        std::ifstream zipcodeFile;
        avl_map<int, USCity> USCitiesAvlMap;
        std::map<int, USCity> USCitiesStdMap;
        std::list<int> zipcodesList;
        static constexpr int RANDOMIZE_ARRAY_SIZE = 5000; // must be less than all data
        int randomZipcodes[RANDOMIZE_ARRAY_SIZE];

        // opens and parses zipcode file to trees and list
        // postcond: USCitiesAvlMap, USCitiesStdMap and zipcodeList are filled
        void parseCsv();

        // prints performances of each tree running find operations
        // precond: randomZipcodes array is filled, maps are filled
        void analyzePerformance();

        // creates array of random keys from zipcode list
        // precond: zipcodesList is filled
        // postcond: randomZipcodes array is filled
        void randomizeArray();

        // runs find operations on avl_map, returns nanoseconds elapsed time
        // precond: randomZipcodes array is filled, USCitiesAvlMap is filled
        int64_t determineAvlMapPerformance();
        
        // runs find operations on std::map, returns nanoseconds elapsed time
        // precond: randomZipcodes array is filled, USCitiesStdMap is filled
        int64_t determineStdMapPerformance();

};


#endif