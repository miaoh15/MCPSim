#include <iostream>
#include "TRandom.h"
#include "TRandom3.h"
#include "TMath.h"
#include "TF1.h"
#include <boost/math/special_functions/gamma.hpp>
#include "TSpline.h"
#include <fstream>

double CDF_true_secondary(double * x, double * par)
{
    // par[0] is rho;
    // par[1] is kappa
    double xx = x[0];
    double term1 = pow(par[1], par[0]);
    double term2 = boost::math::tgamma_lower(par[0], xx / par[1]);
    return term1 * term2;
}

int test()
{
    auto rr = new TRandom3();
    rr->SetSeed(16);
    std::cout << "Uniform random: \n";
    for(int i =0; i< 3; ++i)
    {
        std::cout << rr->Uniform() << std::endl;
    }
    auto ff = new TF1("ff", "TMath::Gaus(x, [0], [1], true)", -10, 10);
    ff->SetParameters(1, 1);
    std::cout << "Gauss random: \n";
    for(int i =0; i< 3; ++i)
    {
        std::cout << ff->GetRandom(rr) << std::endl;
    }

    
    return 0;
}

int test_sample()
{
    auto ff = new TF1("ff", CDF_true_secondary, 0, 1000, 2);
    ff->SetParameters(2, 3);
    std::cout << "CDF 1000 value: "  << ff->Eval(1000) << std::endl;
    ff->Draw();
    return 0;
}


double TrueSecondNoAngle(double *x, double *par)
{
    /*
    1. \delta_{t s}\left(E_{0}, \theta_{0}\right)=\hat{\delta}\left(\theta_{0}\right) D\left[E_{0} / \hat{E}\left(\theta_{0}\right)\right]
    2. D(x)=\frac{s x}{s-1+x^{s}}
    3. \hat{\delta}\left(\theta_{0}\right)=\hat{\delta}_{t s}\left[1+t_{1}\left(1-\cos ^{t_{2}} \theta_{0}\right)\right] \\
    4. \hat{E}\left(\theta_{0}\right)=\hat{E}_{t s}\left[1+t_{3}\left(1-\cos ^{t_{4}} \theta_{0}\right)\right]
    */
    //
    // par[0] is \delta_{ts}
    // par[1] is E_{ts}
    // par[2] is s
    double xx = x[0];
    double term1 = xx / par[1];
    return par[0] * par[2] * term1 / (par[2] - 1 + TMath::Power(term1, par[2]));
}

double Delta_Theta(double x, double delta_ts, double t1, double t2)
{
    return delta_ts * (1 + t1 * (1-TMath::Power(TMath::Cos(x), t2)));
}

double E_Theta(double x, double E_ts, double t3, double t4)
{
    return E_ts * ( 1+ t3*(1-TMath::Power(TMath::Cos(x), t4)));
}

double TrueSecond(double *x, double *par)
{
    /*
    1. \delta_{t s}\left(E_{0}, \theta_{0}\right)=\hat{\delta}\left(\theta_{0}\right) D\left[E_{0} / \hat{E}\left(\theta_{0}\right)\right]
    2. D(x)=\frac{s x}{s-1+x^{s}}
    3. \hat{\delta}\left(\theta_{0}\right)=\hat{\delta}_{t s}\left[1+t_{1}\left(1-\cos ^{t_{2}} \theta_{0}\right)\right] \\
    4. \hat{E}\left(\theta_{0}\right)=\hat{E}_{t s}\left[1+t_{3}\left(1-\cos ^{t_{4}} \theta_{0}\right)\right]
    */
    // par[0] is theta
    // par[1] is delta_ts
    // par[2] is E_ts
    // par[3] is s
    // par[4] is t1
    // par[5] is t2
    // par[6] is t3
    // par[7] is t4
    double delta_max = Delta_Theta(par[0],par[1], par[4], par[5]);
    double E_max = E_Theta(par[0], par[2], par[6], par[7]);
    double xx = x[0];
    double term1 = xx / E_max;
    return delta_max * par[3] * term1 / (par[3] - 1 + TMath::Power(term1, par[3]));
}

double Elastic(double *x, double *par)
{
    /*
    \delta_{e}\left(E_{0}, 0\right)=P_{1, e}(\infty)+\left[\hat{P}_{1, e}-P_{1, e}(\infty)\right] e^{-\left(\left|E_{0}-\hat{E}_{e}\right| / W\right)^{p} / p}
     */
    // par[0] is E_e
    // par[1] is W
    // par[2] is p
    // par[3] is P_{1,e}
    // par[4] is P_{1,2}(\infty)
    double xx = x[0];
    double term1 = -TMath::Power(TMath::Abs(xx - par[0])/par[1], par[2]) / par[2];
    return par[4] + (par[3] - par[4]) * TMath::Exp(term1);
}

double Rediff(double *x, double *par)
{
    /*
     \delta_{r}\left(E_{0}, 0\right)=P_{1, r}(\infty)\left[1-e^{-\left(E_{0} / E_{r}\right)^{r}}\right]
     */
    // par[0] is E_r
    // par[1] is r
    // par[2] is P_r
    double xx = x[0];
    return par[2] * (1 - TMath::Exp(-TMath::Power(xx/par[0], par[1])));
}

