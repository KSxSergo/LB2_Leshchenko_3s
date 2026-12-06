#include <cassert>
#include <algorithm>
#include <iostream>
#include <fstream>

#include "func.hpp"

int main(int argc, char const *argv[]){
    try{
        std::vector<std::vector<std::string> > ip_pool;
        std::vector<std::vector<int>> ip_pool_int;
        
        // Определяем путь к файлу
        std::string filename;
        if (argc > 1) {
            filename = argv[1];
        } else {
            filename = "ip_filter.tsv";  // По умолчанию
        }
        
        std::cout << "Opening file: " << filename << std::endl;
        
        // Получение айпишников из файла
        std::ifstream input_file(filename);
        if (!input_file.is_open()) {
            std::string parent_path = "../" + filename;
            input_file.open(parent_path);
            
            if (!input_file.is_open()) {
                std::cerr << "Error: Could not open file '" << filename 
                         << "' or '" << parent_path << "'" << std::endl;
                std::cerr << "Current directory: ";
                system("cd");  // Покажем текущую директорию
                return 1;
            }
        }
        
        for(std::string line; std::getline(input_file, line);){
            std::vector<std::string> v = split(line, '\t');
            ip_pool.push_back(split(v.at(0), '.'));
        }
        
        input_file.close();

        // перевод из строк в числа
        for(std::vector<std::vector<std::string> >::const_iterator ip = ip_pool.cbegin(); ip != ip_pool.cend(); ++ip) {
            std::vector<int> vtmp;
            for(std::vector<std::string>::const_iterator ip_part = ip->cbegin(); ip_part != ip->cend(); ++ip_part) {
                int tmp = 0;
                for (char d : *ip_part){
                    tmp += d - '0';
                    tmp *= 10;
                }
                vtmp.push_back(tmp/10);
            }
            ip_pool_int.push_back(vtmp);
        }

        std::sort(ip_pool_int.begin(), ip_pool_int.end(), [](std::vector<int>& a, std::vector<int>& b){
                return a > b;
                });

        printVector(ip_pool_int);

        std::vector<std::vector<int>> ansVec;

        // выборка айпи, начинающихся с "1"
        for (std::vector<std::vector<int>>::const_iterator i = ip_pool_int.cbegin(); i != ip_pool_int.cend(); i++){
            auto el = *i;
            if (el[0] == 1){
                ansVec.push_back(el);
            }
        }

        printVector(ansVec);
        ansVec.clear();

        // выборка айпи, где первый байт "46", а второй "70"
        for (std::vector<std::vector<int>>::const_iterator i = ip_pool_int.cbegin(); i != ip_pool_int.cend(); i++){
            auto el = *i;
            if (el[0] == 46 && el[1] == 70){
                ansVec.push_back(el);
            }
        }

        printVector(ansVec);
        ansVec.clear();

        // выборка айпишников, где встречается "46" - ИСПРАВЛЕННЫЙ КОД!
        // Была ошибка: отсутствовали фигурные скобки
        for (std::vector<std::vector<int>>::const_iterator i = ip_pool_int.cbegin(); i != ip_pool_int.cend(); i++){
            auto el = *i;
            bool found = false;
            for (std::vector<int>::const_iterator iter = el.cbegin(); iter != el.cend(); iter++){
                if (*iter == 46 && !found){
                    ansVec.push_back(el);
                    found = true;  // Чтобы не добавлять один IP несколько раз
                    break;  // Выходим из внутреннего цикла
                }
            }
        }

        printVector(ansVec);
    }
    catch(const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}