//// TestMultiCurve.cpp
////
//// Displaying multiple curves on one Excel sheet.
////
//// Modification dates:
////
//// 2007-3-3 DD Kick-offs
//// ...
//// 2012-1-17 DD for QN
////
//// 2017-3-14 DD new version
////
//// (C) Datasim Education BV 2005-2017
////
//
//
//// #include "ExcelDriverLite.hpp"
//#include "ExcelDriverMac.hpp"
//#include "Utilities.hpp"
//
//#include <cmath>
//#include <list>
//#include <string>
//#include <vector>
//
//
//int main()
//{
//    std::cout << "Mac Excel Driver - Multiple Curves Test\n";
//    
//    long N = 40;
//    
//    // Create abscissa x array
//    double A = 0.0; 
//    double B = 3.0;
//    auto x = CreateMesh(N, A, B);
//    
//    auto fun = [](double x) { return std::log(x+ 0.01); };
//    auto fun2 = [](double x) { return x*x; };
//    auto fun3= [](double x) { return x*x*x; };
//    auto fun4 = [](double x) { return std::exp(x); };
//    auto fun5 = [](double x) { return x; };
//    
//    auto vec1 = CreateDiscreteFunction<std::vector<double>>(x, fun);
//    auto vec2 = CreateDiscreteFunction<std::vector<double>>(x, fun2);
//    auto vec3 = CreateDiscreteFunction<std::vector<double>>(x, fun3);
//    auto vec4 = CreateDiscreteFunction<std::vector<double>>(x, fun4);
//    auto vec5 = CreateDiscreteFunction<std::vector<double>>(x, fun5);
//    
//    std::list<std::string> labels;
//    labels.push_back("log(x+0.01)");
//    labels.push_back("x^2");
//    labels.push_back("x^3");
//    labels.push_back("exp(x)");
//    labels.push_back("x");
//    
//    std::list<std::vector<double>> curves;
//    curves.push_back(vec1);
//    curves.push_back(vec2);
//    curves.push_back(vec3);
//    curves.push_back(vec4);
//    curves.push_back(vec5);
//    
//    std::cout << "Data has been created\n";
//    
//	ExcelDriverMac xl("/Users/amv10802/documents/Baruch C++/homework/Level 9/9E/MultiCurve/");
//    xl.MakeVisible(true);
//    xl.CreateChart(x, labels, curves, "Comparing Functions", "x", "y");
//    
//    return 0;
//}
