#include <cassert>
#include <cstdio>
#include <cstring>
#include <cmath>
#include "unit.h"
#include "bank.h"

int main() {
    unit_runtime_desc_t d{};
    d.target=unit_header.target; d.api=UNIT_API_VERSION;
    d.samplerate=48000; d.output_channels=2;
    assert(unit_init(&d)==0);
    float flat[80000], lifted[80000];
    unit_set_param_value(0,5);
    unit_gate_on(127);
    unit_render(nullptr,flat,40000);
    unit_set_param_value(3,6);
    unit_gate_on(127);
    unit_render(nullptr,lifted,40000);
    bool different=false;
    for(int i=0;i<80000;++i) {
        assert(std::isfinite(lifted[i]));
        assert(std::fabs(lifted[i])<.99f);
        different |= flat[i]!=lifted[i];
    }
    assert(different);
    assert(lifted[79999]==0);
    FILE *f=std::fopen("/workspace/kanabot-rise.raw","wb");
    assert(f);
    const char *phrase[]={"KA","_","KA","_","DO","NO","KYO","KU","WO","HI","KI","MA","SHO","U","KA"};
    for(int word=0;word<15;++word) {
        if(std::strcmp(phrase[word],"_")==0) {
            float zero=0;
            for(int i=0;i<12000;++i) std::fwrite(&zero,sizeof(float),1,f);
            continue;
        }
        int selected=-1;
        for(int i=0;i<104;++i) if(std::strcmp(names[i],phrase[word])==0) selected=i;
        assert(selected>=0);
        unit_set_param_value(0,selected);
        unit_set_param_value(3,word==2||word==14 ? 6 : 0);
        unit_gate_on(127);
        unit_render(nullptr,lifted,40000);
        // Keep the natural end, with a small gap between syllables.
        int end=39999;
        while(end>0 && lifted[2*end]==0) --end;
        for(int i=0;i<=end+1;++i) std::fwrite(&lifted[2*i],sizeof(float),1,f);
    }
    std::fclose(f);
    // All kana and the full rise range must terminate within the render buffer.
    for(int kana=0;kana<104;++kana) for(int r=1;r<=12;++r) {
        unit_set_param_value(0,kana);
        unit_set_param_value(3,r);
        unit_gate_on(127);
        unit_render(nullptr,lifted,40000);
        assert(lifted[79999]==0);
        for(float sample:lifted) assert(std::isfinite(sample)&&std::fabs(sample)<.99f);
    }
}
