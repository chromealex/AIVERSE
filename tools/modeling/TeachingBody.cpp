#include "Anatomy.h"

namespace aiverse::modeling::anatomy {
Catalog teachingBody() {
    // Original schematic reference, not a scan. Dimensions below are in mm.
    Catalog c;
    c.layers={
        {"skin","Skin","Кожа",{.88f,.58f,.41f},.16f},
        {"fat","Subcutaneous tissue","Подкожная клетчатка",{1,.73f,.26f},.22f},
        {"muscle","Muscles","Мышцы",{.79f,.18f,.14f},.8f},
        {"tendon","Tendons","Сухожилия",{.76f,.88f,.91f}},
        {"bone","Skeleton","Скелет",{.97f,.89f,.72f}},
        {"organ","Organs","Органы",{.87f,.37f,.43f}},
        {"vessel","Blood vessels","Кровеносные сосуды",{.92f,.09f,.15f}},
        {"nerve","Nervous system","Нервная система",{1,.81f,.14f}},
        {"lymph","Lymphatic system","Лимфатическая система",{.12f,.82f,.53f}}
    };
    const std::array<Json,2> shape={
        Json::parse(R"({"kind":"sphere","radius":1,"segments":16,"rings":10})"),
        Json::parse(R"({"kind":"sphere","radius":1,"segments":8,"rings":6})")};
    auto add=[&](std::string id,std::string en,std::string ru,std::string layer,std::string joint,
                 float3 center,float3 radii,std::vector<std::string> links) {
        c.parts.push_back({id,en,ru,layer,joint,std::move(links),center*.001f,radii*.001f,shape});
    };
    add("scalp","Head skin","Кожа головы","skin","head",{0,1620,8},{94,120,104},{"cranium"});
    add("cranium","Cranium","Череп","bone","head",{0,1630,0},{85,103,95},{"brain","spine"});
    add("brain","Brain","Головной мозг","nerve","head",{0,1660,-8},{72,60,80},{"cranium","cord"});
    add("neck","Neck skin","Кожа шеи","skin","chest",{0,1482,0},{58,104,60},{"spine"});
    add("torso","Trunk skin","Кожа туловища","skin","chest",{0,1200,0},{205,318,126},{"adipose","spine"});
    add("adipose","Abdominal fat","Подкожный жир живота","fat","chest",{0,1110,65},{154,136,48},{"torso"});
    add("pelvis","Pelvis","Таз","bone","root",{0,923,0},{150,100,94},{"spine","femur.L","femur.R"});
    add("hips","Hip skin","Кожа таза","skin","root",{0,932,0},{180,144,115},{"pelvis"});
    add("spine","Spinal column","Позвоночник","bone","chest",{0,1240,-62},{24,320,22},{"pelvis","cord"});
    add("cord","Spinal cord","Спинной мозг","nerve","chest",{0,1290,-73},{9,260,10},{"brain","spine"});
    add("heart","Heart","Сердце","organ","chest",{32,1280,54},{53,70,43},{"aorta","lung.L","lung.R"});
    add("aorta","Descending aorta","Нисходящая аорта","vessel","chest",{22,1194,-22},{12,176,12},{"heart"});
    add("liver","Liver","Печень","organ","chest",{-50,1150,8},{96,55,64},{"lung.R"});
    add("duct","Thoracic duct","Грудной проток","lymph","chest",{4,1250,-31},{4,175,4},{"aorta"});
    for (float s:{-1.f,1.f}) {
        const std::string side=s>0?".L":".R", en=s>0?" (left)":" (right)", ru=s>0?" (слева)":" (справа)";
        // +X is the subject's left in the frontal view.
        auto limb=[&](std::string id,std::string name,std::string label,std::string layer,std::string joint,
                      float3 point,float3 radius,std::vector<std::string> links) {
            point.x*=s;
            add(id+side,name+en,label+ru,layer,joint,point,radius,links);
        };
        auto arm="shoulder"+side, fore="elbow"+side, hip="hip"+side, leg="knee"+side;
        limb("lung","Lung","Лёгкое","organ","chest",{86,1326,-4},{64,109,73},{"heart"});
        limb("axillary","Axillary node","Подмышечный лимфоузел","lymph","chest",{173,1350,24},{11,16,10},{"duct"});
        limb("arm","Upper arm skin","Кожа плеча","skin",arm,{236,1265,0},{57,185,58},{"biceps"+side});
        limb("humerus","Humerus","Плечевая кость","bone",arm,{236,1265,0},{20,158,20},{"biceps"+side,"radius"+side});
        limb("biceps","Biceps brachii","Двуглавая мышца плеча","muscle",arm,{236,1272,31},{34,119,25},{"distal"+side,"humerus"+side});
        limb("distal","Distal biceps tendon","Дистальное сухожилие бицепса","tendon",fore,{236,1110,25},{9,52,8},{"biceps"+side,"radius"+side});
        limb("brachial","Brachial artery","Плечевая артерия","vessel",arm,{206,1260,9},{5,145,5},{"humerus"+side});
        limb("median","Median nerve","Срединный нерв","nerve",arm,{215,1260,13},{4,145,4},{"brachial"+side});
        limb("forearm","Forearm skin","Кожа предплечья","skin",fore,{236,986,0},{45,151,44},{"radius"+side});
        limb("radius","Radius","Лучевая кость","bone",fore,{248,988,0},{12,130,13},{"distal"+side});
        limb("hand","Hand skin","Кожа кисти","skin",fore,{236,798,10},{38,90,26},{"radius"+side});
        limb("thigh","Thigh skin","Кожа бедра","skin",hip,{94,685,0},{86,248,93},{"femur"+side});
        limb("femur","Femur","Бедренная кость","bone",hip,{94,685,0},{29,215,28},{"pelvis","tibia"+side});
        limb("quadriceps","Quadriceps","Четырёхглавая мышца бедра","muscle",hip,{94,700,48},{63,172,40},{"femur"+side});
        limb("calf","Lower leg skin","Кожа голени","skin",leg,{94,267,0},{65,231,69},{"tibia"+side});
        limb("tibia","Tibia","Большеберцовая кость","bone",leg,{94,265,10},{23,202,21},{"femur"+side});
        limb("achilles","Achilles tendon","Ахиллово сухожилие","tendon",leg,{94,142,-39},{12,90,10},{"foot"+side});
        limb("foot","Foot skin","Кожа стопы","skin",leg,{94,50,64},{56,50,122},{"achilles"+side});
    }
    c.validate();
    return c;
}
} // namespace aiverse::modeling::anatomy
