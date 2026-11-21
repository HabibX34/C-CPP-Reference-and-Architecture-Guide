//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! Metal compute and MPS matrix comparison
//! ============================================================================
/// Target  macOS · Xcode tools and compatible Metal/MPS device
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The MSL kernel and MPS both match the CPU. The command buffer status and shared event are
/// checked.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <MetalPerformanceShaders/MetalPerformanceShaders.h>
#include <cmath>
#include <iostream>

int main() {
    @autoreleasepool {
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        if (!device || !MPSSupportsMTLDevice(device))
            return 2;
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
        MPSMatrixMultiplication *mps = [[MPSMatrixMultiplication alloc] initWithDevice:device
                                                                         transposeLeft:NO
                                                                        transposeRight:NO
                                                                            resultRows:side
                                                                         resultColumns:side
                                                                       interiorColumns:side
                                                                                 alpha:1.
                                                                                  beta:0.];
        id<MTLSharedEvent> fence = [device newSharedEvent];
        id<MTLCommandBuffer> command = [queue commandBuffer];
        if (!left || !right || !result || !mps || !fence || !command)
            return 1;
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
