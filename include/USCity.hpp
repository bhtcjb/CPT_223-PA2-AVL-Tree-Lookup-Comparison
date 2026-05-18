// Blake Turman
#ifndef US_CITY_HPP
#define US_CITY_HPP

#include <string>

class USCity {

    public: 

    // constructor
    USCity(const std::string& lat = "", const std::string& lng = "",
           const std::string& city = "", const std::string& state_id = "",
           const std::string& state_name = "", const std::string& zcta = "",
           const std::string& parent_zcta = "", const std::string& population = "",
           const std::string& density = "", const std::string& county_fips = "",
           const std::string& county_name = "", const std::string& county_weights = "",
           const std::string& county_names_all = "", const std::string& county_fips_all = "",
           const std::string& imprecise = "", const std::string& military = "", 
           const std::string& timezone = "") : 
        lat(lat), lng(lng), city(city), state_id(state_id), state_name(state_name), 
        zcta(zcta), parent_zcta(parent_zcta), population(population), density(density), 
        county_fips(county_fips), county_name(county_name), county_weights(county_weights),
        county_names_all(county_names_all), county_fips_all(county_fips_all), 
        imprecise(imprecise), military(military), timezone(timezone) { 
        }

    // destructor
    ~USCity() {
    }

    // copy constructor
    USCity(const USCity& other) :
        lat(other.lat), lng(other.lng), city(other.city), state_id(other.state_id), 
        state_name(other.state_name), zcta(other.zcta), parent_zcta(other.parent_zcta), 
        population(other.population), density(other.density), county_fips(other.county_fips), 
        county_name(other.county_name), county_weights(other.county_weights),
        county_names_all(other.county_names_all), county_fips_all(other.county_fips_all), 
        imprecise(other.imprecise), military(other.military), timezone(other.timezone) { 
        }

    // copy assignement
    USCity& operator=(const USCity& rhs) {
    
        if (this != &rhs) {
            lat = rhs.lat;
            lng = rhs.lng; 
            city = rhs.city; 
            state_id = rhs.state_id; 
            state_name = rhs.state_name; 
            zcta = rhs.zcta;
            parent_zcta = rhs.parent_zcta; 
            population = rhs.population;
            density = rhs.density; 
            county_fips = rhs.county_fips; 
            county_name = rhs.county_name;
            county_weights = rhs.county_weights;
            county_names_all = rhs.county_names_all; 
            county_fips_all = rhs.county_fips_all; 
            imprecise = rhs.imprecise;
            military = rhs.military;
            timezone = rhs.timezone;

        }
        return *this;
    }

    // move constructor
    USCity(USCity&& other) noexcept :
        lat(std::move(other.lat)), lng(std::move(other.lng)), city(std::move(other.city)), 
        state_id(std::move(other.state_id)), state_name(std::move(other.state_name)), 
        zcta(std::move(other.zcta)), parent_zcta(std::move(other.parent_zcta)), 
        population(std::move(other.population)), density(std::move(other.density)), 
        county_fips(std::move(other.county_fips)), county_name(std::move(other.county_name)), 
        county_weights(std::move(other.county_weights)), county_names_all(std::move(other.county_names_all)), 
        county_fips_all(std::move(other.county_fips_all)), imprecise(std::move(other.imprecise)), 
        military(std::move(other.military)), timezone(std::move(other.timezone)) { 
        }

    // move assignement
    USCity& operator=(USCity&& rhs) noexcept {

        if (this != &rhs) {
            lat = std::move(rhs.lat);
            lng = std::move(rhs.lng); 
            city = std::move(rhs.city); 
            state_id = std::move(rhs.state_id); 
            state_name = std::move(rhs.state_name); 
            zcta = std::move(rhs.zcta);
            parent_zcta = std::move(rhs.parent_zcta); 
            population = std::move(rhs.population);
            density = std::move(rhs.density); 
            county_fips = std::move(rhs.county_fips); 
            county_name = std::move(rhs.county_name);
            county_weights = std::move(rhs.county_weights);
            county_names_all = std::move(rhs.county_names_all); 
            county_fips_all = std::move(rhs.county_fips_all); 
            imprecise = std::move(rhs.imprecise);
            military = std::move(rhs.military);
            timezone = std::move(rhs.timezone);
        }
        return *this;
    }

    // getters
    const std::string& get_lat() const { 
        return lat; 
    }

    const std::string& get_lng() const { 
        return lng; 
    }

    const std::string& get_city() const { 
        return city; 
    }

    const std::string& get_state_id() const { 
        return state_id; 
    }

    const std::string& get_state_name() const { 
        return state_name; 
    }

    const std::string& get_zcta() const { 
        return zcta; 
    }

    const std::string& get_parent_zcta() const { 
        return parent_zcta; 
    }

    const std::string& get_population() const { 
        return population; 
    }

    const std::string& get_density() const { 
        return density; 
    }

    const std::string& get_county_fips() const { 
        return county_fips; 
    }

    const std::string& get_county_name() const { 
        return county_name; 
    }

    const std::string& get_county_weights() const { 
        return county_weights; 
    }

    const std::string& get_county_names_all() const { 
        return county_names_all; 
    }

    const std::string& get_county_fips_all() const { 
        return county_fips_all; 
    }

    const std::string& get_imprecise() const { 
        return imprecise; 
    }

    const std::string& get_military() const { 
        return military; 
    }

    const std::string& get_timezone() const { 
        return timezone; 
    }
    
    private:

    std::string lat;
    std::string lng;
    std::string city;
    std::string state_id;
    std::string state_name;
    std::string zcta;
    std::string parent_zcta;
    std::string population;
    std::string density;
    std::string county_fips;
    std::string county_name;
    std::string county_weights;
    std::string county_names_all;
    std::string county_fips_all;
    std::string imprecise;
    std::string military;
    std::string timezone;
};

#endif