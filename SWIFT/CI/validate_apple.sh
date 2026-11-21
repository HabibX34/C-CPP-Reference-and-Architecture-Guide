#!/bin/sh
# Complete source validation on macOS with Xcode selected by xcode-select.
set -eu
GUIDE_ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
GUIDE_TEMP=$(mktemp -d "${TMPDIR:-/tmp}/swift-guide.XXXXXX")
trap 'rm -rf "$GUIDE_TEMP"' EXIT HUP INT TERM
swift --version
xcodebuild -version
for GUIDE_FILE in Memory ARC Buffers Concurrency NewMemory; do
  swiftc -swift-version 6 -strict-concurrency=complete -parse-as-library \
    "$GUIDE_ROOT/Examples/01-Core/$GUIDE_FILE.swift" -o "$GUIDE_TEMP/$GUIDE_FILE"
  "$GUIDE_TEMP/$GUIDE_FILE"
done
for GUIDE_FILE in Framing Serialization; do
  swiftc -swift-version 6 -strict-concurrency=complete -parse-as-library \
    "$GUIDE_ROOT/Examples/03-Network/$GUIDE_FILE.swift" -o "$GUIDE_TEMP/$GUIDE_FILE"
  "$GUIDE_TEMP/$GUIDE_FILE"
done
swiftc -swift-version 6 -strict-concurrency=complete -parse-as-library \
  "$GUIDE_ROOT/Examples/03-Network/HTTPClient.swift" \
  "$GUIDE_ROOT/Examples/03-Network/HTTPFixture.swift" -o "$GUIDE_TEMP/http-fixture"
"$GUIDE_TEMP/http-fixture"
swiftc -swift-version 6 -strict-concurrency=complete -parse-as-library \
  "$GUIDE_ROOT/Examples/03-Network/Authentication.swift" \
  "$GUIDE_ROOT/Examples/03-Network/AuthFixture.swift" -o "$GUIDE_TEMP/auth-fixture"
"$GUIDE_TEMP/auth-fixture"
swiftc -swift-version 6 -strict-concurrency=complete -parse-as-library \
  "$GUIDE_ROOT/Examples/02-App/Persistence.swift" \
  "$GUIDE_ROOT/Examples/02-App/PersistenceFixture.swift" -lsqlite3 -o "$GUIDE_TEMP/persistence"
"$GUIDE_TEMP/persistence"
swiftc -swift-version 6 -strict-concurrency=complete -parse-as-library \
  "$GUIDE_ROOT/Examples/04-Native/Process.swift" -o "$GUIDE_TEMP/process"
"$GUIDE_TEMP/process" /usr/bin/python3 "$GUIDE_ROOT/Examples/04-Native/flood.py"
swiftc -swift-version 6 -strict-concurrency=complete -parse-as-library -emit-module \
  "$GUIDE_ROOT/Examples/04-Native/PipeWriter.swift" -o "$GUIDE_TEMP/PipeWriter.swiftmodule"
swiftc -swift-version 6 -strict-concurrency=complete -parse-as-library -emit-module \
  "$GUIDE_ROOT/Examples/04-Native/NetworkConnection.swift" -o "$GUIDE_TEMP/NetworkConnection.swiftmodule"
(cd "$GUIDE_ROOT/Examples/05-Interop/NativePackage" && swift run native-bridge-demo)
(cd "$GUIDE_ROOT/Examples/05-Interop/CppPackage" && swift run CppDemo)
python3 "$GUIDE_ROOT/Scripts/make_apple_project.py"
xcodebuild -project "$GUIDE_ROOT/Examples/02-App/ReferenceApp.xcodeproj" \
  -scheme ReferenceApp -destination 'generic/platform=macOS' -derivedDataPath "$GUIDE_TEMP/mac" \
  CODE_SIGNING_ALLOWED=NO build
xcodebuild -project "$GUIDE_ROOT/Examples/02-App/ReferenceApp.xcodeproj" \
  -scheme ReferenceApp -destination 'generic/platform=iOS Simulator' -derivedDataPath "$GUIDE_TEMP/ios" \
  CODE_SIGNING_ALLOWED=NO build
# Optional dependency-resolution and service checks:
# (cd "$GUIDE_ROOT/Examples/03-Network/GRPC" && swift build)
# Terminal 1: swift run MeterDemo serve; terminal 2: swift run MeterDemo
# Artifact pipeline: sh "$GUIDE_ROOT/Examples/05-Interop/build_xcframework.sh"
