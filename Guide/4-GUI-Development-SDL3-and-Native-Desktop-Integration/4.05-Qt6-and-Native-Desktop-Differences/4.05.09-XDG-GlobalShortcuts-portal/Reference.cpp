//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.09] XDG GlobalShortcuts portal
//! ============================================================================
/// Index category: Linux Desktop Integration
/// Header / Library: org.freedesktop.portal.GlobalShortcuts · session D-Bus

//! Signature / Prototype
/// CreateSession(a{sv}) -> o
/// BindShortcuts(o, a(sa{sv}), s, a{sv}) -> o

//! Definition and cost
/// Negotiates shortcuts through a desktop portal with a session handle and asynchronous
/// Request.Response signals. The compositor decides availability and authorization.

//! Parameters, return value and failure states
/// Subscribe before issuing requests, use unique tokens, provide shortcut descriptions and handle
/// approval or denial. Listen for Activated on the matching session.
/// Methods return request object paths. Responses and activation arrive asynchronously. Close the
/// session at shutdown.

//! Platform and build
/// Linux desktop with GlobalShortcuts portal and Qt DBus
/// From the repository root: cmake --build build --target guide_4_05_09
//# Complete program: Guide/4-GUI-Development-SDL3-and-Native-Desktop-Integration/4.05-Qt6-and-Native-Desktop-Differences/4.05.09-XDG-GlobalShortcuts-portal/Example.cpp
