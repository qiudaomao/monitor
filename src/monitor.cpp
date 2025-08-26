#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <regex>
#include <chrono>
#include <thread>
#include <iomanip>
#include <time.h>

struct MetricConfig {
    std::string name;
    std::string path;
    std::string pattern;
    int match;
    std::ifstream file;
    std::regex regex_pattern;
};

struct Config {
    int interval;
    std::vector<MetricConfig> metrics;
};

std::map<std::string, std::map<std::string, std::string>> parseINI(const std::string& filename) {
    std::map<std::string, std::map<std::string, std::string>> ini;
    std::ifstream file(filename);
    std::string line, section;
    
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open config file: " << filename << std::endl;
        return ini;
    }
    
    while (std::getline(file, line)) {
        line.erase(0, line.find_first_not_of(" \t"));
        line.erase(line.find_last_not_of(" \t") + 1);
        
        if (line.empty() || line[0] == '#' || line[0] == ';') continue;
        
        if (line[0] == '[' && line.back() == ']') {
            section = line.substr(1, line.length() - 2);
        } else {
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                key.erase(key.find_last_not_of(" \t") + 1);
                value.erase(0, value.find_first_not_of(" \t"));
                ini[section][key] = value;
            }
        }
    }
    
    return ini;
}

Config loadConfig(const std::string& filename) {
    Config config;
    auto ini = parseINI(filename);
    
    config.interval = std::stoi(ini["common"]["interval"]);
    
    for (const auto& section : ini) {
        if (section.first != "common") {
            MetricConfig metric;
            metric.name = section.first;
            metric.path = section.second.at("path");
            metric.pattern = section.second.at("pattern");
            metric.match = std::stoi(section.second.at("match"));
            metric.file.open(metric.path);
            if (!metric.file.is_open()) {
                std::cerr << "Warning: Cannot open " << metric.path << std::endl;
            }
            metric.regex_pattern = std::regex(metric.pattern);
            config.metrics.push_back(std::move(metric));
        }
    }
    
    return config;
}

std::string readMetric(MetricConfig& metric) {
    if (!metric.file.is_open()) {
        return "Error";
    }
    
    metric.file.clear();
    metric.file.seekg(0, std::ios::beg);
    
    std::string line;
    std::smatch match;
    int currentMatch = 0;
    
    while (std::getline(metric.file, line)) {
        if (std::regex_search(line, match, metric.regex_pattern)) {
            if (currentMatch == metric.match) {
                return match[1].str();
            }
            currentMatch++;
        }
    }
    
    return "N/A";
}

double getUptime() {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) == 0) {
        return ts.tv_sec + ts.tv_nsec / 1000000000.0;
    }
    return 0.0;
}

int main(int argc, char *argv[]) {
    Config config;
    try {
        config = loadConfig("config.ini");
        
        std::cout << std::fixed << std::setw(12) << "Uptime";
        for (const auto& metric : config.metrics) {
            std::cout << " " << std::right << std::setw(12) << metric.name;
        }
        std::cout << std::endl;
        
        while (true) {
            double uptime = getUptime();
            std::cout << std::fixed << std::setprecision(6) << std::setw(12) << uptime;
            
            for (auto& metric : config.metrics) {
                std::string value = readMetric(metric);
                std::cout << " " << std::right << std::setw(12) << value;
            }
            std::cout << std::endl;
            
            std::this_thread::sleep_for(std::chrono::milliseconds(config.interval));
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        for (auto& metric : config.metrics) {
            if (metric.file.is_open()) {
                metric.file.close();
            }
        }
        return 1;
    }
    
    for (auto& metric : config.metrics) {
        if (metric.file.is_open()) {
            metric.file.close();
        }
    }
    
    return 0;
}
