#include <cassert>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <tuple>   // Для std::tuple, std::get, std::make_tuple
#include <iterator> // Для std::back_inserter

#include "func.hpp"

// Используем псевдоним для удобства (IP-адрес - это кортеж из 4 чисел)
using IP = std::tuple<int, int, int, int>;

// Вспомогательная функция для печати tuple
void printIP(const IP& ip) {
    std::cout << std::get<0>(ip) << "." 
              << std::get<1>(ip) << "." 
              << std::get<2>(ip) << "." 
              << std::get<3>(ip) << std::endl;
}

void printVector(const std::vector<IP>& vec) {
    // ИСПОЛЬЗОВАНИЕ auto: диапазонный цикл автоматически выводит тип элемента
    for (const auto& ip : vec) {
        printIP(ip);
    }
    std::cout << "-------------------" << std::endl;
}

int main(int argc, char const *argv[]) {
    try {
        std::string filename = (argc > 1) ? argv[1] : "ip_filter.tsv";
        std::ifstream input_file(filename);
        
        if (!input_file.is_open()) {
            std::cerr << "Error: Could not open file" << std::endl;
            return 1;
        }

        std::vector<IP> ip_pool;

        // Чтение и парсинг
        for (std::string line; std::getline(input_file, line); ) {
            std::vector<std::string> v = split(line, '\t');
            if (v.empty()) continue;
            
            std::vector<std::string> ip_parts = split(v.at(0), '.');
            if (ip_parts.size() == 4) {
                // ИСПОЛЬЗОВАНИЕ tuple: создаем кортеж из 4-х чисел
                IP ip = std::make_tuple(
                    std::stoi(ip_parts[0]),
                    std::stoi(ip_parts[1]),
                    std::stoi(ip_parts[2]),
                    std::stoi(ip_parts[3])
                );
                ip_pool.push_back(ip);
            }
        }
        input_file.close();

        // Сортировка по убыванию
        // ИСПОЛЬЗОВАНИЕ lambda: лямбда-функция для сравнения кортежей
        // (Кортежи в C++ сравниваются лексикографически "из коробки" через оператор >)
        std::sort(ip_pool.begin(), ip_pool.end(), [](const IP& a, const IP& b) {
            return a > b;
        });

        std::cout << "All IPs (sorted):" << std::endl;
        printVector(ip_pool);

        std::vector<IP> ansVec;

        // 1. Выборка IP, начинающихся с "1"
        // ИСПОЛЬЗОВАНИЕ auto + lambda + алгоритм std::copy_if
        std::copy_if(ip_pool.begin(), ip_pool.end(), std::back_inserter(ansVec), 
            [](const IP& ip) {
                return std::get<0>(ip) == 1; // Проверяем первый байт кортежа
            });
        
        std::cout << "Starts with 1:" << std::endl;
        printVector(ansVec);
        ansVec.clear();

        // 2. Выборка IP, где первый байт "46", а второй "70"
        std::copy_if(ip_pool.begin(), ip_pool.end(), std::back_inserter(ansVec), 
            [](const IP& ip) {
                return std::get<0>(ip) == 46 && std::get<1>(ip) == 70;
            });

        std::cout << "Starts with 46.70:" << std::endl;
        printVector(ansVec);
        ansVec.clear();

        // 3. Выборка IP, где встречается "46" в любом байте
        std::copy_if(ip_pool.begin(), ip_pool.end(), std::back_inserter(ansVec), 
            [](const IP& ip) {
                // Проверяем все 4 элемента кортежа
                return std::get<0>(ip) == 46 || 
                       std::get<1>(ip) == 46 || 
                       std::get<2>(ip) == 46 || 
                       std::get<3>(ip) == 46;
            });

        std::cout << "Contains 46:" << std::endl;
        printVector(ansVec);

    } catch (const std::exception &e) {
        std::cerr << "Exception: " << e.what() << std::endl;
    }

    return 0;
}