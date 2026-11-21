//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.04.01] MTLCreateSystemDefaultDevice — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Objective-C++ expresses Metal's retained object ownership. Encode computation into a
/// command buffer, commit it, and observe completion before reading shared output or recycling
/// resources. MPSMatrixMultiplication is the optimized library alternative to the sample shader.
/// Expected result: The MSL kernel and MPS both match the CPU. The command buffer status and
/// shared event are checked.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/metal_gemm/main.mm
/// Platform: macOS · Xcode tools and compatible Metal/MPS device
/// Build target: guide_7_04_01

#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <MetalPerformanceShaders/MetalPerformanceShaders.h>
#include <cmath>
#include <iostream>

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    @autoreleasepool {
        //# [7.04.01] MTLCreateSystemDefaultDevice: Obtains the default Metal device, when available on
        //# the host.
        /// [7.04.02] MTLDevice: The Metal device protocol creates device resources, libraries, pipelines
        /// and command queues.
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        if (!device || !MPSSupportsMTLDevice(device))
            return 2;
        /// [7.04.03] MTLCommandQueue: Produces command buffers for work submitted through that queue.
        id<MTLCommandQueue> queue = [device newCommandQueue];
        NSError *error = nil;
        NSString *source = @"#include <metal_stdlib>\nusing namespace metal;\n"
                           @"kernel void gemm(device const float* a [[buffer(0)]],"
                           @"device const float* b [[buffer(1)]], device float* c [[buffer(2)]],"
                           @"uint2 p [[thread_position_in_grid]]) {"
                           @"if (p.x>=4 || p.y>=4) return; float sum=0;"
                           @"for (uint k=0;k<4;++k) sum+=a[p.y*4+k]*b[k*4+p.x];"
                           @"c[p.y*4+p.x]=sum;}";
        id<MTLLibrary> lib = [device newLibraryWithSource:source options:nil error:&error];
        if (!lib) {
            NSLog(@"%@", error);
            return 1;
        }
        id<MTLFunction> fn = [lib newFunctionWithName:@"gemm"];
        if (!fn || !queue)
            return 1;
        /// [7.04.05] MTLComputePipelineState: Stores compiled compute state and exposes execution
        /// geometry limits.
        id<MTLComputePipelineState> pipeline = [device newComputePipelineStateWithFunction:fn
                                                                                     error:&error];
        if (!pipeline) {
            NSLog(@"%@", error);
            return 1;
        }
        constexpr NSUInteger side = 4;
        const NSUInteger width = pipeline.threadExecutionWidth;
        const NSUInteger threads = width >= 16 ? 16 : 4;
        if (threads > pipeline.maxTotalThreadsPerThreadgroup)
            return 2;
        float a[16], b[16];
        for (unsigned i = 0; i < 16; ++i) {
            a[i] = float(i % 5);
            b[i] = float(i % 3) - 1.f;
        }
        constexpr auto shared = MTLResourceStorageModeShared;
        /// [7.04.04] MTLBuffer: Represents a GPU-accessible allocation with a storage mode. Shared
        /// buffers can expose CPU-accessible contents.
        id<MTLBuffer> ab = [device newBufferWithBytes:a length:sizeof a options:shared];
        id<MTLBuffer> bb = [device newBufferWithBytes:b length:sizeof b options:shared];
        id<MTLBuffer> cb = [device newBufferWithLength:sizeof a options:shared];

        const NSUInteger row = [MPSMatrixDescriptor rowBytesFromColumns:side
                                                               dataType:MPSDataTypeFloat32];
        MPSMatrixDescriptor *desc =
            [MPSMatrixDescriptor matrixDescriptorWithRows:side
                                                  columns:side
                                                 rowBytes:row
                                                 dataType:MPSDataTypeFloat32];
        id<MTLBuffer> ma = [device newBufferWithLength:side * row options:shared];
        id<MTLBuffer> mb = [device newBufferWithLength:side * row options:shared];
        id<MTLBuffer> mc = [device newBufferWithLength:side * row options:shared];
        if (!ab || !bb || !cb || !ma || !mb || !mc)
            return 1;
        for (NSUInteger r = 0; r < side; ++r) {
            auto *x = reinterpret_cast<float *>(static_cast<char *>(ma.contents) + r * row);
            auto *y = reinterpret_cast<float *>(static_cast<char *>(mb.contents) + r * row);
            for (NSUInteger j = 0; j < side; ++j) {
                x[j] = a[r * side + j];
                y[j] = b[r * side + j];
            }
        }
        MPSMatrix *left = [[MPSMatrix alloc] initWithBuffer:ma descriptor:desc];
        MPSMatrix *right = [[MPSMatrix alloc] initWithBuffer:mb descriptor:desc];
        MPSMatrix *result = [[MPSMatrix alloc] initWithBuffer:mc descriptor:desc];
        /// [7.04.09] MPSMatrixMultiplication: Encodes a tuned Metal Performance Shaders matrix product
        /// into an existing command buffer.
        MPSMatrixMultiplication *mps = [[MPSMatrixMultiplication alloc] initWithDevice:device
                                                                         transposeLeft:NO
                                                                        transposeRight:NO
                                                                            resultRows:side
                                                                         resultColumns:side
                                                                       interiorColumns:side
                                                                                 alpha:1.
                                                                                  beta:0.];
        /// [7.04.08] MTLSharedEvent: Represents an ordered event value for GPU/CPU or cross-queue
        /// coordination where supported.
        id<MTLSharedEvent> fence = [device newSharedEvent];
        /// [7.04.07] MTLCommandBuffer: Records encoder work and submits it when committed. Completion
        /// status includes runtime failure.
        id<MTLCommandBuffer> command = [queue commandBuffer];
        if (!left || !right || !result || !mps || !fence || !command)
            return 1;
        /// [7.04.06] MTLComputeCommandEncoder: Encodes resources, compute state and dispatch geometry
        /// into a command buffer.
        id<MTLComputeCommandEncoder> compute = [command computeCommandEncoder];
        if (!compute)
            return 1;
        [compute setComputePipelineState:pipeline];
        [compute setBuffer:ab offset:0 atIndex:0];
        [compute setBuffer:bb offset:0 atIndex:1];
        [compute setBuffer:cb offset:0 atIndex:2];
        [compute dispatchThreads:MTLSizeMake(4, 4, 1)
            threadsPerThreadgroup:MTLSizeMake(4, threads / 4, 1)];
        [compute endEncoding];
        [mps encodeToCommandBuffer:command leftMatrix:left rightMatrix:right resultMatrix:result];
        [command encodeSignalEvent:fence value:1];
        [command commit];
        [command waitUntilCompleted];
        if (command.status != MTLCommandBufferStatusCompleted || fence.signaledValue < 1) {
            NSLog(@"%@", command.error);
            return 1;
        }
        const auto *native = static_cast<const float *>(cb.contents);
        for (NSUInteger r = 0; r < side; ++r) {
            const auto *tuned =
                reinterpret_cast<const float *>(static_cast<char *>(mc.contents) + r * row);
            for (NSUInteger c = 0; c < side; ++c) {
                double expected = 0;
                for (NSUInteger k = 0; k < side; ++k)
                    expected += double(a[r * side + k]) * b[k * side + c];
                if (!std::isfinite(native[r * side + c]) || !std::isfinite(tuned[c]) ||
                    std::abs(native[r * side + c] - expected) > 1e-5 ||
                    std::abs(tuned[c] - expected) > 1e-5)
                    return 1;
            }
        }
        std::cout << "Metal kernel and MPS agree with the CPU\n";
    }
    return 0;
}
