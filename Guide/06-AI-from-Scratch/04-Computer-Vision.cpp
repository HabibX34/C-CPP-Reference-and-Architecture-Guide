//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [6.04] Computer Vision
//! ============================================================================
/// Reference chapter. Read each entry, then open its named example.
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.

//! Data and Layout

//! ================================================================
//! [6.04.01] ImageBatch
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// struct ImageBatch;
///
//! Core Definition
/// Holds grayscale image tensors and their aligned labels in the example. Images have explicit
/// height and width.
//! Parameters and Return Value
/// Keep labels aligned during split, shuffle and augmentation. Add channels and layout metadata for
/// color input.
/// Provides owned image storage. Inconsistent shapes or labels fail validation.
//# Complete example  Guide/Examples/vision/main.cpp

//! ================================================================
//! [6.04.02] normalize_image
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// Tensor normalize_image(const Tensor& image, double mean, double scale);
///
//! Core Definition
/// Applies (pixel-mean)/scale to each element. Frozen training statistics should be reused for
/// validation.
//! Parameters and Return Value
/// Pass a finite mean and positive finite scale.
/// Returns a normalized image tensor.
//# Complete example  Guide/Examples/vision/main.cpp

//! ================================================================
//! [6.04.03] random_crop
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// Tensor random_crop(const Tensor& image, std::size_t h, std::size_t w, std::mt19937& rng);
///
//! Core Definition
/// Samples a valid upper-left coordinate and copies a crop. This is a simple spatial augmentation.
//! Parameters and Return Value
/// Pass nonzero extents within the image and a seeded generator. Translate boxes alongside pixels
/// for detection datasets.
/// Returns the crop or throws on shape mismatch.
//# Complete example  Guide/Examples/vision/main.cpp

//! Convolution and Pooling

//! ================================================================
//! [6.04.04] conv2d
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// Tensor conv2d(const Tensor& x, const Tensor& kernel);
///
//! Core Definition
/// Computes valid one-channel, stride-one cross-correlation. Deep-learning frameworks commonly call
/// this convolution.
//! Parameters and Return Value
/// Pass a kernel no larger than the input in either dimension. Generalize padding, channels and
/// stride explicitly.
/// Returns a matrix with dimensions input−kernel+1 per axis.
//# Complete example  Guide/Examples/vision/main.cpp

//! ================================================================
//! [6.04.05] conv2d_backward
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// ConvGrad conv2d_backward(const Tensor& x, const Tensor& kernel, const Tensor& dy);
///
//! Core Definition
/// Accumulates input and kernel gradients using the forward indexing map. Each output adjoint
/// contributes to all receptive-field operands.
//! Parameters and Return Value
/// Pass the exact forward input, weights and output adjoints. Validate dy dimensions.
/// Returns input and kernel adjoint matrices.
//# Complete example  Guide/Examples/vision/main.cpp

//! ================================================================
//! [6.04.06] max_pool2d
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// Pool max_pool2d(const Tensor& x);
///
//! Core Definition
/// Applies 2×2 stride-two max pooling and stores an argmax index per output for backpropagation.
//! Parameters and Return Value
/// Pass even dimensions at least two. Use a deterministic tie policy.
/// Returns pooled values and the selected indices. Backprop sends gradients to the saved choices.
//# Complete example  Guide/Examples/vision/main.cpp

//! ================================================================
//! [6.04.07] ConvNet
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// struct ConvNet;
///
//! Core Definition
/// Combines convolution, ReLU, max pooling and an affine output. Its training step updates both
/// convolution and output weights.
//! Parameters and Return Value
/// Pass the fixed-size fixture images and binary targets. Validate shape, calculate logits and
/// backpropagate through saved pooling decisions.
/// Returns a logit or training loss. The fixture distinguishes horizontal and vertical patterns.
//# Complete example  Guide/Examples/vision/main.cpp

//! Detection and Evaluation

//! ================================================================
//! [6.04.08] intersection_over_union
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// double intersection_over_union(const Box& a, const Box& b);
///
//! Core Definition
/// Computes intersection area divided by union area for axis-aligned boxes.
//! Parameters and Return Value
/// Use consistent coordinates and finite nonnegative box areas. Convert model outputs to one
/// coordinate system.
/// Returns overlap in [0,1]. A zero union yields zero in this example.
//# Complete example  Guide/Examples/vision/main.cpp

//! ================================================================
//! [6.04.09] non_max_suppression
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// std::vector<Detection> non_max_suppression(std::vector<Detection> candidates, double threshold);
///
//! Core Definition
/// Greedily keeps high-score detections and suppresses overlapping candidates in the same image and
/// class.
//! Parameters and Return Value
/// Pass valid scores and threshold in [0,1]. Stable score ordering gives deterministic ties.
/// Returns kept detections. NMS is postprocessing and does not train a detector.
//# Complete example  Guide/Examples/vision/main.cpp

//! ================================================================
//! [6.04.10] mean_average_precision
/// Header / Library  main.cpp and math.hpp · guide C++20 vision kernels
///
//! Signature / Prototype
/// double mean_average_precision(std::vector<Detection> predictions, const std::vector<Detection>& truth, double threshold);
///
//! Core Definition
/// Computes per-class AP from ranked one-to-one matches, then averages classes with ground truth.
/// The lab uses one IoU threshold.
//! Parameters and Return Value
/// Use a declared matching rule and split. COCO-style reporting additionally averages multiple IoU
/// thresholds and uses its specified recall grid.
/// Returns mAP for the stated protocol. An empty ground-truth set is rejected.
//# Complete example  Guide/Examples/vision/main.cpp
