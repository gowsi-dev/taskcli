

#include <iostream>
#include <fstream>
#include <iomanip> // for std::setw
#include <string>
#include <ctime>
#include <nlohmann/json.hpp>
#define CREATEANDVIEWTASK_H
namespace fs = std::filesystem;
using json = nlohmann::json; 

const std::string file_name = "menu.json";
class CreateAndViewTask {
    public:
        std::string getCurrentTime() {
            time_t current_time;
            struct tm * timeinfo;
            char buffer[80];

            time (&current_time);
            timeinfo = localtime(&current_time);

            strftime(buffer,sizeof(buffer),"%d-%m-%Y %H:%M:%S",timeinfo);
            std::string str_date(buffer);

            return str_date;
        }

        std::string removeQuotes (std::string str) {
            std::string clean_name = str;
            if (!clean_name.empty() && clean_name.front() == '"' && clean_name.back() == '"') {
                clean_name = clean_name.substr(1, clean_name.length() - 2);
            }
            return clean_name;
        }

        // Read JSON file safely
        json readJsonFileSafely() {
            std::ifstream input_file(file_name);
            if (input_file.is_open()) {
                try {
                    json data;
                    input_file >> data;
                    return data;
                } catch (...) {
                    return json::object();
                }
            }
            return json::object();
        }

        int addTask(int id, std::string desc) {
            json jsonData;

            std::string now = getCurrentTime();
            json data = readJsonFileSafely();
        
            // Find next available ID
            while (data.contains(std::to_string(id))) {
                id++;
            }
            std::string id_str = std::to_string(id);

            std::ifstream file(file_name);
            if (file.is_open()) {
                file.seekg(0, std::ios::end);
                size_t size = file.tellg();
                file.seekg(0, std::ios::beg);
                
                if (size > 0) {
                    jsonData = json::parse(std::istreambuf_iterator<char>(file),
                                   std::istreambuf_iterator<char>());
                    file.close();
                } else  jsonData = json::object();
                
                jsonData[id_str]["task"] = desc;
                jsonData[id_str]["status"] = "todo";
                jsonData[id_str]["created_at"] = now;
                jsonData[id_str]["updated_at"] = now;
            } else {
                std::cout << "Cannot open file" << std::endl;
            }

            std::ofstream outputFile(file_name);
            if(outputFile.is_open()) {
                outputFile << jsonData.dump(4);
                std::cout<<"Task added successfully (ID: "<<id<<")";
                outputFile.close();
            }
            return id;
        }

        void getTaskList(std::string status) {
            //std::string num = std::to_string(id);

            // open file
            std::ifstream inputfile(file_name);
            if(inputfile.is_open()) {
                std::string content((std::istreambuf_iterator<char>(inputfile)), 
                               std::istreambuf_iterator<char>());
                               json jsonData;
                                inputfile.close();
                if (!content.empty()) {
                    try {
                        jsonData = json::parse(content);
                        int count = 0;
                        for (auto& el : jsonData.items()) {
                            std::string task_status = removeQuotes(jsonData[el.key()]["status"]);
                            std::string task = removeQuotes(jsonData[el.key()]["task"]);

                            if(status != "" && task_status == status) {
                                std::cout << task<<"\n";
                                count++;
                            }
                            else if(status == "") {
                                std::cout << task<<"\n";
                                count++;
                            }
                        }
                        std::cout<< count<< " records found"<<std::endl;
                    } catch (const std::exception& e) {
                        std::cerr << "JSON parse error: " << e.what() << std::endl;
                        jsonData = json::object();
                    }
                } else {
                    std::cout << "File is empty." << std::endl;
                    jsonData = json::object();
                }
            }
        }
        void updateTask(int id, std::string status="", std::string desc="") {
            std::string num = std::to_string(id);

            std::ifstream inputfile(file_name);
            json jsonData;
            if(inputfile.is_open()) {
                inputfile >> jsonData;
            }
            inputfile.close();
            if(jsonData.size() == 0 || (jsonData.size() > 0 && !jsonData.contains(std::to_string(id)))) {
                std::cout<<"Task doesn't exist";
                return;
            }
            std::ofstream outputfile(file_name);
            if(desc != "") {
                jsonData[num]["task"] = desc;
                std::cout<<"Task updated successfully";
            }
                
            if(status !="") {
                jsonData[num]["status"] = status;
                std::cout<<"Task status updated successfully";
            }
            jsonData[num]["updated_at"] = getCurrentTime();
            if(outputfile.is_open()) {
                outputfile << jsonData.dump(4);
            }
            outputfile.close();
            return;
        }
        void deleteTask (int id) {
            std::string num = std::to_string(id);
            std::ifstream inputfile(file_name);
            json jsonData;
            if(inputfile.is_open()) 
                inputfile >> jsonData;
            inputfile.close();
            if(jsonData.size() > 0 && !jsonData.contains(std::to_string(id))) {
                std::cout<<"Task doesn't exist";
                return;
            }
            std::ofstream outputfile(file_name);
            if(outputfile.is_open()) {
                jsonData.erase(num);
                outputfile << jsonData.dump(4);
                std::cout<<"Task deleted successfully";
            }
            outputfile.close();
        }
};
