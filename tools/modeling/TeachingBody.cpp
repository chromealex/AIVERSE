#include "Anatomy.h"
#include <cmath>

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
    add("sternum","Sternum","Грудина","bone","chest",{0,1316,102},{15,106,8},{"clavicle.L","clavicle.R"});
    for (float s:{-1.f,1.f}) {
        const std::string side=s>0?".L":".R", en=s>0?" (left)":" (right)", ru=s>0?" (слева)":" (справа)";
        // +X is the subject's left in the frontal view.
        auto limb=[&](std::string id,std::string name,std::string label,std::string layer,std::string joint,
                      float3 point,float3 radius,std::vector<std::string> links) {
            point.x*=s;
            add(id+side,name+en,label+ru,layer,joint,point,radius,links);
        };
        auto arm="shoulder"+side, fore="elbow"+side, hip="hip"+side, leg="knee"+side;
        limb("clavicle","Clavicle","Ключица","bone","chest",{116,1420,32},{116,13,15},{"sternum","humerus"+side});
        limb("deltoid","Deltoid","Дельтовидная мышца","muscle",arm,{232,1406,0},{63,68,60},{"clavicle"+side,"humerus"+side});
        for (int i=0;i<6;++i) {
            auto n=std::to_string(i+1);
            limb("rib"+n,"Rib "+n,"Ребро "+n,"bone","chest",{0,1425.f-30*i,0},{100,100,100},{"sternum","spine"});
            // Sweep a flattened cross-section from the spine to the sternum.
            for (int lod:{0,1}) {
                auto g=Json::parse(R"({"kind":"sweep","profile":[[-0.045,0],[0,-0.068],[0.045,0],[0,0.068]]})");
                auto path=Json::array();
                int segments=lod?10:20;
                for (int j=0;j<=segments;++j) {
                    float t=float(j)/segments,a=3.14159265f*t;
                    auto point=Json::array();
                    point.push(Json::number(s*(.09+(1.12+.085*i)*std::sin(a)),6));
                    point.push(Json::number(-.4*t-.16*std::sin(a),6));
                    point.push(Json::number(.04-.96*std::cos(a),6));
                    path.push(std::move(point));
                }
                g.set("path",std::move(path));c.parts.back().geometry[lod]=std::move(g);
            }
        }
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
    // Radius/height pairs in local space. Broad joints overlap adjacent
    // segments through flexion. Both detail levels retain the same landmarks.
    auto profile=[](Structure& p,const char* data) {
        for (int lod:{0,1}) {
            auto g=Json::object();
            g.set("kind",Json::string("lathe"));g.set("profile",Json::parse(data));
            g.set("segments",Json::number(int64_t(lod?12:24)));p.geometry[lod]=std::move(g);
        }
    };
    for (auto& p:c.parts) {
        auto key=p.id.substr(0,p.id.find('.'));
        if (key=="torso") profile(p,"[[0,-1],[0.65,-0.92],[0.8,-0.7],[0.74,-0.44],[0.77,-0.14],[0.97,0.38],[1.08,0.68],[0.99,0.79],[0.38,0.9],[0,1]]");
        else if (key=="scalp"||key=="cranium") profile(p,"[[0,-1],[0.47,-0.92],[0.78,-0.6],[0.95,-0.27],[1,0.26],[0.91,0.62],[0.65,0.86],[0.34,0.97],[0,1]]");
        else if (key=="arm"||key=="thigh") profile(p,"[[0,-1],[0.62,-0.89],[0.68,-0.72],[0.96,-0.06],[1,0.47],[0.9,0.8],[0.62,0.94],[0,1]]");
        else if (key=="calf"||key=="forearm") profile(p,"[[0,-1],[0.5,-0.94],[0.52,-0.64],[0.71,-0.19],[1,0.44],[0.87,0.75],[0.72,0.93],[0,1]]");
        else if (key=="humerus"||key=="femur"||key=="radius"||key=="tibia")
            profile(p,"[[0,-1],[1.3,-0.96],[1.1,-0.85],[0.65,-0.65],[0.55,0.17],[0.68,0.72],[1.15,0.86],[1.2,0.95],[0,1]]");
        else if (key=="lung") profile(p,"[[0,-1],[0.81,-0.95],[1,-0.81],[0.97,-0.19],[0.88,0.37],[0.62,0.81],[0.29,0.98],[0,1]]");
        else if (key=="heart") profile(p,"[[0,-1],[0.33,-0.8],[0.79,-0.35],[1,0.16],[0.98,0.49],[0.74,0.86],[0.41,0.94],[0,1]]");
        else if (p.layer=="vessel"||key=="duct"||key=="cord"||key=="median")
            profile(p,"[[0,-1],[1,-0.98],[1,0.98],[0,1]]");
    }
    c.validate();
    return c;
}
} // namespace aiverse::modeling::anatomy
