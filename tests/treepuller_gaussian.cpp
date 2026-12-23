#include "SymbolicParser.h"
#include "SymTime.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <array>
using namespace MbD;

int main() try {
    for (auto prefix : {"testapp/ASMT/","testapp/ASMT/converted/"})
        for (auto name : {"TreePuller1152026.asmt","TreePullerInitialVel.asmt"}){
            const auto path=std::string(prefix)+name;
            std::ifstream file(path);
            std::string line;
            while(std::getline(file,line)&&line.find("TranslationZ")==std::string::npos){}
            if(!std::getline(file,line))return 2;
            auto parser=SymbolicParser::With();
            auto time=std::make_shared<SymTime>();
            time->setValue(0.0);
            parser->variables->insert({"time",time});
            parser->parseString(line);
            auto z=parser->stack->top(),v=z->differentiateWRT(time),a=v->differentiateWRT(time);
            std::array<double,3> peaks{};
            for(int k=0;k<=2000;++k){
                const double t=k/1000.0,u=t-1.0,g=0.5*std::exp(-u*u/0.18);
                time->setValue(t);
                const double errors[]={z->getValue()-(0.557-g),v->getValue()-g*u/0.09,
                    a->getValue()-g*(1.0-u*u/0.09)/0.09};
                for(int j=0;j<3;++j){
                    if(!std::isfinite(errors[j])||std::abs(errors[j])>1.0e-12){std::cerr<<t<<" "<<j<<" "<<errors[j]<<" z="<<z->getValue()<<" v="<<v->getValue()<<" a="<<a->getValue()<<" t="<<time->getValue()<<std::endl;return 1;}
                    peaks[j]=std::max(peaks[j],std::abs(errors[j]));
                }
            }
            std::cout<<path;
            for(double p:peaks)std::cout<<" "<<std::scientific<<p;
            std::cout<<std::endl;
        }
} catch(const std::exception& e){std::cerr<<e.what()<<std::endl;return 3;}
