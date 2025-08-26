//
//  ExcelDriverMac.cpp
//  9E
//
//  Created by Andrew Verzino on 7/25/25.
//

#include "ExcelDriverMac.hpp"

ExcelDriverMac::ExcelDriverMac(const std::string& outputDir) 
    : outputDirectory(outputDir), chartCounter(1), isVisible(false)
{
    // Create output directory if it doesn't exist
    std::string command = "mkdir -p " + outputDirectory;
    system(command.c_str());
}

ExcelDriverMac::~ExcelDriverMac()
{
}

ExcelDriverMac& ExcelDriverMac::Instance(std::string output_directory)
{
    static ExcelDriverMac singleton(output_directory);
    return singleton;
}

void ExcelDriverMac::WriteCSVFile(const std::string& filename, 
                                  const std::vector<double>& x,
                                  const std::list<std::string>& labels,
                                  const std::list<std::vector<double>>& vectorList)
{
    std::ofstream file(filename);
    if (!file.is_open())
    {
        throw DatasimException("Cannot create CSV file", "WriteCSVFile", filename);
    }
    
    // Write header
    file << "X";
    for (const auto& label : labels)
    {
        file << "," << label;
    }
    file << "\n";
    
    // Write data
    auto vectorIt = vectorList.begin();
    for (std::size_t i = 0; i < x.size(); ++i)
    {
        file << x[i];
        
        vectorIt = vectorList.begin();
        for (const auto& vec : vectorList)
        {
            file << "," << vec[i];
        }
        file << "\n";
    }
    
    file.close();
}

bool ExcelDriverMac::ExecuteAppleScript(const std::string& script)
{
    std::string tempFile = "/tmp/excel_script.scpt";
    std::ofstream scriptFile(tempFile);
    scriptFile << script;
    scriptFile.close();
    
    std::string command = "osascript " + tempFile;
    int result = system(command.c_str());
    
    // Clean up
    remove(tempFile.c_str());
    
    return result == 0;
}

void ExcelDriverMac::CreateExcelChart(const std::string& csvFile, 
                                      const std::string& chartTitle,
                                      const std::string& xTitle,
                                      const std::string& yTitle)
{
    // Simplified approach: just open the CSV file in Excel
    // User can then manually create charts or we can use a simpler automation
    
    if (isVisible)
    {
        std::cout << "Opening CSV file in Excel..." << std::endl;
        
        // Try Excel first
        std::string excelScript = 
            "tell application \"Microsoft Excel\"\n"
            "    activate\n"
            "    try\n"
            "        open POSIX file \"" + csvFile + "\"\n"
            "    on error\n"
            "        display dialog \"Could not open file in Excel\"\n"
            "    end try\n"
            "end tell\n";
        
        bool success = ExecuteAppleScript(excelScript);
        
        if (!success)
        {
            // Fallback: try Numbers
            std::cout << "Excel failed, trying Numbers..." << std::endl;
            std::string numbersScript = 
                "tell application \"Numbers\"\n"
                "    activate\n"
                "    try\n"
                "        open POSIX file \"" + csvFile + "\"\n"
                "    on error\n"
                "        display dialog \"Could not open file in Numbers\"\n"
                "    end try\n"
                "end tell\n";
            
            success = ExecuteAppleScript(numbersScript);
            
            if (!success)
            {
                // Final fallback: open with default app
                std::cout << "Automation failed, opening with default application..." << std::endl;
                std::string command = "open \"" + csvFile + "\"";
                system(command.c_str());
            }
        }
        
        std::cout << "To create charts manually:" << std::endl;
        std::cout << "1. Select all data (Cmd+A)" << std::endl;
        std::cout << "2. Insert > Charts > Line Chart or Scatter Plot" << std::endl;
        std::cout << "3. Customize chart title: " << chartTitle << std::endl;
        std::cout << "4. Set axis labels: X-axis = " << xTitle << ", Y-axis = " << yTitle << std::endl;
    }
}

