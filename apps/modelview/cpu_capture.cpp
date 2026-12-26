#include "HeadlessModelCapture.h"
#include <cstdio>
#include <cstring>
int main(int argc,char** argv) {
    if(argc==5 && std::strcmp(argv[1],"--backend")==0)
        return nemi::modelview::captureHeadlessModel(argv[2],argv[3],argv[4]);
    if(argc!=3){std::fprintf(stderr,"usage: nemi_cpu_capture [--backend NAME] MODEL OUTPUT.png\n");return 2;}
    return nemi::modelview::captureHeadlessModel("cpu",argv[1],argv[2]);
}
