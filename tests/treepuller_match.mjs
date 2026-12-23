// Standalone diagnostic overlays for the corrected six-part TreePuller2 only.
import fs from 'node:fs';
import assert from 'node:assert/strict';
const dir='build-vs/stage9510/';
fs.mkdirSync(dir,{recursive:true});
function overlay(name,needle,insert){
    const s=fs.readFileSync('FreeCADMbD/'+name+'.cpp','utf8').replaceAll('\r\n','\n');
    assert.equal(s.split(needle).length,2);
    fs.writeFileSync(dir+name+'.cpp','#include <fstream>\n#include <iomanip>\n#include <cstdlib>\n#include "Part.h"\n'+s.replace(needle,insert));
}
const end='item->fillqsulam(x);\n        });';
overlay('AnyPosICNewtonRaphson',end,end+`
    if(nqsu!=42) throw std::runtime_error("unexpected position layout");
    double factor=std::stod(std::getenv("TP_FACTOR"));
    for(size_t i=0;i<42;i++) if(i%7<3) qsuWeights->at(i)*=factor;`);
overlay('SystemSolver','        runVelIC();\n        runAccIC();',`
        runVelIC();
        if(parts()->size()!=6) throw std::runtime_error("unexpected part count");
        const double L=std::stod(std::getenv("TP_L")),T=std::stod(std::getenv("TP_T"));
        const char* source=std::getenv("TP_INPUT");
        std::ifstream input;
        if(source) input.open(source);
        std::ofstream output("state.txt");
        output<<std::setprecision(17);
        for(bool rate:{false,true}){
            auto v=std::make_shared<FullColumn<double>>(42);
            for(auto& p:*parts()) {
                if(rate) p->fillqsudot(v); else p->fillqsu(v);
            }
            for(size_t i=0;i<42;i++){
                double scale=(i%7<3?L:1.0)/(rate?T:1.0);
                if(source){
                    double x;
                    if(!(input>>x)) throw std::runtime_error("bad reference");
                    v->at(i)=x/scale;
                }
                output<<v->at(i)*scale<<'\\n';
            }
            if(source){
                for(auto& p:*parts()){
                    if(rate) p->setqsudot(v); else p->setqsu(v);
                }
                if(!rate) partsJointsMotionsLimitsDo([](auto p){p->postPosICIteration();});
                partsJointsMotionsLimitsDo([&](auto p){if(rate)p->postVelIC();else p->postPosIC();});
            }
        }
        output.close();
        runAccIC();`);
