#include "engine/spatial/FloatCellRange.h"
#include <cstdlib>
#include <cstring>
#include <limits>
using nemi::spatial::boundedFloatCellRange;
static void check(bool v){if(!v)std::abort();}
int main(){
 std::array<double,3> lower{-1.,0.,1.},upper{0.,1.,2.};
 std::array<int32_t,3> lo{},hi{};
 check(boundedFloatCellRange(lower,upper,1.,-10,10,2,8,lo,hi)==8);
 check((lo==std::array<int32_t,3>{-1,0,1}&&hi==std::array<int32_t,3>{0,1,2}));
 auto savedLo=lo,savedHi=hi;
 check(!boundedFloatCellRange(lower,upper,1.,-10,10,2,7,lo,hi)&&lo==savedLo&&hi==savedHi);
 check(!boundedFloatCellRange(lower,upper,1.,-10,10,1,8,lo,hi)&&lo==savedLo&&hi==savedHi);
 auto bad=lower;bad[0]=std::numeric_limits<double>::quiet_NaN();
 check(!boundedFloatCellRange(bad,upper,1.,-10,10,2,8,lo,hi)&&lo==savedLo&&hi==savedHi);
 std::array<double,3> hugeLo{double(INT32_MIN),double(INT32_MIN),0},hugeHi{double(INT32_MAX),double(INT32_MAX),0};
 check(!boundedFloatCellRange(hugeLo,hugeHi,1.,INT32_MIN,INT32_MAX,UINT64_MAX,UINT64_MAX,lo,hi));
}
