#!/bin/sh
# Build-only pipeline. Signing/notarization are distribution steps with owned identities.
set -eu
GUIDE_BUILD_ROOT=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
GUIDE_OUTPUT="$GUIDE_BUILD_ROOT/build"
GUIDE_NATIVE="$GUIDE_BUILD_ROOT/NativePackage/Native"
mkdir -p "$GUIDE_OUTPUT"
for GUIDE_VARIANT in ios simulator macos; do
    case "$GUIDE_VARIANT" in
      ios) GUIDE_SDK=iphoneos; GUIDE_ARCHS=arm64; GUIDE_DEST='generic/platform=iOS'; GUIDE_MIN=17.0 ;;
      simulator) GUIDE_SDK=iphonesimulator; GUIDE_ARCHS='arm64;x86_64'; GUIDE_DEST='generic/platform=iOS Simulator'; GUIDE_MIN=17.0 ;;
      macos) GUIDE_SDK=macosx; GUIDE_ARCHS='arm64;x86_64'; GUIDE_DEST='generic/platform=macOS'; GUIDE_MIN=14.0 ;;
    esac
    cmake -S "$GUIDE_NATIVE" -B "$GUIDE_OUTPUT/$GUIDE_VARIANT" -G Xcode \
      -DCMAKE_OSX_SYSROOT="$GUIDE_SDK" -DCMAKE_OSX_ARCHITECTURES="$GUIDE_ARCHS" \
      -DCMAKE_OSX_DEPLOYMENT_TARGET="$GUIDE_MIN"
    xcodebuild archive -project "$GUIDE_OUTPUT/$GUIDE_VARIANT/GuideNative.xcodeproj" \
      -scheme GuideNative -configuration Release -destination "$GUIDE_DEST" \
      -archivePath "$GUIDE_OUTPUT/$GUIDE_VARIANT.xcarchive" \
      SKIP_INSTALL=NO BUILD_LIBRARY_FOR_DISTRIBUTION=YES CODE_SIGNING_ALLOWED=NO \
      DEBUG_INFORMATION_FORMAT=dwarf-with-dsym
    test -d "$GUIDE_OUTPUT/$GUIDE_VARIANT.xcarchive/Products/Library/Frameworks/GuideNative.framework"
done
# Each archive is a distinct platform variant. Never lipo device and simulator together.
xcodebuild -create-xcframework \
  -framework "$GUIDE_OUTPUT/ios.xcarchive/Products/Library/Frameworks/GuideNative.framework" \
  -framework "$GUIDE_OUTPUT/simulator.xcarchive/Products/Library/Frameworks/GuideNative.framework" \
  -framework "$GUIDE_OUTPUT/macos.xcarchive/Products/Library/Frameworks/GuideNative.framework" \
  -output "$GUIDE_OUTPUT/GuideNative.xcframework"
