#include "CreateAndViewTask.h"
#include <iostream>
#include <fstream>
#include <string>
#include <filesystem>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

int main() {
    const std::string file_name = "menu.json";
    int last_id = 1, id;

    std::string input, desc;
    // Create object for add data in json file
    CreateAndViewTask cv;

    std::cout<<"Task >> ";
    std::cin>>input;
    std::cout<<"\n";

    while(input !="") {
        
        if(input == "add") {
            // Get input for description
            std::getline(std::cin, desc);
            //std::cin>>desc;

            // Add task in the task list
            cv.addTask(last_id, desc);
            
        } else if(input == "update") {
            std::cout<<"Enter the id: ";
            std::cin>>id;
            std::getline(std::cin, desc);

            // update task 
            cv.updateTask(id, "", desc);

        } else if(input == "delete") {
            std::cout<<"Enter the id: ";
            // Get input id
            std::cin>>id;
            
            // Delete task
            cv.deleteTask(id);
        } else if(input == "mark-in-progress" || input == "mark-done") {
            std::cout<<"Enter the id: ";
            // Get input id
            std::cin>>id;

            if(input == "mark-in-progress")
                cv.updateTask(id, "in-progress", "");
            else 
                cv.updateTask(id, "done", "");

        } else if(input == "list") {
            std::string status;
            
            if(std::cin.peek() == '\n') 
                cv.getTaskList("");
            else {
                std::cout<<"Enter the status: ";
                std::cin>>status;
                cv.getTaskList(status);
            }
        }
        
        std::cout<<"\nTask >> ";
        std::cin>>input;
        std::cout<<"\n";
    }
    
    return 0;
}