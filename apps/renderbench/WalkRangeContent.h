// Built-in presentation content of the museum range (apps/renderbench/WalkRange.h): SpectraFX
// effect definitions and the procedural synth sound bank. Kept separate so tests can validate them
// with the engine parsers (tests/render/museum_range_content_test.cpp).
#pragma once

namespace aiverse::bench::range_content {
inline constexpr const char* kMuzzleFx = R"({"emitters":[
            {"texture":"builtin:soft","blend":"additive","burst":1,"life":0.05,"speed":0,"size":[0.16,0.22],
             "color":[[0,"#fff2c8ff"],[1,"#ff9a3000"]]},
            {"texture":"builtin:spark","blend":"additive","align":"velocity","stretch":0.03,"burst":7,"life":[0.04,0.09],
             "speed":[4,9],"spread":14,"size":[0.02,0.05],"color":[[0,"#ffe6a0ff"],[1,"#ff802000"]]},
            {"texture":"builtin:smoke","blend":"alpha","burst":2,"life":[0.5,0.9],"speed":[0.2,0.5],"spread":25,
             "size":[0.05,0.16],"color":[[0,"#c8c8c838"],[1,"#a0a0a000"]]}]})";
inline constexpr const char* kSparksFx = R"({"emitters":[
            {"texture":"builtin:spark","blend":"additive","align":"velocity","stretch":0.05,"burst":14,"life":[0.12,0.35],
             "speed":[3,8],"spread":70,"gravity":[0,-9,0],"size":[0.025,0.06],"color":[[0,"#fff4d0ff"],[1,"#ffa04000"]]},
            {"texture":"builtin:soft","blend":"additive","burst":1,"life":0.06,"speed":0,"size":0.25,
             "color":[[0,"#fff0d0a0"],[1,"#ffc08000"]]}]})";
inline constexpr const char* kDustFx = R"({"emitters":[
            {"texture":"builtin:smoke","blend":"alpha","burst":5,"life":[0.6,1.2],"speed":[0.4,1.2],"spread":50,
             "gravity":[0,-0.5,0],"size":[0.08,0.25],"color":[[0,"#7a6a58a0"],[1,"#6a5a4800"]]},
            {"texture":"builtin:spark","blend":"additive","align":"velocity","stretch":0.03,"burst":4,"life":[0.08,0.2],
             "speed":[2,5],"spread":60,"gravity":[0,-9,0],"size":[0.015,0.035],"color":[[0,"#ffd8a0ff"],[1,"#ff904000"]]}]})";
inline constexpr const char* kSoundBank = R"({"sounds":{
              "range_shot":{"synth":[{"wave":"noise","duration":0.22,"attack":0.001,"release":0.2,"volume":0.9,"lowpass":5200},
                                     {"wave":"sine","freq":[140,48],"duration":0.16,"attack":0.001,"release":0.14,"volume":0.8},
                                     {"wave":"noise","duration":0.5,"attack":0.02,"release":0.45,"volume":0.25,"lowpass":900,"delay":0.03}],
                            "maxInstances":6,"spatial":false},
              "range_ting":{"synth":[{"wave":"sine","freq":[1880,1820],"duration":0.6,"attack":0.001,"release":0.55,"volume":0.45},
                                     {"wave":"sine","freq":[2930,2890],"duration":0.4,"attack":0.001,"release":0.35,"volume":0.2}],
                            "maxInstances":6,"minDistance":4,"maxDistance":60},
              "range_thud":{"synth":[{"wave":"noise","duration":0.12,"attack":0.001,"release":0.1,"volume":0.5,"lowpass":700}],
                            "maxInstances":6,"minDistance":4,"maxDistance":60},
              "range_dry":{"synth":[{"wave":"square","freq":[2400,1800],"duration":0.025,"attack":0.001,"release":0.02,"volume":0.3}],
                           "spatial":false},
              "range_pickup":{"synth":[{"wave":"noise","duration":0.06,"attack":0.001,"release":0.05,"volume":0.35,"lowpass":3000},
                                       {"wave":"square","freq":[900,700],"duration":0.03,"volume":0.15,"delay":0.05}],"spatial":false},
              "range_reload":{"synth":[{"wave":"square","freq":[1500,1100],"duration":0.03,"volume":0.25},
                                       {"wave":"noise","duration":0.05,"volume":0.3,"lowpass":2500,"delay":0.45},
                                       {"wave":"square","freq":[1300,900],"duration":0.04,"volume":0.3,"delay":1.25}],"spatial":false}
            }})";
}
