// Курсовой проект «Парсер INI-файлов».cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//


#include <iostream>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <string>
#include <algorithm>
#include <stdexcept>

class ini_parser
{
private:
    std::unordered_map<std::string, std::unordered_map<std::string, std::string>> data_;
    std::string current_section;

public:
    ini_parser(const std::string& filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
        {
            throw std::runtime_error("Cannot open file: " + filename);
        }

        std::string line;
        int line_number = 0;

        while (std::getline(file, line))
        {
            ++line_number;
            size_t i = 0;

    
            while (i < line.size() && (line[i] == ' ' || line[i] == '\t'))
            {
                ++i;
            }

          
            if (i == line.size())
            {
                continue;
            }

            if (line[i] == ';')
            {
                continue;
            }

            if (line[i] == '[')
            {
                size_t end = line.find(']', i);
                if (end == std::string::npos)
                {
                    throw std::runtime_error("Line " + std::to_string(line_number) +
                        ": missing closing ']' in section definition");
                }
                std::string section_name = line.substr(i + 1, end - i - 1);

             
                size_t last = section_name.find_last_not_of(" \t");
                if (last != std::string::npos)
                {
                    section_name.erase(last + 1);
                }
                else
                {
                    section_name.clear();  
                }

                current_section = section_name;
      
                if (data_.find(current_section) == data_.end())
                {
                    data_.emplace(current_section, std::unordered_map<std::string, std::string>{});
                }
                continue;
            }
            size_t eq_pos = line.find('=', i);
            if (eq_pos == std::string::npos)
            {
                throw std::runtime_error("Line " + std::to_string(line_number) +
                    ": invalid line (no '=' found)");
            }

            std::string key = line.substr(i, eq_pos - i);
        
            key.erase(0, key.find_first_not_of(" \t"));
            key.erase(key.find_last_not_of(" \t") + 1);
            if (key.empty())
            {
                throw std::runtime_error("Line " + std::to_string(line_number) +
                    ": empty variable name");
            }

       
            size_t val_start = line.find_first_not_of(" \t", eq_pos + 1);
            std::string value;
            if (val_start != std::string::npos)
            {
                size_t comment = line.find(';', val_start);
                if (comment != std::string::npos)
                {
                    value = line.substr(val_start, comment - val_start);
                }
                else
                {
                    value = line.substr(val_start);
                }

            
                size_t value_last = value.find_last_not_of(" \t");
                if (value_last != std::string::npos)
                {
                    value.erase(value_last + 1);
                }
            }
           
            data_[current_section][key] = value;
        }
    }

    template<typename T>
    T get_value(const std::string& full_key) const
    {
        size_t dot_pos = full_key.find('.');
        if (dot_pos == std::string::npos)
        {
            throw std::invalid_argument("Missing dot in key: " + full_key);
        }

        std::string section = full_key.substr(0, dot_pos);
        std::string key = full_key.substr(dot_pos + 1);

        auto sec_it = data_.find(section);
        if (sec_it == data_.end())
        {
            throw std::out_of_range("Section not found: " + section);
        }

        auto val_it = sec_it->second.find(key);
        if (val_it == sec_it->second.end())
        {
           
            std::string hint;
            if (sec_it->second.empty())
            {
                hint = " (section '" + section + "' is empty)";
            }
            else
            {
                hint = " Available keys in section '" + section + "': ";
                for (auto it = sec_it->second.begin(); it != sec_it->second.end(); ++it)
                {
                    if (it != sec_it->second.begin())
                    {
                        hint += ", ";
                    }
                    hint += it->first;
                }
            }
            throw std::out_of_range("Key not found: '" + key + "' in section '" + section + "'." + hint);
        }

        return convert_string<T>(val_it->second);
    }
private:
    template<typename T>
    T convert_string(const std::string& str) const
    {
        T result;
        std::istringstream ss(str);
        ss >> result;
        if (ss.fail() || !ss.eof())
        {
            throw std::runtime_error("Conversion failed for value: '" + str + "'");
        }
        return result;
    }
};

template<>
inline std::string ini_parser::convert_string<std::string>(const std::string& str) const
{
    return str;
}


template<>
inline bool ini_parser::convert_string<bool>(const std::string& str) const
{
    std::string lower = str;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    if (lower == "true" || lower == "1" || lower == "yes" || lower == "on")
    {
        return true;
    }
    if (lower == "false" || lower == "0" || lower == "no" || lower == "off")
    {
        return false;
    }
    throw std::runtime_error("Cannot convert to bool: " + str);
}


int main() {
    try 
    {
        ini_parser parser("Пример структуры INI-файла.txt");

        double v1 = parser.get_value<double>("Section1.var1");      
        std::string v2 = parser.get_value<std::string>("Section1.var2"); 
        std::string v3 = parser.get_value<std::string>("Section1.var3"); 

        std::cout << "Section1.var1 = " << v1 << std::endl;
        std::cout << "Section1.var2 = " << v2 << std::endl;
        std::cout << "Section1.var3 = " << v3 << std::endl;

        int iv1 = parser.get_value<int>("Section2.var1");         
        std::string sv2 = parser.get_value<std::string>("Section2.var2"); 

       
        std::string mode = parser.get_value<std::string>("Section4.Mode"); 
        std::string vid = parser.get_value<std::string>("Section4.Vid");   

        std::cout << "Section4.Mode = '" << mode << "' (empty)" << std::endl;

        
         auto x = parser.get_value<int>("Section3.anything");

    }
    catch (const std::exception& e) 
    {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    return 0;
}
