//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [7.03.17] MoltenVK Portability Profile
//! ============================================================================
/// Index category: Presentation and Portability
/// Header / Library: <vulkan/vulkan.h> · Vulkan::Vulkan

//! Signature / Prototype
/// // VK_KHR_portability_enumeration and VK_KHR_portability_subset.

//! Definition and cost
/// Exposes a Vulkan portability implementation over Metal with an advertised feature subset.

//! Parameters, return value and failure states
/// Enable the enumeration extension and create flag if supported. Enable the device
/// portability-subset extension when advertised.
/// Discover the actual exposed features. MoltenVK is a separate dependency and deployment choice.

//! Platform and build
/// Windows and Linux · Vulkan 1.3 SDK and driver · optional MoltenVK portability test
/// From the repository root: cmake --build build --target guide_7_03_17
//# Complete program: Guide/7-GPU-Computing-for-AI-and-GUI/7.03-Vulkan-Compute-on-Windows-and-Linux/7.03.17-MoltenVK-Portability-Profile/Example.cpp
