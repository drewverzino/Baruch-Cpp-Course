	// TestBSPDE1.cpp
	//
	// Testing 1 factor BS model + extracting per-batch metrics.
	//
	// (C) Datasim Education BV 2005-2011
	//

#include "FDMDirector.hpp"
#include "ExcelDriverMac.hpp"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>
using namespace std;

enum OptionType { Put, Call };

namespace BS {
	double sig=0.3, K=65.0, T=0.25, r=0.08, D=0.0, Smax=5.0*65.0;
	enum OptionType Type=Call;
	
		// PDE: V_t = σ V_xx + μ V_x + b V + f  (S-form)
	double mySigma(double x,double){ return 0.5*(sig*sig)*x*x; }
	double myMu(double x,double){ return (r-D)*x; }
	double myB(double,double){ return -r; }
	double myF(double,double){ return 0.0; }
	
		// Boundaries
	double myBCL(double t){ return (Type==Call)? 0.0 : K*std::exp(-r*t); }
		// Call asymptote (FIXED): V(Smax,t) ≈ Smax − K e^{−rt}
	double myBCR(double t){ return (Type==Call)? Smax - K*std::exp(-r*t) : 0.0; }
	
		// Payoff at t = T
	double myIC(double x){ return (Type==Call)? std::max(x-K,0.0) : std::max(K-x,0.0); }
}

	// ---- exact BS & linear interpolation ----
static inline double nCDF(double x){ return 0.5*std::erfc(-x/std::sqrt(2.0)); }
static double BSCall(double S,double K,double T,double r,double q,double sig){
	if(T<=0) return std::max(S-K,0.0);
	double vt=sig*std::sqrt(T), d1=(std::log(S/K)+(r-q+0.5*sig*sig)*T)/vt, d2=d1-vt;
	return S*std::exp(-q*T)*nCDF(d1) - K*std::exp(-r*T)*nCDF(d2);
}
static double BSPut(double S,double K,double T,double r,double q,double sig){
	if(T<=0) return std::max(K-S,0.0);
	double vt=sig*std::sqrt(T), d1=(std::log(S/K)+(r-q+0.5*sig*sig)*T)/vt, d2=d1-vt;
	return K*std::exp(-r*T)*nCDF(-d2) - S*std::exp(-q*T)*nCDF(-d1);
}
static double interpLinear(const std::vector<double>& xs,const std::vector<double>& ys,double x0){
	if(xs.empty()||xs.size()!=ys.size()) return std::numeric_limits<double>::quiet_NaN();
	if(x0<=xs.front()) return ys.front(); if(x0>=xs.back()) return ys.back();
	auto it=std::lower_bound(xs.begin(),xs.end(),x0); size_t idx=size_t(it-xs.begin());
	if(idx==0) return ys[0];
	size_t i0=idx-1; double xL=xs[i0], xR=xs[i0+1], w=(x0-xL)/(xR-xL);
	return (1.0-w)*ys[i0] + w*ys[i0+1];
}

	// ---- Excel (Mac) passthrough ----
void printInExcel(const std::vector<double>& x,
				  const std::list<std::string>& labels,
				  const std::list<std::vector<double>>& series,
				  const std::string& title="Title",
				  const std::string& xlab="X",
				  const std::string& ylab="Y")
{
	if(series.empty()) throw DatasimException("Empty series","printInExcel","no data");
	for(const auto& v: series) if(v.size()!=x.size())
		throw DatasimException("Size mismatch","printInExcel","X vs Y size");
	const std::string outDir="/Users/amv10802/documents/Baruch C++/homework/Level 9/9F/"; // your path
	ExcelDriverMac& excel=ExcelDriverMac::Instance(outDir);
	excel.MakeVisible(true);
	excel.CreateChart(x, labels, series, title, xlab, ylab);
}

	// Conservative explicit stability helper: N ≥ T*0.5*sig^2*J^2 / thetaMax
static int ensureStableN(int N_in,double T,int J,double sig,double thetaMax=0.45){
	double need = (T*0.5*sig*sig*double(J)*double(J))/thetaMax;
	int Nmin = int(std::ceil(need));
	return std::max(N_in, Nmin);
}

