//! SWIFT SYSTEMS REFERENCE | NO-EXCEPTION C ABI AND QUIESCENT CALLBACK TEARDOWN
#include "guide.h"
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <new>
#include <thread>

struct guide_engine { std::atomic<unsigned> references{1}; };
struct guide_worker {
    std::mutex mutex; std::condition_variable wake;
    bool cancelled=false;
    std::thread thread;
};
namespace {
int32_t fail(guide_error* error, int32_t code, const char* message) noexcept {
    if(error){error->code=code;std::snprintf(error->message,sizeof(error->message),"%s",message);}
    return code;
}
void clear(guide_error* error) noexcept { if(error){error->code=0;error->message[0]='\0';} }
}
extern "C" {
int32_t guide_get_api(uint32_t requested, size_t output_size, guide_api_v1* output) noexcept {
    if(requested!=1||!output||output_size<sizeof(guide_api_v1))return -1;
    *output={1,sizeof(guide_api_v1)};return 0;
}
guide_engine* guide_engine_create(guide_error* error) noexcept {
    clear(error);try{return new guide_engine;}catch(...){fail(error,-2,"allocation failed");return nullptr;}
}
void guide_engine_retain(guide_engine* engine) noexcept {
    if(engine)engine->references.fetch_add(1,std::memory_order_relaxed);
}
void guide_engine_release(guide_engine* engine) noexcept {
    if(engine&&engine->references.fetch_sub(1,std::memory_order_acq_rel)==1)delete engine;
}
int32_t guide_engine_sum(guide_engine* engine, const double* values, size_t count, double* output, guide_error* error) noexcept {
    clear(error);
    if(!engine||!output||(!values&&count)||count>1'048'576)return fail(error,-1,"invalid argument");
    double total=0;
    for(size_t i=0;i<count;++i){if(!std::isfinite(values[i]))return fail(error,-1,"nonfinite input");total+=values[i];}
    if(!std::isfinite(total))return fail(error,-1,"sum overflow");
    *output=total;return 0;
}
int32_t guide_copy_label(guide_engine* engine, guide_bytes* output, guide_error* error) noexcept {
    clear(error);if(!engine||!output)return fail(error,-1,"invalid argument");
    *output={nullptr,0};constexpr char label[]="native-owned bytes";
    auto* data=static_cast<uint8_t*>(std::malloc(sizeof(label)-1));
    if(!data)return fail(error,-2,"allocation failed");
    std::memcpy(data,label,sizeof(label)-1);*output={data,sizeof(label)-1};return 0;
}
void guide_bytes_release(guide_bytes* bytes) noexcept {
    if(bytes){std::free(bytes->data);*bytes={nullptr,0};}
}
guide_worker* guide_worker_start(uint32_t count, guide_callback callback, void* context, guide_error* error) noexcept {
    clear(error);
    if(!callback||count>100'000){fail(error,-1,"invalid worker request");return nullptr;}
    auto* worker=new(std::nothrow) guide_worker;
    if(!worker){fail(error,-2,"allocation failed");return nullptr;}
    try {
        worker->thread=std::thread([=]{
            bool cancelled=false;
            for(uint32_t i=0;i<count;++i){
                {std::unique_lock lock(worker->mutex);
                 if(worker->wake.wait_for(lock,std::chrono::milliseconds(1),[&]{return worker->cancelled;})){cancelled=true;break;}}
                callback(context,i,0); // Never call foreign code under the worker mutex.
            }
            {std::lock_guard lock(worker->mutex);cancelled=cancelled||worker->cancelled;}
            callback(context,count,cancelled?-1:1);
        });
    }catch(...){delete worker;fail(error,-2,"thread creation failed");return nullptr;}
    return worker;
}
void guide_worker_cancel(guide_worker* worker) noexcept {
    if(worker){std::lock_guard lock(worker->mutex);worker->cancelled=true;worker->wake.notify_all();}
}
int32_t guide_worker_destroy(guide_worker* worker) noexcept {
    if(!worker)return 0;
    if(worker->thread.get_id()==std::this_thread::get_id())return -1;
    guide_worker_cancel(worker);
    try { if(worker->thread.joinable())worker->thread.join(); } catch(...) { return -2; }
    delete worker;return 0; // No callback can access context after this point.
}
}
