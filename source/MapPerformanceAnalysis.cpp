#include "MapPerformanceAnalysis.hpp"

void MapPerformanceAnalysis::run() {

    parseCsv();

    randomizeArray();

    analyzePerformance();

}

void MapPerformanceAnalysis::parseCsv() {

    zipcodeFile.open(zipcodeFilePath);
    
    if (zipcodeFile.is_open()) {

        int zipcodeInt = 0;
        std::string zipcodeStr = "",
            lat = "", lng = "", city = "", state_id = "", state_name = "", 
            zcta = "", parent_zcta = "", population = "", density = "", 
            county_fips = "", county_name = "", county_weights = "",
            county_names_all = "", county_fips_all = "", 
            imprecise = "", military = "", timezone = "";
        USCity newUSCity{};

        std::getline(zipcodeFile, zipcodeStr);

        while (std::getline(zipcodeFile, zipcodeStr, ',')) {
            std::getline(zipcodeFile, lat, ',');
            std::getline(zipcodeFile, lng, ',');
            std::getline(zipcodeFile, city, ',');
            std::getline(zipcodeFile, state_id, ',');
            std::getline(zipcodeFile, state_name, ',');
            std::getline(zipcodeFile, zcta, ',');
            std::getline(zipcodeFile, parent_zcta, ',');
            std::getline(zipcodeFile, population, ',');
            std::getline(zipcodeFile, density, ',');
            std::getline(zipcodeFile, county_fips, ',');
            std::getline(zipcodeFile, county_name, ',');
            std::getline(zipcodeFile, county_weights, ',');
            std::getline(zipcodeFile, county_names_all, ',');
            std::getline(zipcodeFile, county_fips_all, ',');
            std::getline(zipcodeFile, imprecise, ',');
            std::getline(zipcodeFile, military, ',');
            std::getline(zipcodeFile, timezone);

            newUSCity = USCity(lat, lng, city, state_id, state_name, zcta, parent_zcta, population,
                               density, county_fips, county_name, county_weights, county_names_all,
                                county_fips_all, imprecise, military, timezone);

            
            zipcodeInt = std::stoi(zipcodeStr.substr(1, zipcodeStr.length() - 2));

            USCitiesAvlMap.insert(zipcodeInt, newUSCity);
            USCitiesStdMap.insert(std::pair(zipcodeInt, newUSCity));
            zipcodesList.emplace_back(zipcodeInt);

        }
    }

    if (zipcodeFile.is_open()) {
        zipcodeFile.close();
    }

}

void MapPerformanceAnalysis::analyzePerformance() {

    std::cout << "Benchmark Lookup Performance for Two Trees Search " 
        << RANDOMIZE_ARRAY_SIZE << " Random Keys" << std::endl << std::endl;

    std::cout << "Elapsed time for custom avl_map, implimented with AVL tree: " << 
        determineAvlMapPerformance() << " ns" << std::endl;
    std::cout << "Elapsed time for standard std::map, implimented with Red-Black tree: " << 
        determineStdMapPerformance() << " ns" << std::endl << std::endl;

}

void MapPerformanceAnalysis::randomizeArray() {
    if (!zipcodesList.empty()) {

        // copy list for sample without replacement
        std::list unusedZipcodes = zipcodesList;

        size_t size = unusedZipcodes.size();

        // set up random
        std::random_device seed;
        std::mt19937 randomNumber(seed());

        // set up iterator for traversal
        std::list<int>::iterator listIndex;

        for (int i = 0; i < RANDOMIZE_ARRAY_SIZE; ++i) {

            // set random number range each time an element is deleted
            std::uniform_int_distribution<size_t> inRange(0, size - i - 1);

            // move iterator to random index
            listIndex = unusedZipcodes.begin();
            std::advance(listIndex, inRange(randomNumber));

            // add to array and delete
            randomZipcodes[i] = *listIndex;
            unusedZipcodes.erase(listIndex);

        }


    }
}

int64_t MapPerformanceAnalysis::determineAvlMapPerformance() {
    
    std::chrono::time_point start = std::chrono::steady_clock::now();

    // run find operations
    for (int i = 0; i < RANDOMIZE_ARRAY_SIZE; ++i) {
        USCitiesAvlMap.find(randomZipcodes[i]);
    }

    std::chrono::time_point end = std::chrono::steady_clock::now();

    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
}

int64_t MapPerformanceAnalysis::determineStdMapPerformance() {

    std::chrono::time_point start = std::chrono::steady_clock::now();

    // run find operations
    for (int i = 0; i < RANDOMIZE_ARRAY_SIZE; ++i) {
        USCitiesStdMap.find(randomZipcodes[i]);
    }

    std::chrono::time_point end = std::chrono::steady_clock::now();

    return std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
}