void ExcelDriverMac::CreateChart(const std::vector<double>& x, 
                                 const std::list<std::string>& labels, 
                                 const std::list<std::vector<double>>& vectorList, 
                                 const std::string& chartTitle, 
                                 const std::string& xTitle, 
                                 const std::string& yTitle)
{
    std::string filename = outputDirectory + "chart_" + std::to_string(chartCounter++) + ".csv";
    
    WriteCSVFile(filename, x, labels, vectorList);
    
    std::cout << "Chart data written to: " << filename << std::endl;
    std::cout << "Chart: " << chartTitle << " (X: " << xTitle << ", Y: " << yTitle << ")" << std::endl;
    
    if (isVisible)
    {
        CreateExcelChart(filename, chartTitle, xTitle, yTitle);
    }
}

void ExcelDriverMac::CreateChart(const std::vector<double>& x, 
                                 const std::vector<double>& y, 
                                 const std::string& chartTitle, 
                                 const std::string& xTitle, 
                                 const std::string& yTitle)
{
    std::list<std::vector<double>> functions;
    functions.push_back(y);
    std::list<std::string> labels;
    labels.push_back(chartTitle);
    
    CreateChart(x, labels, functions, chartTitle, xTitle, yTitle);
}

void ExcelDriverMac::MakeVisible(bool b)
{
    isVisible = b;
    if (b)
    {
        std::cout << "Excel visibility enabled. CSV files will be opened automatically." << std::endl;
        std::cout << "Note: For automatic chart creation, manually select data and insert chart in Excel." << std::endl;
    }
    else
    {
        std::cout << "Excel visibility disabled. Only CSV files will be generated." << std::endl;
    }
}

template <typename Matrix>
void ExcelDriverMac::AddMatrix(const Matrix& matrix, const std::string& name)
{
    std::string filename = outputDirectory + name + "_matrix.csv";
    std::ofstream file(filename);
    
    if (!file.is_open())
    {
        throw DatasimException("Cannot create matrix CSV file", "AddMatrix", filename);
    }
    
    // Write matrix data
    for (std::size_t i = 0; i < matrix.size1(); ++i)
    {
        for (std::size_t j = 0; j < matrix.size2(); ++j)
        {
            if (j > 0) file << ",";
            file << matrix(i, j);
        }
        file << "\n";
    }
    
    file.close();
    std::cout << "Matrix data written to: " << filename << std::endl;
}

template <typename Matrix>
void ExcelDriverMac::AddVector(const std::vector<double>& vec, const std::string& name)
{
    std::string filename = outputDirectory + name + "_vector.csv";
    std::ofstream file(filename);
    
    if (!file.is_open())
    {
        throw DatasimException("Cannot create vector CSV file", "AddVector", filename);
    }
    
    for (const auto& value : vec)
    {
        file << value << "\n";
    }
    
    file.close();
    std::cout << "Vector data written to: " << filename << std::endl;
}

// Convenience function for single chart (maintains original interface)
void printOneExcel(const std::vector<double>& x,						
                   const std::vector<double>& functionResult,
                   const std::string& title = std::string("Title"), 
                   const std::string& horizontal = std::string("X"), 
                   const std::string& vertical = std::string("Y"),
                   const std::string& legend = std::string("Y")) 
{
    if (x.size() != functionResult.size())
    {
        std::string tmp = std::string("Sizes of vectors are X, Y: ") + 
                         getString(x.size()) + std::string(", ") + 
                         getString(functionResult.size());
        
        throw DatasimException(std::string("Size mismatch of two vectors"), 
                              std::string("PrintOneExcel"), tmp);
    }
    
    std::cout << "Starting Excel (Mac version)\n";
    
    ExcelDriverMac& excel = ExcelDriverMac::Instance("/Users/amv10802/documents/Baruch C++/homework/Level 9/9F/");
    excel.MakeVisible(true);
    
    std::list<std::string> legendList; 
    legendList.push_back(legend);
    std::list<std::vector<double>> functionResultList; 
    functionResultList.push_back(functionResult);
    
    excel.CreateChart(x, legendList, functionResultList, title, horizontal, vertical);
}