// sigmoid function
double Sigmoid(double L_D_ratio, double par1, double par2, double par3, double par4, double par5)
{
    // f(x) = a - \frac{b}{c+e^{-dx+f}}
    // the parameter in Latex f is C++ code parameter par5
    double term1 = par2/(par3 + TMath::Exp(-par4 * L_D_ratio + par5));
    return par1 - term1;
}

double RootTypeSigmoid(double * x, double * par)
{
    // f(x) = a - \frac{b}{c+e^{-dx+f}}
    // the parameter in Latex f is C++ code parameter par5
    double xx = x[0];
    double term1 = par[1]/(par[2] + TMath::Exp(-par[3] * xx + par[4]));
    return par[0] - term1;

}

int func()
{
    auto TrueSecYieldNoAngle = new TF1("TrueSecNoAngle", TrueSecondNoAngle, 0, 1500, 3);
    TrueSecYieldNoAngle->SetParameters(1.885, 276.8, 1.54);
    auto TrueSecYield = new TF1("TrueSec", TrueSecond, 0, 1500, 8);
    auto FunElastic = new TF1("Elastic", Elastic, 0, 1500, 5);
    FunElastic->SetParameters(0, 60.86, 1.0, 0.5, 0.02);
    FunElastic->SetLineColor(kBlue);
    auto FunRediff = new TF1("Rediff", Rediff, 0, 1500, 3);
    FunRediff->SetLineColor(kGreen);
    FunRediff->SetParameters(0.041, 0.104, 0.20);
    TrueSecYieldNoAngle->Draw();
    FunElastic->Draw("same");
    FunRediff->Draw("same");
    return 0;
}

int AngleFunc()
{
    auto TrueSecYieldNoAngle = new TF1("TrueSecNoAngle", TrueSecondNoAngle, 0, 1500, 3);
    TrueSecYieldNoAngle->SetParameters(1.885, 276.8, 1.54);
    auto TrueSecYield = new TF1("TrueSec", TrueSecond, 0, 1500, 8);
    auto FunElastic = new TF1("Elastic", Elastic, 0, 1500, 5);
    FunElastic->SetParameters(0, 60.86, 1.0, 0.5, 0.02);
    FunElastic->SetLineColor(kBlue);
    auto FunRediff = new TF1("Rediff", Rediff, 0, 1500, 3);
    FunRediff->SetLineColor(kGreen);
    TrueSecYield->SetParameters(60.0/180.0 * TMath::Pi(), 1.885, 276.8, 1.54, 0.66, 0.8, .7, 1.0);
    TrueSecYield->SetLineColor(kAzure);
    TrueSecYield->DrawCopy();
    for (int i = 1; i <= 7; i++)
    {
        // TrueSecYield->SetParameters((60.0+i*5)/180.0 * TMath::Pi(), 1.885, 276.8, 1.54, 0.66, 0.8, .7, 1.0);
        TrueSecYield->SetParameter(0, (60.0+i*5)/180.0 * TMath::Pi());
        TrueSecYield->SetLineColor(kAzure+i);
        std::cout << " Line " << i << std::endl;
        TrueSecYield->DrawCopy("same");
    }


    return 0;
}

int ShowSigmoid()
{
    auto fun_sigmoid = new TF1("Sigmoid", RootTypeSigmoid, 0, 50, 5);
    fun_sigmoid->SetParameters(1.0, 8.628, 13.775, 0.493, 13.205);
    fun_sigmoid->Draw();

    return 0;
}

int SplineSaturate()
{
    std::ifstream infile;
    infile.open("/home/zwei/Documents/experment/hello.txt", std::ios::in);
    std::vector<double> var_x;
    std::vector<double> var_y;
    double tmp_x, tmp_y;
    for (;infile>> tmp_x;)
    {
        infile >> tmp_y;
        var_x.push_back(tmp_x);
        var_y.push_back(tmp_y);
    }
    double * array_x = new double[var_x.size()];
    double * array_y = new double[var_y.size()];
    for (int i = 0; i< var_x.size(); ++i)
    {
        array_x[i] = var_x.at(i);
        array_y[i] = var_y.at(i);
    }
    TSpline3 * sp_saturate = new TSpline3("saturate_weight", array_x, array_y, var_x.size());
    //Debug
    int N = 200;
    double * debug_x = new double[N];
    double * debug_y = new double[N];
    std::cout << "size var x: " << var_x.size() << "\n";
    std::cout << "size var y: " << var_y.size() << "\n";
    for (int i=0; i< var_x.size(); ++i)
    {
        std::cout <<array_x[i] << "\t";
        std::cout <<array_y[i] << "\n";
    }
    for (int i=0; i< N; ++i)
    {
        debug_x[i] = 80.0/N * i;
        debug_y[i] = sp_saturate->Eval(debug_x[i]);
    }
    TGraph * gr1 = new TGraph("/home/zwei/Documents/experment/hello.txt", "%lg %lg");
    // gr1->Draw("AP");
    TGraph * gr2 = new TGraph(N, debug_x, debug_y);
    // TGraph * gr2 = new TGraph(var_x.size(), array_x, array_y);
    gr2->Draw("AP");
    for (int i=0; i< N; ++i)
    {
        std::cout <<  debug_x[i] << "\t";
        std::cout <<  debug_y[i] << "\n";
    }







    return 0;
}