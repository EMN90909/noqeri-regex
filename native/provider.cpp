/* SPDX-License-Identifier: Apache-2.0 */
#include <re2/re2.h>
#include <cstdint>
#include <cstddef>
#include <new>
#include <limits>

static RE2 *regex(uint64_t h){return reinterpret_cast<RE2*>(static_cast<uintptr_t>(h));}
extern "C" int32_t nq_re2_compile(void *pattern,size_t n,void *out){
    if(!out)return -1;*static_cast<uint64_t*>(out)=0;
    if((!pattern&&n)||n>65536)return -1;
    try {
        RE2::Options options;options.set_log_errors(false);options.set_encoding(RE2::Options::EncodingUTF8);options.set_max_mem(8*1024*1024);
        auto *r=new RE2(re2::StringPiece(n?static_cast<const char*>(pattern):"",n),options);
        if(!r->ok()){delete r;return -2;}
        *static_cast<uint64_t*>(out)=static_cast<uint64_t>(reinterpret_cast<uintptr_t>(r));return 0;
    }catch(...){return -3;}
}
extern "C" void nq_re2_close(uint64_t h){if(h)delete regex(h);}
extern "C" int32_t nq_re2_full(uint64_t h,void *text,size_t n){
    if(!h||(!text&&n)||n>static_cast<size_t>(INT32_MAX))return -1;
    try{return RE2::FullMatch(re2::StringPiece(n?static_cast<const char*>(text):"",n),*regex(h))?1:0;}catch(...){return -3;}
}
extern "C" int32_t nq_re2_search(uint64_t h,void *text,size_t n,void *out_start,void *out_end){
    if(!h||(!text&&n)||!out_start||!out_end||n>static_cast<size_t>(INT32_MAX))return -1;
    try {
        const char *p=n?static_cast<const char*>(text):"";
        re2::StringPiece haystack(p,n),match;
        if(!regex(h)->Match(haystack,0,n,RE2::UNANCHORED,&match,1))return 0;
        size_t start=match.data()?static_cast<size_t>(match.data()-p):0;
        *static_cast<size_t*>(out_start)=start;*static_cast<size_t*>(out_end)=start+match.size();return 1;
    }catch(...){return -3;}
}
