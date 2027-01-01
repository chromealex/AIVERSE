// SpectraFX: CPU-side preparation of the bounded, opt-in Metal VM ABI.
// A successful prepare() only validates the representable program subset;
// actual GPU execution additionally needs the matching Metal compute kernel,
// persistent particle-register storage and a compatible RHI device.
// Unsupported complete effects MUST retain the full CPU fallback.
#pragma once
#include "SpectraParticleProgram.h"
#include <array>
#include <cstdint>
#include <string>

namespace nemi::spectra::gpu_program {

inline constexpr uint32_t kMaxStatements = 64;
inline constexpr uint32_t kMaxInstructions = 512;
inline constexpr uint32_t kAbiVersion = 1;
// Of particle_program.fdg: the operation that reads a field, and the first of the eight own and the eight given fields.
inline constexpr uint32_t kRead = 1, kAttribute0 = 16, kParam0 = 24;

// Four-byte enum values make the payload independent of C++ enum layout.
// The consumer MUST validate abiVersion before binding any GPU buffer.
struct Instruction {
    uint32_t opcode = 0;
    uint32_t field = 0;
    float scalar = 0.f;
    uint32_t reserved = 0;
};
struct Statement {
    uint32_t stage = 0; // 0=Spawn, 1=Update
    uint32_t action = 0;
    uint32_t target = 0;
    uint32_t firstInstruction = 0;
    uint32_t instructionCount = 0;
    uint32_t reserved[3] = {};
};
struct Payload {
    uint32_t abiVersion = kAbiVersion;
    uint32_t statementCount = 0;
    uint32_t instructionCount = 0;
    uint32_t parameterMask = 0;
    std::array<Statement,kMaxStatements> statements{};
    std::array<Instruction,kMaxInstructions> instructions{};
};
static_assert(sizeof(Instruction)==16);
static_assert(sizeof(Statement)==32);
static_assert(sizeof(Payload)==16+64*32+512*16,
              "Metal VM payload layout changed: update the MSL ABI");

// Whether the interpreter of the card can run a program, which knows fewer operations and fields and has its own limits
// (particle_program.fdg, card_fault), and the program in its form. Never a part of a program that it cannot run.
inline bool prepareForMetal(const Json& json,Payload& output,std::string& reason,bool allowBirthRandom=false) {
    output=Payload{};
    reason.clear();
    if(json.isNull())return true;
    const std::string text=json.dump(-1);
    reason=fledge::particleProgramCardFault(text,allowBirthRandom);
    if(!reason.empty())return false;
    // Six starts of stages, four numbers for a statement, three for an instruction.
    const auto packed=fledge::particleProgram(text);
    const auto at=[&](size_t i){return uint32_t(packed[i]);};
    const uint32_t statements=at(5);
    const size_t code=6+4*size_t(statements);
    output.statementCount=statements;
    output.instructionCount=uint32_t((packed.size()-code)/3);
    for(uint32_t i=0;i<statements;++i) {
        const size_t s=6+4*size_t(i);
        output.statements[i]={i>=at(1)?1u:0u,at(s),at(s+1),at(s+2),at(s+3)};
    }
    for(uint32_t i=0;i<output.instructionCount;++i) {
        const size_t s=code+3*size_t(i);
        output.instructions[i]={at(s),at(s+1),packed[s+2]};
        if(at(s)==kRead&&at(s+1)>=kParam0&&at(s+1)<kParam0+8)output.parameterMask|=1u<<(at(s+1)-kParam0);
    }
    return true;
}

// A revision may change Spawn/Update instructions but cannot extend the
// existing parameter contract or introduce unsupported operations/stages.
inline bool compatibleLiveProgram(const Json& oldProgram,const Json& nextProgram,std::string& reason){
    if(!oldProgram.isObject()||!nextProgram.isObject()){
        reason="Live program migration requires explicit version-1 programs";return false;
    }
    Payload oldPayload{},nextPayload{};
    if(!prepareForMetal(oldProgram,oldPayload,reason,false)||
       !prepareForMetal(nextProgram,nextPayload,reason,false))return false;
    if(nextPayload.parameterMask&~oldPayload.parameterMask){
        reason="Live program migration cannot introduce a new parameter lane";return false;
    }
    return true;
}
} // namespace nemi::spectra::gpu_program
