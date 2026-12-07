#include <stdexcept>
#include <string>
#include <cstdio>
extern "C" int test_longjmp(void);
void loadBrokenMap();
int main(){
    if(test_longjmp()!=7)return 1;
#ifdef TEST_WASM_EXCEPTIONS
    bool caught=false;
    try{loadBrokenMap();}
    catch(const std::exception& e){caught=std::string(e.what())=="broken map fixture";}
    if(!caught)return 2;
#endif
    std::puts("PASS Web exception and C longjmp ABI");
    return 0;
}
