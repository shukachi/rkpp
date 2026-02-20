#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <utility>
#include <set>
#include <algorithm>

// Используем псевдоним для сложного типа данных для улучшения читаемости
using HotelData = std::map<std::string, std::vector<std::pair<std::string, int>>>;

// --- Функции для обработки запросов ---

// Обработка запроса типа 1: поиск отелей по городу
void handleQuery1(const std::string& city, const HotelData& data) {
    std::cout << "\n--- Запрос 1: информация об отелях в городе \"" << city << "\" ---\n";
    auto it = data.find(city);
    if (it != data.end()) {
        const auto& hotels = it->second;
        if (hotels.empty()) {
            std::cout << "В городе \"" << city << "\" отели не найдены.\n";
        } else {
            for (const auto& hotel_pair : hotels) {
                std::cout << "  - Отель: \"" << hotel_pair.first << "\", Звезд: " << hotel_pair.second << "\n";
            }
        }
    } else {
        std::cout << "Город \"" << city << "\" не найден в базе данных.\n";
    }
}

// Обработка запроса типа 2: подсчет городов с отелем по названию
void handleQuery2(const std::string& hotelName, const HotelData& data) {
    std::cout << "\n--- Запрос 2: количество городов с отелем \"" << hotelName << "\" ---\n";
    
    // Используем алгоритм std::count_if для подсчета
    long count = std::count_if(data.begin(), data.end(),
        // Лямбда-функция, которая будет предикатом для подсчета
        [&hotelName](const auto& city_pair) {
            const auto& hotels = city_pair.second; // Вектор отелей для текущего города
            // Используем алгоритм std::any_of, чтобы проверить, есть ли в векторе отель с нужным названием
            return std::any_of(hotels.begin(), hotels.end(),
                [&hotelName](const auto& hotel_pair) {
                    return hotel_pair.first == hotelName;
                });
        });

    if (count > 0) {
        std::cout << "Отель с названием \"" << hotelName << "\" найден в " << count << " городах.\n";
    } else {
        std::cout << "Отель с названием \"" << hotelName << "\" не найден ни в одном городе.\n";
    }
}

// Обработка запроса типа 3: вывод всех уникальных пар <город, количество звезд>
void handleQuery3(const HotelData& data) {
    std::cout << "\n--- Запрос 3: все уникальные пары <город, количество звезд> ---\n";
    
    // Используем std::set для автоматического отсеивания дубликатов
    std::set<std::pair<std::string, int>> distinct_pairs;

    // Проходим по всей базе данных
    for (const auto& city_pair : data) {
        const std::string& city = city_pair.first;
        const auto& hotels = city_pair.second;
        for (const auto& hotel_pair : hotels) {
            distinct_pairs.insert({city, hotel_pair.second});
        }
    }

    if (distinct_pairs.empty()) {
        std::cout << "Нет данных для отображения.\n";
    } else {
        for (const auto& pair : distinct_pairs) {
            std::cout << "  - Город: " << pair.first << ", Звезд: " << pair.second << "\n";
        }
    }
}


int main() {
    // Для корректного отображения кириллицы в консоли Windows
    #ifdef _WIN32
        system("chcp 65001 > nul");
    #endif

    HotelData hotel_data;
    std::string data_filename = "DATA.TXT";
    std::ifstream data_file(data_filename);

    if (!data_file) {
        std::cerr << "Ошибка: не удалось открыть файл данных " << data_filename << std::endl;
        return 1;
    }

    // 1. Чтение данных из файла DATA.TXT
    std::string line;
    while (std::getline(data_file, line)) {
        std::stringstream ss(line);
        std::string city, hotel_name, stars_str;

        if (std::getline(ss, city, ';') && std::getline(ss, hotel_name, ';') && std::getline(ss, stars_str)) {
            try {
                int stars = std::stoi(stars_str);
                hotel_data[city].push_back({hotel_name, stars});
            } catch (const std::exception& e) {
                std::cerr << "Ошибка преобразования количества звезд в строке: " << line << " -> " << e.what() << std::endl;
            }
        }
    }
    data_file.close();
    std::cout << "Данные из " << data_filename << " успешно загружены.\n";

    // 2. Обработка файла запросов QUERY.TXT
    std::string query_filename = "QUERY.TXT";
    std::ifstream query_file(query_filename);

    if (!query_file) {
        std::cerr << "Ошибка: не удалось открыть файл запросов " << query_filename << std::endl;
        return 1;
    }

    std::cout << "\n--- ОБРАБОТКА ЗАПРОСОВ ИЗ " << query_filename << " ---\n";
    while (std::getline(query_file, line)) {
        if (line.empty()) continue;

        char query_type = line[0];
        std::string query_arg;
        
        // Отделяем аргумент запроса, если он есть
        size_t colon_pos = line.find(':');
        if (colon_pos != std::string::npos) {
            query_arg = line.substr(colon_pos + 1);
        }

        switch (query_type) {
            case '1':
                handleQuery1(query_arg, hotel_data);
                break;
            case '2':
                handleQuery2(query_arg, hotel_data);
                break;
            case '3':
                handleQuery3(hotel_data);
                break;
            default:
                std::cerr << "Неизвестный тип запроса в строке: " << line << std::endl;
                break;
        }
    }
    query_file.close();

    return 0;
}
