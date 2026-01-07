#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <fstream>

#include "FEM1.h"
#include "writeSolutions.h"

using namespace dealii;

int main (){
  try{
    deallog.depth_console (0);

    // Number of elements required by the assignment
    unsigned int n_elements = 100;

    // Loop over basis function orders
    for(unsigned int order = 1; order <= 3; order++){

      // Loop over problems (i) and (ii)
      for(unsigned int problem = 1; problem <= 2; problem++){

        std::cout << "----------------------------------------" << std::endl;
        std::cout << "Solving: Order " << order
                  << ", Problem " << problem << std::endl;

        FEM<1> problemObject(order, problem);

        problemObject.generate_mesh(n_elements);
        problemObject.setup_system();
        problemObject.assemble_system();
        problemObject.solve();

        double l2error = problemObject.l2norm_of_error();
        std::cout << "L2 error = " << l2error << std::endl;

        // Write VTK file
        problemObject.output_results();

        // Write H5 file
        char tag[50];
        sprintf(tag, "CA1_Order%d_Problem%d", order, problem);
        writeSolutionsToFileCA1(problemObject.D, l2error, tag);
      }
    }
  }
  catch (std::exception &exc){
    std::cerr << std::endl << std::endl
              << "----------------------------------------------------"
              << std::endl;
    std::cerr << "Exception on processing: " << std::endl
              << exc.what() << std::endl
              << "Aborting!" << std::endl
              << "----------------------------------------------------"
              << std::endl;
    return 1;
  }
  catch (...){
    std::cerr << std::endl << std::endl
              << "----------------------------------------------------"
              << std::endl;
    std::cerr << "Unknown exception!" << std::endl
              << "Aborting!" << std::endl
              << "----------------------------------------------------"
              << std::endl;
    return 1;
  }

  return 0;
}

