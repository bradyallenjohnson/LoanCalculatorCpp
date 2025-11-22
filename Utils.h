#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <map>

class SimpleParser {
private:
    std::map<std::string, std::string> args;
    
public:
    void parse(int argc, char** argv);
    bool has(const std::string& key) const;
    std::string get(const std::string& key, std::string defaultValue = "") const;
    double getDouble(const std::string& key, double defaultValue = 0.0) const;
    int getInt(const std::string& key, int defaultValue = 0) const;
};

void printUsage();

#endif