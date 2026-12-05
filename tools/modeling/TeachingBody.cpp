#include "Anatomy.h"
#include <bit>
#include <cstdint>

namespace aiverse::modeling::anatomy {
namespace {
#include "BodyParts3D.inc"

unsigned digit(char c) {return c<='9'?unsigned(c-'0'):unsigned(c-'a'+10);}
struct Record {
    float3 center, radii;
    std::array<Json,3> lod;
};
std::map<std::string,Record> readPack() {
    const auto& bytes=referenceSurfaces();
    std::map<std::string,Record> records;
    size_t pos=5;
    require(bytes.starts_with("BP3D1"),"invalid body reference");
    auto u32=[&](){
        uint32_t v=0;
        for (int i=0;i<4;++i) v|=uint32_t(uint8_t(bytes.at(pos++)))<<(i*8);
        return v;
    };
    auto scalar=[&](){return std::bit_cast<float>(u32());};
    while (pos<bytes.size()) {
        auto len=uint8_t(bytes.at(pos++));
        auto id=bytes.substr(pos,len);pos+=len;
        Record r;
        r.center={scalar(),scalar(),scalar()};r.radii={scalar(),scalar(),scalar()};
        for (int lod=-1;lod<2;++lod) {
            auto count=u32(),faces=u32();
            size_t length=6*(size_t(count)+faces);
            require(count<=65535 && faces<=500000 && length<=bytes.size()-pos,"invalid body mesh");
            {
                const char* hex="0123456789abcdef";
                std::string q;q.reserve(length*2);
                for (size_t i=0;i<length;++i) {
                    auto b=uint8_t(bytes[pos+i]);q+=hex[b>>4];q+=hex[b&15];
                }
                auto m=Json::object();
                m.set("kind",Json::string("mesh"));m.set("vertexCount",Json::number(int64_t(count)));
                m.set("q16",Json::string(std::move(q)));r.lod[lod+1]=std::move(m);
            }
            pos+=length;
        }
        require(records.emplace(id,std::move(r)).second,"duplicate surface");
    }
    return records;
}

Catalog referenceCatalog() {
    auto pack=readPack();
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
    auto add=[&](std::string id,std::string en,std::string ru,std::string layer,
                 std::string joint,std::vector<std::string> related) {
        auto& r=pack.at(id);
        c.parts.push_back({id,en,ru,layer,joint,std::move(related),r.center,r.radii,{std::move(r.lod[1]),std::move(r.lod[2])},std::move(r.lod[0])});
        pack.erase(id);
    };
    // Separate guide overlays for routes not present in the source archive.
    auto guide=[&](std::string id,std::string en,std::string ru,std::string layer,std::string joint,
                   std::vector<std::string> links,float side,float radius,std::initializer_list<float3> points){
        auto path=Json::array();
        for (auto v:points){
            auto a=Json::array();
            for (float x:{v.x*side,v.y,v.z}) a.push(Json::number(double(x)*.001,6));
            path.push(std::move(a));
        }
        auto g=Json::object();g.set("kind",Json::string("sweep"));g.set("path",std::move(path));
        auto profile=Json::array();
        for (int i=0;i<10;++i) {
            auto a=Json::array();float angle=i*.62831853f;
            a.push(Json::number(radius*std::cos(angle)*.001,7));a.push(Json::number(radius*std::sin(angle)*.001,7));
            profile.push(std::move(a));
        }
        g.set("profile",std::move(profile));
        c.parts.push_back({id,en+" · guide",ru+" · схема",layer,joint,std::move(links),{},{1,1,1},{g,g}});
    };
    add("scalp","Head skin","Кожа головы","skin","head",{"cranium"});
    add("cranium","Cranium","Череп","bone","head",{"brain","spine"});
    add("brain","Brain","Головной мозг","nerve","head",{"cranium","cord"});
    add("neck","Neck skin","Кожа шеи","skin","chest",{"spine"});
    add("torso","Trunk skin","Кожа туловища","skin","chest",{"adipose","spine"});
    add("adipose","Abdominal fat · guide","Клетчатка живота · схема","fat","chest",{"torso"});
    add("pelvis","Pelvis","Таз","bone","root",{"spine","femur.L","femur.R"});
    add("hips","Hip skin","Кожа таза","skin","root",{"pelvis"});
    add("spine","Spinal column","Позвоночник","bone","chest",{"pelvis","cord"});
    add("heart","Heart","Сердце","organ","chest",{"aorta","lung.L","lung.R"});
    add("aorta","Aorta","Аорта","vessel","chest",{"heart"});
    add("liver","Liver","Печень","organ","chest",{"lung.R"});
    add("sternum","Sternum","Грудина","bone","chest",{"clavicle.L","clavicle.R"});
    add("canal","Central canal","Центральный канал","nerve","chest",{"cord"});
    add("stomach","Stomach","Желудок","organ","chest",{"bowel","pancreas"});
    add("colon","Large intestine","Толстая кишка","organ","root",{"bowel"});
    add("bowel","Small intestine","Тонкая кишка","organ","root",{"stomach","colon"});
    add("spleen","Spleen","Селезёнка","organ","chest",{"stomach"});
    add("bladder","Urinary bladder","Мочевой пузырь","organ","root",{"kidney.L","kidney.R"});
    add("pancreas","Pancreas","Поджелудочная железа","organ","chest",{"stomach"});
    add("gall","Gallbladder","Жёлчный пузырь","organ","chest",{"liver"});
    add("trachea","Trachea","Трахея","organ","chest",{"bronchi.L","bronchi.R"});
    add("diaphragm","Diaphragm","Диафрагма","muscle","chest",{"lung.L","lung.R"});
    guide("cord","Spinal cord","Спинной мозг","nerve","chest",{"brain","spine"},1,5,
          {{0,1540,-37},{0,1430,-43},{0,1280,-71},{0,1120,-56},{0,1070,-51}});
    guide("duct","Thoracic duct","Грудной проток","lymph","chest",{"aorta"},1,2,
          {{-6,1070,-30},{-9,1210,-34},{8,1310,-23},{26,1390,-10},{62,1400,14}});
    for (float s:{-1.f,1.f}) {
        const std::string side=s>0?".L":".R", en=s>0?" (left)":" (right)", ru=s>0?" (слева)":" (справа)";
        auto arm="shoulder"+side, fore="elbow"+side, hip="hip"+side, leg="knee"+side;
        auto limb=[&](std::string id,std::string name,std::string label,std::string layer,std::string joint,
                      std::vector<std::string> links) {
            add(id+side,name+en,label+ru,layer,joint,std::move(links));
        };
        limb("clavicle","Clavicle","Ключица","bone","chest",{"sternum","humerus"+side});
        limb("deltoid","Deltoid","Дельтовидная мышца","muscle",arm,{"clavicle"+side,"humerus"+side});
        limb("lung","Lung","Лёгкое","organ","chest",{"heart","bronchi"+side});
        limb("arm","Upper arm skin","Кожа плеча","skin",arm,{"biceps"+side});
        limb("humerus","Humerus","Плечевая кость","bone",arm,{"biceps"+side,"radius"+side});
        limb("biceps","Biceps brachii","Двуглавая мышца плеча","muscle",arm,{"distal"+side,"humerus"+side});
        limb("brachial","Brachial artery","Плечевая артерия","vessel",arm,{"humerus"+side});
        limb("forearm","Forearm skin","Кожа предплечья","skin",fore,{"radius"+side});
        limb("radius","Radius","Лучевая кость","bone",fore,{"distal"+side});
        limb("hand","Hand skin","Кожа кисти","skin",fore,{"radius"+side});
        limb("thigh","Thigh skin","Кожа бедра","skin",hip,{"femur"+side});
        limb("femur","Femur","Бедренная кость","bone",hip,{"pelvis","tibia"+side});
        limb("quadriceps","Quadriceps","Четырёхглавая мышца бедра","muscle",hip,{"femur"+side});
        limb("calf","Lower leg skin","Кожа голени","skin",leg,{"tibia"+side});
        limb("tibia","Tibia","Большеберцовая кость","bone",leg,{"femur"+side});
        limb("achilles","Achilles tendon","Ахиллово сухожилие","tendon",leg,{"foot"+side});
        limb("foot","Foot skin","Кожа стопы","skin",leg,{"achilles"+side});
        limb("kidney","Kidney","Почка","organ","chest",{"bladder"});
        limb("eye","Eyeball","Глазное яблоко","organ","head",{"cranium"});
        limb("bronchi","Bronchi and pulmonary vessels","Бронхи и сосуды лёгкого","vessel","chest",{"lung"+side,"trachea"});
        limb("scapula","Scapula","Лопатка","bone","chest",{"clavicle"+side});
        limb("ulna","Ulna","Локтевая кость","bone",fore,{"radius"+side});
        limb("fibula","Fibula","Малоберцовая кость","bone",leg,{"tibia"+side});
        limb("patella","Patella","Надколенник","bone",leg,{"femur"+side});
        limb("handBones","Hand bones","Кости кисти","bone",fore,{"hand"+side});
        limb("footBones","Foot bones","Кости стопы","bone",leg,{"foot"+side});
        limb("oblique","External oblique","Наружная косая мышца живота","muscle","chest",{"adipose"});
        limb("sternomastoid","Sternocleidomastoid","Грудино-ключично-сосцевидная мышца","muscle","chest",{"neck"});
        limb("gluteus","Gluteus maximus","Большая ягодичная мышца","muscle",hip,{"pelvis"});
        limb("sartorius","Sartorius","Портняжная мышца","muscle",hip,{"femur"+side});
        limb("pectoralis","Pectoralis major","Большая грудная мышца","muscle","chest",{"sternum"});
        limb("trapezius","Trapezius","Трапециевидная мышца","muscle","chest",{"scapula"+side});
        limb("triceps","Triceps","Трёхглавая мышца плеча","muscle",arm,{"humerus"+side});
        limb("gastrocnemius","Calf muscles","Мышцы голени","muscle",leg,{"achilles"+side});
        limb("forearmMuscles","Forearm muscles","Мышцы предплечья","muscle",fore,{"radius"+side});
        for(int i=1;i<=12;++i){
            auto n=std::to_string(i);
            limb("rib"+n,"Rib "+n,"Ребро "+n,"bone","chest",{"spine"});
        }
        guide("axillary"+side,"Axillary nodes"+en,"Подмышечные лимфоузлы"+ru,"lymph","chest",{"duct"},s,6,
              {{141,1310,14},{137,1321,12},{142,1338,9}});
        guide("median"+side,"Median nerve"+en,"Срединный нерв"+ru,"nerve",arm,{"brachial"+side},s,2,
              {{155,1350,-6},{171,1250,2},{193,1160,1},{205,1112,4}});
        guide("distal"+side,"Distal biceps tendon"+en,"Дистальное сухожилие бицепса"+ru,"tendon",fore,{"biceps"+side,"radius"+side},s,4,
              {{211,1152,16},{218,1110,21},{225,1078,6}});
    }
    require(pack.empty(),"unused body mesh");
    c.validate();return c;
}
} // namespace

const std::string& referenceSurfaces() {
    static const std::string bytes=[]{
        std::string data;
        for (auto chunk:bodyChunks)
            for (;*chunk;chunk+=2) data.push_back(char((digit(chunk[0])<<4)|digit(chunk[1])));
        return data;
    }();
    return bytes;
}
const Catalog& teachingBody() {
    static const Catalog catalog=referenceCatalog();
    return catalog;
}
} // namespace aiverse::modeling::anatomy
