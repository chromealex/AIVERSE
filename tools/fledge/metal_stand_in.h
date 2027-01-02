#pragma once
// Stands in for <metal_stdlib>, so that clang can read the Metal texts of the engine where there is no Mac (tools/fledge/metal_check.py).
// It has the names and types that these texts use and no bodies: it shows what does not compile, not what is calculated.
typedef unsigned int uint; typedef unsigned char uchar; typedef unsigned short ushort; typedef unsigned long ulong; typedef __SIZE_TYPE__ size_t;
typedef unsigned int uint32_t; typedef int int32_t; typedef unsigned char uint8_t; typedef unsigned short uint16_t; typedef long int64_t; typedef unsigned long uint64_t;typedef short int16_t;
#define VEC(T,N) typedef T N##2 __attribute__((ext_vector_type(2))); typedef T N##3 __attribute__((ext_vector_type(3))); typedef T N##4 __attribute__((ext_vector_type(4)));
VEC(float,float) VEC(int,int) VEC(uint,uint) VEC(uchar,uchar) VEC(ushort,ushort) VEC(short,short)
typedef float half; VEC(float,half) typedef int2 bool2; typedef int3 bool3; typedef int4 bool4;
template<class T> struct tr{static constexpr int n=1; typedef T e;};
#define TR(T,N) template<> struct tr<N##2>{static constexpr int n=2;typedef T e;};template<> struct tr<N##3>{static constexpr int n=3;typedef T e;};template<> struct tr<N##4>{static constexpr int n=4;typedef T e;};
TR(float,float) TR(int,int) TR(uint,uint) TR(uchar,uchar) TR(ushort,ushort) TR(short,short)
template<class A,class B> struct same_{static constexpr bool v=false;}; template<class A> struct same_<A,A>{static constexpr bool v=true;};
template<bool B,class T=int> struct en{}; template<class T> struct en<true,T>{typedef T t;};
template<class T,int N> struct vecof; 
#define VO(T,N) template<> struct vecof<T,2>{typedef N##2 t;};template<> struct vecof<T,3>{typedef N##3 t;};template<> struct vecof<T,4>{typedef N##4 t;};
VO(float,float) VO(int,int) VO(uint,uint) VO(uchar,uchar) VO(ushort,ushort) VO(short,short)
template<class T> struct vecof<T,1>{typedef T t;};
template<class V> struct strip{typedef V t;}; template<class V> struct strip<const V>{typedef V t;}; template<class V> struct strip<V&>{typedef V t;}; template<class V> struct strip<const V&>{typedef V t;};
template<class V,class... A> constexpr V mk(A... a){ typedef typename tr<V>::e E; constexpr int N=tr<V>::n; constexpr int count=(tr<A>::n+...);
 V r={}; if constexpr(sizeof...(A)==1&&count==1){((r=V((E)a)),...);} else { static_assert(count==N,"wrong number of components"); static_assert(sizeof...(A)==1||(true),""); int i=0; ([&]{ if constexpr(tr<A>::n==1) r[i++]=(E)a; else for(int k=0;k<tr<A>::n;++k) r[i++]=(E)a[k]; }(),...);} return r; }
