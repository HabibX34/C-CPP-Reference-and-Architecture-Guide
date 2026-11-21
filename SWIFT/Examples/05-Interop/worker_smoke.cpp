//! SWIFT SYSTEMS REFERENCE | CALLBACK QUIESCENCE AND IMMEDIATE COMPLETION
#include "guide.h"
#include <atomic>
#include <chrono>
#include <iostream>
#include <thread>
struct State { std::atomic<unsigned> calls{0}, terminal{0}; };
extern "C" void receive(void* context, std::uint32_t, std::int32_t status) {
    auto& state=*static_cast<State*>(context);
    state.calls.fetch_add(1,std::memory_order_relaxed);
    if(status)state.terminal.fetch_add(1,std::memory_order_relaxed);
}
int main(){
    for(unsigned count:{0U,100U}){
        State state;guide_error error{};
        auto* worker=guide_worker_start(count,receive,&state,&error);
        if(!worker)return 1;
        if(count)std::this_thread::sleep_for(std::chrono::milliseconds(3));
        guide_worker_cancel(worker);
        if(guide_worker_destroy(worker)!=0)return 1;
        const auto calls=state.calls.load();
        std::this_thread::sleep_for(std::chrono::milliseconds(3));
        if(state.calls.load()!=calls||state.terminal.load()!=1)return 1;
    }
    std::cout<<"callback quiescence and exactly one terminal event passed\n";
}
