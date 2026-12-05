// Offline authoring tool. No simulation, editor, or network state is mutated.
#include <aiverselib/BehaviorData.h>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
using namespace aiverse;
using namespace aiverse::lib;

static Json readBounded(const char* path) {
    constexpr std::size_t limit=8u*1024u*1024u;
    std::ifstream in(path,std::ios::binary);
    if (!in) throw JsonError("cannot open input");
    std::string bytes;
    char chunk[4096];
    while (in.read(chunk,sizeof(chunk)) || in.gcount()) {
        const auto count=static_cast<std::size_t>(in.gcount());
        if (count>limit-bytes.size()) throw JsonError("input exceeds 8 MiB");
        bytes.append(chunk,count);
    }
    if (!in.eof() || in.bad()) throw JsonError("cannot read input");
    return Json::parse(bytes);
}
static int usage() {
    std::cerr<<"usage: aiverse_ai_tool planning|model|director|environment FILE\n"
             <<"       aiverse_ai_tool dataset MODEL DATASET\n"
             <<"       aiverse_ai_tool train MODEL DATASET EPOCHS RATE\n";
    return 2;
}
int main(int argc,char** argv) {
    if (argc<3) return usage();
    try {
        const std::string_view command=argv[1];
        if (argc==3 && command=="planning")
            std::cout<<writeAiPlanning(readAiPlanning(readBounded(argv[2]))).dump(2)<<'\n';
        else if (argc==3 && command=="model")
            std::cout<<writeAiModel(readAiModel(readBounded(argv[2]))).dump(2)<<'\n';
        else if (argc==3 && command=="director") {
            (void)readAiDirectorConfig(readBounded(argv[2]));std::cout<<"valid director\n";
        } else if (argc==3 && command=="environment") {
            (void)readAiQueryConfig(readBounded(argv[2]));std::cout<<"valid environment\n";
        } else if (argc==4 && command=="dataset") {
            const auto model=readAiModel(readBounded(argv[2]));
            const auto data=readAiDataset(readBounded(argv[3]),model);
            std::cout<<writeAiDataset(data,model).dump(2)<<'\n';
        } else if (argc==6 && command=="train") {
            auto model=readAiModel(readBounded(argv[2]));
            const auto data=readAiDataset(readBounded(argv[3]),model);
            const auto epochs=ai_data::decimal<std::uint32_t>(argv[4],1,16,"epochs");
            const auto rate=ai_data::decimal<std::int32_t>(argv[5],1,100,"rate");
            const auto trained=trainAiImitation(std::move(model),data,epochs,rate);
            if (!trained) throw JsonError("training refused");
            std::cout<<writeAiModel(*trained).dump(2)<<'\n';
        } else return usage();
        return std::cout?0:1;
    } catch (const std::exception& e) {
        std::cerr<<"AI authoring: "<<e.what()<<'\n';
        return 1;
    }
}
