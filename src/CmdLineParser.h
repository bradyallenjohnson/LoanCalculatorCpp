#ifndef CMDLINEPARSER_H
#define CMDLINEPARSER_H

#include <iostream>
#include <string>
#include <vector>
#include <map>

class CmdLineOption {
public:
    virtual ~CmdLineOption() {}
    virtual std::string getArg() const = 0;
};

class CmdLineOptionFlag : public CmdLineOption {
private:
    std::string arg;
    std::string helpText;
    bool required;
    int valueKey;
    
public:
    CmdLineOptionFlag(const std::string &arg, const std::string &helpText, bool required, int valueKey)
        : arg(arg), helpText(helpText), required(required), valueKey(valueKey) {}
    
    std::string getArg() const override { return arg; }
    int getValueKey() const { return valueKey; }
};

class CmdLineOptionFloat : public CmdLineOption {
private:
    std::string arg;
    float value;
    
public:
    CmdLineOptionFloat(const std::string &arg, const std::string &helpText) 
        : arg(arg), value(0.0f) {}
    
    std::string getArg() const override { return arg; }
    float getValue() const { return value; }
    void setValue(float val) { value = val; }
};

class CmdLineOptionInt : public CmdLineOption {
private:
    std::string arg;
    int value;
    
public:
    CmdLineOptionInt(const std::string &arg, const std::string &helpText) 
        : arg(arg), value(0) {}
    
    std::string getArg() const override { return arg; }
    int getValue() const { return value; }
    void setValue(int val) { value = val; }
};

class CmdLineParser {
private:
    std::vector<CmdLineOption*> options;
    std::map<std::string, CmdLineOption*> optionMap;
    int minArgs;
    
public:
    CmdLineParser() : minArgs(0) {}
    ~CmdLineParser() {
        for (auto opt : options) delete opt;
    }
    
    void setMinNumberArgs(int min) { minArgs = min; }
    void setMainHelpText(const std::string &text) {}
    void setMainHelpTextEnd(const std::string &text) {}
    void setMutExclUsageText(const std::string &text) {}
    
    void addMutExclCmdLineOption(CmdLineOptionFlag *option) {
        options.push_back(option);
        optionMap[option->getArg()] = option;
    }
    
    void addCmdLineOption(CmdLineOption *option) {
        options.push_back(option);
        optionMap[option->getArg()] = option;
    }
    
    bool parseCmdLine(int argc, char **argv) {
        // Simple parsing - always return true for now
        for (int i = 1; i < argc; i++) {
            std::string arg = argv[i];
            if (optionMap.find(arg) != optionMap.end()) {
                // Set values for next arguments
                if (i + 1 < argc) {
                    auto nextArg = std::string(argv[i + 1]);
                    if (nextArg[0] != '-') {
                        if (auto floatOpt = dynamic_cast<CmdLineOptionFloat*>(optionMap[arg])) {
                            floatOpt->setValue(std::stof(nextArg));
                            i++;
                        } else if (auto intOpt = dynamic_cast<CmdLineOptionInt*>(optionMap[arg])) {
                            intOpt->setValue(std::stoi(nextArg));
                            i++;
                        }
                    }
                }
            }
        }
        return true;
    }
    
    void printUsage() {
        std::cout << "Loan Calculator Usage:" << std::endl;
        std::cout << "./calc -cp -a <amount> -i <interest> -n <months>" << std::endl;
    }
    
    CmdLineOption* getCmdLineOption(const std::string &arg) {
        if (optionMap.find(arg) != optionMap.end()) {
            return optionMap[arg];
        }
        return nullptr;
    }
    
    CmdLineOption* getMutExclOption() {
        // Return first option for simplicity
        if (!options.empty()) return options[0];
        return nullptr;
    }
};

#endif