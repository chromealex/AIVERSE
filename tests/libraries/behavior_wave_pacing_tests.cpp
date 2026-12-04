#include "engine/mechanics/EncounterPacing.h"
#include <cstdlib>
#include <iostream>

using namespace aiverse::lib::mechanics;
static void check(bool ok){if(!ok)std::abort();}
int main(){
    WavePacingState pacing{5,{}};
    check(validWavePacing(pacing));
    check(!beginWaveRest(pacing,0,0,3)&&!beginWaveRest(pacing,255,0,3));
    check(!beginWaveRest(pacing,1,0,0)&&!beginWaveRest(pacing,1,0,6));
    check(beginWaveRest(pacing,1,10,3));
    check(!waveRestActive(pacing,1,10)&&waveRestPendingOrActive(pacing,1,10));
    check(!beginWaveRest(pacing,1,10,2));
    check(!waveRestActive(pacing,2,11)&&!waveRestActive(pacing,0,11));
    check(waveRestActive(pacing,1,11)&&waveRestActive(pacing,1,13));
    check(!beginWaveRest(pacing,1,13,5));
    const auto snapshot=pacing;
    check(!waveRestActive(pacing,1,14)&&!waveRestPendingOrActive(pacing,1,14));
    check(beginWaveRest(pacing,1,14,5));
    check(!waveRestActive(pacing,1,14)&&waveRestActive(pacing,1,15));
    auto replay=snapshot;
    check(beginWaveRest(replay,1,14,5));
    check(replay.rests[1].start==pacing.rests[1].start&&replay.rests[1].until==pacing.rests[1].until);
    check(beginWaveRest(pacing,2,15,2)&&waveRestActive(pacing,2,16));
    check(!beginWaveRest(pacing,3,UINT32_MAX-1,1));
    check(beginWaveRest(pacing,3,UINT32_MAX-2,1));
    check(waveRestActive(pacing,3,UINT32_MAX-1)&&!waveRestActive(pacing,3,UINT32_MAX));
    auto corrupt=pacing;corrupt.rests[1]={1,100};
    check(!validWavePacing(corrupt)&&!beginWaveRest(corrupt,4,0,1));
    corrupt=pacing;corrupt.rests[255]={1,2};
    check(!validWavePacing(corrupt));
    corrupt=pacing;corrupt.maxRestTicks=0;
    check(!validWavePacing(corrupt));
    std::cout<<"Encounter wave pacing policies passed\n";
}