struct packed_float2{float v[2];operator float2()const{return {v[0],v[1]};}float operator[](int i)const{return v[i];}}; struct packed_float3{float v[3];operator float3()const{return {v[0],v[1],v[2]};}float operator[](int i)const{return v[i];}}; struct packed_float4{float v[4];operator float4()const{return {v[0],v[1],v[2],v[3]};}float operator[](int i)const{return v[i];}};
template<> struct tr<packed_float2>{static constexpr int n=2;typedef float e;};template<> struct tr<packed_float3>{static constexpr int n=3;typedef float e;};template<> struct tr<packed_float4>{static constexpr int n=4;typedef float e;};
struct float3x3; struct float4x4{float4 c[4];float4x4()=default;float4x4(float4 a,float4 b,float4 d,float4 e):c{a,b,d,e}{}explicit float4x4(float f){} float4&operator[](int i){return c[i];}const float4&operator[](int i)const{return c[i];}};
struct float3x3{float3 c[3];float3x3()=default;float3x3(float3 a,float3 b,float3 d):c{a,b,d}{} float3&operator[](int i){return c[i];}const float3&operator[](int i)const{return c[i];}};
struct float2x2{float2 c[2];float2x2(float2 a,float2 b):c{a,b}{}float2&operator[](int i){return c[i];}const float2&operator[](int i)const{return c[i];}};
float4 operator*(float4x4,float4);float4 operator*(float4,float4x4);float3 operator*(float3x3,float3);float3 operator*(float3,float3x3);float4x4 operator*(float4x4,float4x4);float2 operator*(float2x2,float2);float3x3 operator*(float3x3,float3x3);
float4x4 transpose(float4x4);float3x3 transpose(float3x3);
namespace metal{
#define IFV(R) template<class T,typename en<!same_<typename tr<T>::e,bool>::v,int>::t=0> R
#define F1(f) float f(int)=delete;float f(uint)=delete;float f(float);float2 f(float2);float3 f(float3);float4 f(float4);
F1(floor)F1(fract)F1(sqrt)F1(rsqrt)F1(exp)F1(exp2)F1(log)F1(log2)F1(log10)F1(sin)F1(cos)F1(tan)F1(asin)F1(acos)F1(atan)F1(normalize)F1(ceil)F1(round)F1(trunc)F1(saturate)F1(sign)F1(dfdx)F1(dfdy)F1(fwidth)F1(rint)F1(sinh)F1(cosh)F1(tanh)
#define G1(f) float f(float);float2 f(float2);float3 f(float3);float4 f(float4);int f(int);int2 f(int2);int3 f(int3);int4 f(int4);
G1(abs)
#define F2(f,T) T f(T,T);T##2 f(T##2,T##2);T##3 f(T##3,T##3);T##4 f(T##4,T##4);
#define FS(f,T) T##2 f(T##2,T);T##3 f(T##3,T);T##4 f(T##4,T);T##2 f(T,T##2);T##3 f(T,T##3);T##4 f(T,T##4);
F2(min,float)F2(max,float)FS(min,float)FS(max,float)F2(min,int)F2(max,int)F2(min,uint)F2(max,uint)F2(pow,float)F2(atan2,float)F2(fmod,float)F2(step,float)FS(step,float)F2(reflect,float)F2(fmin,float)F2(fmax,float)
#define F3(f,T) T f(T,T,T);T##2 f(T##2,T##2,T##2);T##3 f(T##3,T##3,T##3);T##4 f(T##4,T##4,T##4);
F3(clamp,float)F3(clamp,int)F3(clamp,uint)F3(mix,float)F3(smoothstep,float)F3(fma,float)
float2 clamp(float2,float,float);float3 clamp(float3,float,float);float4 clamp(float4,float,float);float2 mix(float2,float2,float);float3 mix(float3,float3,float);float4 mix(float4,float4,float);float3 smoothstep(float,float,float3);
float2 refract(float2,float2,float);float3 refract(float3,float3,float);
float dot(float2,float2);float dot(float3,float3);float dot(float4,float4);float length(float2);float length(float3);float length(float4);float distance(float3,float3);float distance(float2,float2);float length_squared(float3);
float3 cross(float3,float3);
bool isinf(float);bool isnan(float);bool isfinite(float);bool4 isfinite(float4);bool3 isfinite(float3);bool2 isfinite(float2);bool4 isnan(float4);bool4 isinf(float4);bool3 isnan(float3);bool3 isinf(float3);
bool any(bool2);bool any(bool3);bool any(bool4);bool all(bool2);bool all(bool3);bool all(bool4);
template<class T> T select(T a,T b,bool c);
#define SV(T) T##2 select(T##2,T##2,bool2);T##3 select(T##3,T##3,bool3);T##4 select(T##4,T##4,bool4);
SV(float)SV(int)SV(uint)
template<class A,class B> A as_type_(B);
uint popcount(uint);uint ctz(uint);uint clz(uint);uint reverse_bits(uint);uint extract_bits(uint,uint,uint);
float4 unpack_unorm4x8_to_float(uint);uint pack_float_to_unorm4x8(float4);float2 unpack_unorm2x16_to_float(uint);
float modf(float,float&);float ldexp(float,int);float powr(float,float);float3 powr(float3,float3);
enum class coord{normalized,pixel};enum class address{repeat,clamp_to_edge,clamp_to_zero,mirrored_repeat,clamp_to_border};enum class filter{linear,nearest};enum class mip_filter{linear,nearest,none};enum class compare_func{less,less_equal,greater,greater_equal,always};enum class min_filter{linear,nearest};enum class mag_filter{linear,nearest};
struct sampler{sampler()=default;template<class... A> constexpr sampler(A...){}};struct max_anisotropy{constexpr max_anisotropy(int){}};
struct level{explicit level(float);};struct gradient2d{gradient2d(float2,float2);};struct bias{explicit bias(float);};struct gradientcube{gradientcube(float3,float3);};
enum class access{sample,read,write,read_write};enum class component{x,y,z,w};
template<class T,access A=access::sample> struct texture2d{typedef typename vecof<T,4>::t V;V sample(sampler,float2)const;V sample(sampler,float2,level)const;V sample(sampler,float2,gradient2d)const;V sample(sampler,float2,bias)const;V sample(sampler,float2,int2)const;V sample(sampler,float2,level,int2)const;V read(uint2,uint=0)const;void write(V,uint2)const;uint get_width(uint=0)const;uint get_height(uint=0)const;uint get_num_mip_levels()const;V gather(sampler,float2,int2=int2{0,0},component=component::x)const;};
template<class T,access A=access::sample> struct texture2d_array{typedef typename vecof<T,4>::t V;V sample(sampler,float2,uint)const;V sample(sampler,float2,uint,level)const;V sample(sampler,float2,uint,gradient2d)const;V read(uint2,uint,uint=0)const;void write(V,uint2,uint)const;uint get_width(uint=0)const;uint get_height(uint=0)const;uint get_num_mip_levels()const;uint get_array_size()const;};
template<class T,access A=access::sample> struct texture3d{typedef typename vecof<T,4>::t V;V sample(sampler,float3)const;V sample(sampler,float3,level)const;V read(uint3,uint=0)const;void write(V,uint3)const;uint get_width(uint=0)const;uint get_height(uint=0)const;uint get_depth(uint=0)const;};
template<class T,access A=access::sample> struct texturecube{typedef typename vecof<T,4>::t V;V sample(sampler,float3)const;V sample(sampler,float3,level)const;};
template<class T,access A=access::sample> struct depth2d{T sample(sampler,float2)const;T sample(sampler,float2,level)const;T read(uint2,uint=0)const;T sample_compare(sampler,float2,float)const;T sample_compare(sampler,float2,float,level)const;float4 gather(sampler,float2,int2=int2{0,0})const;float4 gather_compare(sampler,float2,float,int2=int2{0,0})const;uint get_width(uint=0)const;uint get_height(uint=0)const;};
template<class T,access A=access::sample> struct depth2d_array{T sample(sampler,float2,uint)const;T sample(sampler,float2,uint,level)const;T read(uint2,uint,uint=0)const;T sample_compare(sampler,float2,uint,float)const;T sample_compare(sampler,float2,uint,float,level)const;uint get_width(uint=0)const;uint get_height(uint=0)const;};
template<class T,int N> struct array{const T& operator[](uint)const;};
namespace topology{enum t{triangle,line,point};}
template<class V,class P,int N,int M,topology::t K> struct mesh{void set_index(uint,uint);void set_vertex(uint,V);void set_primitive_count(uint);};
namespace precise{template<class T> T divide(T,T);float2 divide(float2,float);using metal::sqrt;using metal::floor;using metal::normalize;using metal::isnan;}
namespace fast{using metal::sqrt;}
enum memory_order{memory_order_relaxed};template<class T> struct atomic{T v;};typedef atomic<uint> atomic_uint;typedef atomic<int> atomic_int;
#define AT(f) template<class T,class V> T f(atomic<T>*,V,memory_order);
AT(atomic_fetch_add_explicit)AT(atomic_fetch_sub_explicit)AT(atomic_fetch_min_explicit)AT(atomic_fetch_max_explicit)AT(atomic_fetch_or_explicit)AT(atomic_fetch_and_explicit)AT(atomic_fetch_xor_explicit)AT(atomic_exchange_explicit)
template<class T,class V> void atomic_store_explicit(atomic<T>*,V,memory_order);template<class T> T atomic_load_explicit(const atomic<T>*,memory_order);
template<class T,class V> bool atomic_compare_exchange_weak_explicit(atomic<T>*,T*,V,memory_order,memory_order);
enum class mem_flags{mem_none,mem_device,mem_threadgroup,mem_texture};void threadgroup_barrier(mem_flags);
namespace raytracing{enum class intersection_type{none,triangle,bounding_box,curve};enum class forced_opacity{none,opaque,non_opaque};enum class triangle_cull_mode{none,front,back};enum class opacity_cull_mode{none,opaque,non_opaque};
enum class geometry_type{none,triangle,bounding_box,curve,all};struct triangle_data{};struct instancing{};struct instance_acceleration_structure{};struct ray{ray(float3,float3,float,float);};
struct intersection_params{void assume_geometry_type(geometry_type);void force_opacity(forced_opacity);void accept_any_intersection(bool);void set_triangle_cull_mode(triangle_cull_mode);void set_opacity_cull_mode(opacity_cull_mode);};
template<class... T> struct intersection_query{void reset(ray,instance_acceleration_structure,uint,intersection_params);bool next();void abort();void commit_triangle_intersection();
#define RQ(K) intersection_type get_##K##_intersection_type();uint get_##K##_user_instance_id();uint get_##K##_instance_id();uint get_##K##_geometry_id();uint get_##K##_primitive_id();float2 get_##K##_triangle_barycentric_coord();bool is_##K##_triangle_front_facing();
RQ(candidate)RQ(committed)float get_candidate_triangle_distance();float get_committed_distance();};}
}
void discard_();
#define discard_fragment() discard_()
#define constant const
#define device
#define thread
#define threadgroup
#define vertex
#define fragment
#define kernel
#define __METAL_VERSION__ 300
#define FLT_MAX 3.4e38f
#define INFINITY __builtin_inff()
// The slot of a parameter: Metal has only so many (metal_check.py).
template<class T,int N,int Most> struct nemi_slot{static_assert(N<Most,"Metal has no such slot"); typedef T type;};
