/**
 *
 * @file interrupts.cpp
 * @author Sasisekhar Govind
 *
 */

#include<interrupts.hpp>

int main(int argc, char** argv) {

    //vectors is a C++ std::vector of strings that contain the address of the ISR
    //delays  is a C++ std::vector of ints that contain the delays of each device
    //the index of these elemens is the device number, starting from 0
    auto [vectors, delays] = parse_args(argc, argv);
    std::ifstream input_file(argv[1]);

    std::string trace;      //!< string to store single line of trace file
    std::string execution;  //!< string to accumulate the execution output

    /******************ADD YOUR VARIABLES HERE*************************/

    int current_time = 0; // to keep track of time
    const int context_save_time = 10; // to save time
    const int ISR_time = 160; // time to complete the ISR activity

    /******************************************************************/

    //parse each line of the input trace file
    while(std::getline(input_file, trace)) {
        auto [activity, duration_intr] = parse_trace(trace);

        /******************ADD YOUR SIMULATION CODE HERE*************************/
        
        if (activity == "CPU") { // to simulate a CPU burst
            execution += std::to_string(current_time) + ", " + std::to_string(duration_intr) + ", CPU burst" + "\n";
            current_time += duration_intr;
        }

        else if (activity == "SYSCALL") { //to start an IO operation on a given device
            int device = duration_intr;
            // int device_execution_time = delays.at(device);
	    int device_execution_time = ISR_time;

            execution += std::to_string(current_time) + ", " + std::to_string(device_execution_time) + ", SYSCALL to device " + std::to_string(device) + "\n";

            current_time += device_execution_time;

        }

        else if (activity == "END_IO") { // deviced finished IO and generates an interrupt
            int device = duration_intr;
            auto [boilerplate_steps, updated_time] = intr_boilerplate(current_time, device, context_save_time, vectors); //boilerplate to do most of the work for us
            execution += boilerplate_steps;
            current_time = updated_time;

            // int device_execute_time = delays.at(device); //time it takes is gathered from table
	    int device_execution_time = ISR_time;
            execution += std::to_string(current_time) + ", " + std::to_string(device_execution_time) + ", ISR execution for device " + std::to_string(device) + "\n";
            current_time += device_execution_time;

            execution += std::to_string(current_time) + ", 1, IRET\n"; // returning from interupt
            current_time += 1;


        }

        
    

        else {
            std::cerr << "activity in trace unsupported: " << activity << std::endl;
        }


        /************************************************************************/

    }

    input_file.close();

    write_output(execution);

    return 0;
}
