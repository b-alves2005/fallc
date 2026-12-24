#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <iostream>

/*
* Drag coefficient aproximate reference sheet:
* 
* raindrop	            | .04
* sportscar	            | .3
* bowling ball          | .47
* skydiving head-first  | .7
* skydiving belly-first	|  1
* cubic object          |  1.05
* open parachute        |  1.50
*/

namespace constants {
    constexpr double gravity{ 9.80665 }; // m/s
    constexpr double kmph_convert{ 3.6 };
    constexpr double air_density{ 1.225 }; // kg/m³ 
}

int main(int argc, char** argv) {
    /***************************************************************************/

    if (argc != 5) {
    std::cerr << "Usage: fallc [height] [mass] [drag coefficient] [frontal area]\n";
    return 1;
    }

    // TODO: make these work with flags intead of having the user correctly position argvs
    double height{std::strtod(argv[1], 0)}; /* height is explicitly ground relative */
    double mass{std::strtod(argv[2], 0)};
    double drag_coefficient{std::strtod(argv[3], 0) };
    double frontal_area_square_meters{std::strtod(argv[4], 0)};

    if ((height <= 0) || (mass <= 0) || (frontal_area_square_meters <= 0)) {
        std::cerr << "ERROR: Invalid input: "
        "[values must be greater than 0\nTry again.\n";
        return 1;  
    }
    else if (drag_coefficient < 0.04 || drag_coefficient > 2.50) {
        std::cerr << "ERROR: Invalid drag coefficient: " << drag_coefficient <<
        "[value must be within feasible limits" 
        " >=0.04 and <=2.50]\nTry again.\n";
        return 1;  
    }

    /***************************************************************************/

    const double weight_newtons{ mass * constants::gravity };
    const double quadratic_drag{ 0.5 * constants::air_density * drag_coefficient * frontal_area_square_meters };
    const double terminal_velocity{ std::sqrt((weight_newtons) / quadratic_drag) };

    /***************************************************************************/
    
    double time_elapsed{};
    double time_step{ 0.01 };
    double current_velocity{};
    double drag_force_newtons{};
    double resulting_force_newtons{};
    double instantaneous_acceleration{};
    
    while (height > 0) {
        drag_force_newtons = quadratic_drag * (std::pow(current_velocity, 2));
        resulting_force_newtons = weight_newtons - drag_force_newtons;
        instantaneous_acceleration = resulting_force_newtons / mass;
        current_velocity += instantaneous_acceleration * time_step;
        height -= current_velocity * time_step;
        time_elapsed += time_step;
    }
    
    /***************************************************************************/
    std::cout << std::left;

    std::cout << std::setw(35) << "The time to fall is: " 
        << std::round(time_elapsed) << " second(s)\n";
    std::cout << std::setw(35) << "The final velocity is: " 
        << std::round(current_velocity) << " meters per second\n";
    std::cout << std::setw(35) << "Which is equivalent to: " 
        << std::round(current_velocity * constants::kmph_convert) 
        << " kilometers per hour\n";
    std::cout << std::setw(35) << "Theoretical terminal velocity: " 
        << std::round(terminal_velocity) << " meters per second\n";
    
    return 0;
}