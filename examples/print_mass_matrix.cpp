// Copyright (c) 2023 Franka Robotics GmbH
// Use of this source code is governed by the Apache-2.0 license, see LICENSE
#include <iostream>
#include <iomanip>
#include <array>

#include <franka/exception.h>
#include <franka/model.h>
#include <franka/robot.h>

/**
 * @example print_mass_matrix.cpp
 * An example showing how to calculate and display the mass matrix
 * for a hard-coded robot configuration.
 */

int main(int argc, char** argv) {
  try {
    franka::Robot robot("10.103.1.101");
    franka::Model model(robot.loadModel());

    // Hard-coded joint configuration
    // std::array<double, 7> q = {{0.0, -0.785398, 0.0, -2.35619, 0.0, 1.5708, 0.785398}};
    // std::array<double, 7> q = {{ 0.        , -1.57079633,  0.        , -1.57079633,  0.        ,        3.14159265,  0.52359878}};
    std::array<double, 7> q = {{  0.  , -1.57079633,  0. , -1.57079633, -2.89724656,  3.14159265,  0.52359878}};
    
  // copied from `include/franka/model.h`
  //  * @param[in] q Joint position.
  //  * @param[in] I_total Inertia of the attached total load including end effector, relative to
  //  * center of mass, given as vectorized 3x3 column-major matrix. Unit: \f$[kg \times m^2]\f$.
  //  * @param[in] m_total Weight of the attached total load including end effector.
  //  * Unit: \f$[kg]\f$.
  //  * @param[in] F_x_Ctotal Translation from flange to center of mass of the attached total load.
  //  * Unit: \f$[m]\f$.


    // Default load parameters (no external load)
    std::array<double, 9> I_total = {{0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}};
    double m_total = 0.0; // end-effector mass
    std::array<double, 3> F_x_Ctotal = {{0.0, 0.0, 0.0}};

    // Calculate mass matrix
    std::array<double, 49> mass_matrix = model.mass(q, I_total, m_total, F_x_Ctotal);

    // Print joint configuration
    std::cout << "Joint configuration (rad):" << std::endl;
    for (size_t i = 0; i < 7; i++) {
      std::cout << "  q" << (i+1) << " = " << std::fixed << std::setprecision(6) << q[i] << std::endl;
    }
    std::cout << std::endl;

    // Print mass matrix (7x7, column-major format)
    std::cout << "Mass Matrix (kg·m²):" << std::endl;
    std::cout << std::fixed << std::setprecision(4);
    for (size_t row = 0; row < 7; row++) {
      std::cout << "  [";
      for (size_t col = 0; col < 7; col++) {
        // Access column-major: mass_matrix[col * 7 + row]
        std::cout << std::setw(10) << mass_matrix[col * 7 + row];
        if (col < 6) std::cout << ", ";
      }
      std::cout << "]" << std::endl;
    }

  } catch (franka::Exception const& e) {
    std::cout << e.what() << std::endl;
    return -1;
  }

  return 0;
}
