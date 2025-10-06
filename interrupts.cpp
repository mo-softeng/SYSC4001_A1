/**
 *
 * @file interrupts.cpp
 * @author Thawkir Choudhury 101304133
 * @author Mohammed Osman 101312104
 *
 */

#include<interrupts.hpp>
#include <iostream>
#include <string>
#define CONTEXT_TIME 10
#define ISR_TIME 40
#define IRET_TIME 1

int main(int argc, char** argv) {

    //vectors is a C++ std::vector of strings that contain the address of the ISR
    //delays  is a C++ std::vector of ints that contain the delays of each device
    //the index of these elemens is the device number, starting from 0
    auto [vectors, delays] = parse_args(argc, argv);
    std::ifstream input_file(argv[1]);

    std::string trace;      //!< string to store single line of trace file
    std::string execution;  //!< string to accumulate the execution output

    /******************ADD YOUR VARIABLES HERE*************************/

    int current_time = 0;   // Tracks global simulation time

    /******************************************************************/

    //parse each line of the input trace file
    while(std::getline(input_file, trace)) {
        auto [activity, duration_intr] = parse_trace(trace);

        /******************ADD YOUR SIMULATION CODE HERE*************************/

        // Handle SYSCALL 

        if (activity == "SYSCALL") {
            auto [isr_log, updated_time] = intr_boilerplate(current_time, duration_intr, CONTEXT_TIME, vectors);
            execution += isr_log;
            current_time = updated_time;

            int driver_time   = delays[duration_intr - 1] / 3;
            int transfer_time = delays[duration_intr - 1] / 3;
            int error_time    = delays[duration_intr - 1] / 3 + (delays[duration_intr - 1] % 3);

            execution += std::to_string(current_time) + ", " + std::to_string(driver_time) + ", call device driver\n";
            current_time += driver_time;

            execution += std::to_string(current_time) + ", " + std::to_string(transfer_time) + ", perform data transfer\n";
            current_time += transfer_time;

            execution += std::to_string(current_time) + ", " + std::to_string(error_time) + ", validate operation and check errors\n";
            current_time += error_time;

            execution += std::to_string(current_time) + ", " + std::to_string(IRET_TIME) + ", IRET\n";
            current_time += IRET_TIME;
        }


        // Handle END_IO 

        else if (activity == "END_IO") {
            auto [isr_log, updated_time] = intr_boilerplate(current_time, duration_intr, CONTEXT_TIME, vectors);
            execution += isr_log;
            current_time = updated_time;

            int store_time  = delays[duration_intr - 1] / 3;
            int verify_time = delays[duration_intr - 1] / 3;
            int finish_time = delays[duration_intr - 1] / 3 + (delays[duration_intr - 1] % 3);

            execution += std::to_string(current_time) + ", " + std::to_string(store_time) + ", store device info to memory\n";
            current_time += store_time;

            execution += std::to_string(current_time) + ", " + std::to_string(verify_time) + ", verify completion and check for errors\n";
            current_time += verify_time;

            execution += std::to_string(current_time) + ", " + std::to_string(finish_time) + ", finalize I/O completion\n";
            current_time += finish_time;

            execution += std::to_string(current_time) + ", " + std::to_string(IRET_TIME) + ", IRET\n";
            current_time += IRET_TIME;
        }


        // Handle CPU burst 

        else if (activity == "CPU") {
            execution += std::to_string(current_time) + ", " + std::to_string(duration_intr) + ", CPU burst\n";
            current_time += duration_intr;
        }

        /************************************************************************/
    }

    input_file.close();
    write_output(execution);

    return 0;
}