int main(){
	std::cout<<std::fixed<<std::setprecision(6);
	using std::setw; using namespace ParabolicIBVP;
	
		// Batches: (T,K,sig,r,D) and S0
	const std::vector<std::tuple<double,double,double,double,double>> batches = {
		{0.25, 65.0, 0.30, 0.08, 0.0},   // 1
		{1.0,  100.0,0.20, 0.00, 0.0},   // 2
		{1.0,  10.0, 0.50, 0.12, 0.0},   // 3
		{30.0, 100.0,0.30, 0.08, 0.0}    // 4
	};
	const std::vector<double> S0s = {60.0, 100.0, 5.0, 100.0};
	
		// Tuned per-batch domains & grids (only Batch 4 changed from your last run)
	const std::vector<double> SmaxList = {325.0, 300.0, 50.0, 800.0};   // Batch 4 domain further out
	std::vector<int>          Jlist    = {150,   280,   100,  1800};    // keep h small at larger Smax
	std::vector<int>          Nlist    = {400000,900000,500000,12000000}; // scale N ~ J^2 (stability)
	
	std::cout<<"=========================================\n";
	std::cout<<"European Option Test - Batches 1 to 4\nMac Compatible Version\n";
	std::cout<<"=========================================\n\n";
	std::cout<<"Batch Parameters:\n";
	std::cout<<"Batch 1: T=0.25, K=65,  sig=0.30, r=0.08, D=0.0, S0=60\n";
	std::cout<<"Batch 2: T=1.0,  K=100, sig=0.20, r=0.00, D=0.0, S0=100\n";
	std::cout<<"Batch 3: T=1.0,  K=10,  sig=0.50, r=0.12, D=0.0, S0=5\n";
	std::cout<<"Batch 4: T=30.0, K=100, sig=0.30, r=0.08, D=0.0, S0=100\n\n";
	
		// PDE callbacks
	sigma=BS::mySigma; mu=BS::myMu; b=BS::myB; f=BS::myF; BCL=BS::myBCL; BCR=BS::myBCR; IC=BS::myIC;
	
	std::cout<<"Batch | Type |   J |        N |   Smax |       h |        k |      k/h^2 |    S0 |  V_FDM(S0,0) |    Exact |   AbsErr\n";
	std::cout<<"------------------------------------------------------------------------------------------------------------------------\n";
	
	for(size_t i=0;i<batches.size();++i){
		BS::T   = std::get<0>(batches[i]);
		BS::K   = std::get<1>(batches[i]);
		BS::sig = std::get<2>(batches[i]);
		BS::r   = std::get<3>(batches[i]);
		BS::D   = std::get<4>(batches[i]);
		BS::Smax = SmaxList[i];
		
		double S0 = S0s[i];
		int J = Jlist[i];
		int N = ensureStableN(Nlist[i], BS::T, J, BS::sig, 0.45);
		
		double h = BS::Smax/double(J);
		double k = BS::T/double(N);
		double ratio = k/(h*h);
		
		std::stringstream ss; ss<< (i+1); std::string bstr=ss.str();
		std::list<std::string> labels; labels.push_back("Batch "+bstr+" Call"); labels.push_back("Batch "+bstr+" Put");
		std::list<std::vector<double>> series;
		
			// CALL
		BS::Type=Call;
		FDMDirector fdirC(BS::Smax, BS::T, J, N); fdirC.doit();
		const auto& xC = fdirC.xarr; const auto vC = fdirC.current(); series.push_back(vC);
		double vC_S0 = interpLinear(xC, vC, S0);
		double vC_ex = BSCall(S0, BS::K, BS::T, BS::r, BS::D, BS::sig);
		double eC = std::fabs(vC_S0 - vC_ex);
		
		std::cout<<setw(5)<<(i+1)<<" | "<<setw(4)<<"Call"<<" | "<<setw(3)<<J<<" | "
		<<setw(8)<<N<<" | "<<setw(6)<<BS::Smax<<" | "<<setw(7)<<h<<" | "
		<<setw(10)<<std::scientific<<k<<std::defaultfloat<<" | "
		<<setw(12)<<std::scientific<<ratio<<std::defaultfloat<<" | "
		<<setw(6)<<S0<<" | "<<setw(13)<<vC_S0<<" | "<<setw(8)<<vC_ex<<" | "<<setw(8)<<eC<<"\n";
		
			// PUT
		BS::Type=Put;
		FDMDirector fdirP(BS::Smax, BS::T, J, N); fdirP.doit();
		const auto& xP = fdirP.xarr; const auto vP = fdirP.current(); series.push_back(vP);
		double vP_S0 = interpLinear(xP, vP, S0);
		double vP_ex = BSPut(S0, BS::K, BS::T, BS::r, BS::D, BS::sig);
		double eP = std::fabs(vP_S0 - vP_ex);
		
		std::cout<<setw(5)<<(i+1)<<" | "<<setw(4)<<"Put" <<" | "<<setw(3)<<J<<" | "
		<<setw(8)<<N<<" | "<<setw(6)<<BS::Smax<<" | "<<setw(7)<<h<<" | "
		<<setw(10)<<std::scientific<<k<<std::defaultfloat<<" | "
		<<setw(12)<<std::scientific<<ratio<<std::defaultfloat<<" | "
		<<setw(6)<<S0<<" | "<<setw(13)<<vP_S0<<" | "<<setw(8)<<vP_ex<<" | "<<setw(8)<<eP<<"\n";
		
			// Excel chart (unchanged)
		try{
			printInExcel(fdirC.xarr, labels, series, "Graph of Batch "+bstr, "Underlying Value", "Option Price");
		} catch(DatasimException& e){ std::cout<<"  Excel output error:\n"; e.print(); }
		
			// Optional: per-batch metrics CSV
		const std::string outDir="/Users/amv10802/documents/Baruch C++/homework/Level 9/9F/";
		std::ofstream m(outDir+"batch_"+bstr+"_metrics.csv");
		if(m){
			m<<"Batch,Type,J,N,Smax,h,k,k_over_h2,S0,VFDM_S0,Exact,AbsErr\n";
			m<<(i+1)<<",Call,"<<J<<","<<N<<","<<BS::Smax<<","<<h<<","<<k<<","<<ratio<<","<<S0<<","<<vC_S0<<","<<vC_ex<<","<<eC<<"\n";
			m<<(i+1)<<",Put," <<J<<","<<N<<","<<BS::Smax<<","<<h<<","<<k<<","<<ratio<<","<<S0<<","<<vP_S0<<","<<vP_ex<<","<<eP<<"\n";
		}
	}
	
	std::cout<<"=========================================\nAll batches completed successfully!\n";
	std::cout<<"Metrics CSV files (one per batch) written next to charts.\n=========================================\n";
	return 0;
}
