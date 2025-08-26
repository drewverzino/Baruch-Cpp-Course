// TestNormal.cpp
//
// First program test the Boost statistics library.
//
// Look at the Normal distribution because it is important.
// And gamma distribution
//
// 2008-6-27 DD initial code
// 2011-11-9 DD for QN course
//
// (C) Datasim Education BV 2009-2011
//

#include <boost/math/distributions/normal.hpp>
#include <boost/math/distributions/gamma.hpp>
#include <boost/math/distributions/exponential.hpp>
#include <boost/math/distributions/poisson.hpp>
#include <boost/math/distributions.hpp> // For non-member functions of distributions

#include <vector>
#include <iostream>
using namespace std;

int main()
{
    using namespace boost::math;

    // Exponential distribution
    double scaleParameter = 0.5;
    exponential_distribution<> myExponential(scaleParameter);

    cout << "Mean: " << mean(myExponential)
         << ", standard deviation: " << standard_deviation(myExponential) << endl;

    double x = 1.5;
    cout << "pdf: " << pdf(myExponential, x) << endl;
    cout << "cdf: " << cdf(myExponential, x) << endl;

    cout.precision(10);
    cout << "\n***exponential distribution: \n";
    cout << "mean: " << mean(myExponential) << endl;
    cout << "variance: " << variance(myExponential) << endl;
    cout << "median: " << median(myExponential) << endl;
    cout << "mode: " << mode(myExponential) << endl;
    cout << "hazard: " << hazard(myExponential, x) << endl;

    // Poisson distribution
	cout << "\n***poisson distribution: \n";
    double meanVal = 3.0;
    poisson_distribution<double> myPoisson(meanVal);

    double val = 4.0;
    cout << endl << "pdf: " << pdf(myPoisson, val) << endl;
    cout << "cdf: " << cdf(myPoisson, val) << endl;

    vector<double> pdfList;
    vector<double> cdfList;

    double start = 0.0;
    double end = 10.0;
    long N = 30; // Number of subdivisions

    val = 0.0;
    double h = (end - start) / double(N);

    for (long j = 1; j <= N; ++j)
    {
        pdfList.push_back(pdf(myPoisson, val));
        cdfList.push_back(cdf(myPoisson, val));
        val += h;
    }

    for (long j = 0; j < pdfList.size(); ++j)
    {
        cout << pdfList[j] << ", ";
    }

    cout << "***" << endl;

    for (long j = 0; j < cdfList.size(); ++j)
    {
        cout << cdfList[j] << ", ";
    }

    return 0;
}
