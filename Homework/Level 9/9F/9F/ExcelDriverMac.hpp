//
//  ExcelDriverMac.hpp
//  9E
//
//  Created by Andrew Verzino on 7/25/25.
//

#ifndef ExcelDriverMac_hpp
#define ExcelDriverMac_hpp

#include "DatasimException.hpp"
#include "StringConversions.hpp"
#include <list>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <cstdlib>

// Mac-compatible Excel driver class
class ExcelDriverMac
{
private:
    std::string outputDirectory;
    int chartCounter;
    bool isVisible;
    
    // Helper function to write CSV files
    void WriteCSVFile(const std::string& filename, 
                      const std::vector<double>& x,
                      const std::list<std::string>& labels,
                      const std::list<std::vector<double>>& vectorList);
    
    // Execute AppleScript command
    bool ExecuteAppleScript(const std::string& script);
    
    // Create chart using AppleScript (if Excel is available)
    void CreateExcelChart(const std::string& csvFile, 
                          const std::string& chartTitle,
                          const std::string& xTitle,
                          const std::string& yTitle);

public:
    ExcelDriverMac(const std::string& outputDir = "./excel_output/");
    virtual ~ExcelDriverMac();
    
    // Singleton pattern
    static ExcelDriverMac& Instance(std::string output_directory);
    
    // Create chart with multiple functions
    void CreateChart(const std::vector<double>& x, 
                     const std::list<std::string>& labels, 
                     const std::list<std::vector<double>>& vectorList, 
                     const std::string& chartTitle, 
                     const std::string& xTitle = "X", 
                     const std::string& yTitle = "Y");
    
    // Create chart with single function
    void CreateChart(const std::vector<double>& x, 
                     const std::vector<double>& y, 
                     const std::string& chartTitle, 
                     const std::string& xTitle = "X", 
                     const std::string& yTitle = "Y");
    
    void MakeVisible(bool b);
    
    // Matrix and vector output to CSV
    template <typename Matrix>
    void AddMatrix(const Matrix& matrix, 
                   const std::string& name = std::string("Matrix"));
    
    template <typename Matrix>
    void AddVector(const std::vector<double>& vec, 
                   const std::string& name = std::string("Vector"));
};

void printOneExcel(
				   const std::vector<double>& x,
				   const std::vector<double>& y,
				   const std::string& chartName,
				   const std::string& xAxisTitle,
				   const std::string& yAxisTitle,
				   const std::string& legend);

#endif /* ExcelDriverMac_hpp */
