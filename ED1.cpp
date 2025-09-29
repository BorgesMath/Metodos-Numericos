#include <iostream>
#include <vector>
#include <cmath>
#include <fstream>
#include <iomanip>

double analytical_solution(double t) {
    return 1.0 - std::exp(-t);
}

int main() {
    double t_max = 5.0;      
    double dt = 0.1;         
    double u_star_initial = 0.0;  

   
    double t = 0.0;
    double u_num = u_star_initial;
    int num_steps = static_cast<int>(t_max / dt);


    std::vector<double> time_vec;
    std::vector<double> u_num_vec;
    std::vector<double> u_analitico_vec;
    
    std::cout << "------------------------------------------------" << std::endl;
    std::cout << "t max " << t_max << std::endl;
    std::cout << "Passo " << dt << std::endl;
    std::cout << "------------------------------------------------" << std::endl;

    for (int i = 0; i <= num_steps; ++i) {
        double u_star_analytical = analytical_solution(t);

        
        time_vec.push_back(t);
        u_num_vec.push_back(u_num );
        u_analitico_vec.push_back(u_star_analytical);


        u_num  = u_num  + dt * (1.0 - u_num );

  
        t += dt;
    }


    std::ofstream output_file("sedimentation_results.csv");
    if (!output_file.is_open()) {
        std::cerr << "Erro" << std::endl;
        return 1;
    }


    output_file << "t,u_num ,u_star_analytical,error_percent\n";
    
    for (size_t i = 0; i < time_vec.size(); ++i) {
        double error_percent = 0.0;

        if (u_analitico_vec[i] > 1e-9) {
            error_percent = std::abs((u_num_vec[i] - u_analitico_vec[i]) / u_num_vec[i]) * 100.0;
        }

        output_file << std::fixed << std::setprecision(6)
                    << time_vec[i] << ","
                    << u_num_vec[i] << ","
                    << u_analitico_vec[i] << ","
                    << error_percent << "\n";
    }

    output_file.close();

    std::cout << "Deu bomm..." << std::endl;


    return 0;
}