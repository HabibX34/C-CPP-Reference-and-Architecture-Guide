#!/usr/bin/env python3
"""Generate a small multi-platform Xcode app project from the complete sources."""
from pathlib import Path
import hashlib, plistlib
ROOT=Path(__file__).resolve().parents[1]
APP=ROOT/'Examples/02-App'
def uid(name):return hashlib.sha1(name.encode()).hexdigest()[:24].upper()
def main():
    sources=['Application.swift','Lifecycle.swift','Rendering.swift','NativeControllers.swift','Persistence.swift']
    project=APP/'ReferenceApp.xcodeproj';project.mkdir(exist_ok=True)
    objects=[]
    def obj(name,body):objects.append(f'{uid(name)} = {{ {body} }};');return uid(name)
    for source in sources:
        obj('file:'+source,f'isa = PBXFileReference; lastKnownFileType = sourcecode.swift; path = "{source}"; sourceTree = "<group>";')
        obj('build:'+source,f'isa = PBXBuildFile; fileRef = {uid("file:"+source)};')
    obj('product','isa = PBXFileReference; explicitFileType = wrapper.application; path = ReferenceApp.app; sourceTree = BUILT_PRODUCTS_DIR;')
    obj('products',f'isa = PBXGroup; children = ({uid("product")},); name = Products; sourceTree = "<group>";')
    obj('group',f'isa = PBXGroup; children = ({",".join(uid("file:"+s) for s in sources)},{uid("products")},); sourceTree = "<group>";')
    obj('sources',f'isa = PBXSourcesBuildPhase; buildActionMask = 2147483647; files = ({",".join(uid("build:"+s) for s in sources)},); runOnlyForDeploymentPostprocessing = 0;')
    obj('frameworks','isa = PBXFrameworksBuildPhase; buildActionMask = 2147483647; files = (); runOnlyForDeploymentPostprocessing = 0;')
    obj('resources','isa = PBXResourcesBuildPhase; buildActionMask = 2147483647; files = (); runOnlyForDeploymentPostprocessing = 0;')
    for config in ['Debug','Release']:
        settings='CLANG_ENABLE_MODULES = YES; SWIFT_VERSION = 6.0; SWIFT_STRICT_CONCURRENCY = complete; '
        settings+='MACOSX_DEPLOYMENT_TARGET = 14.0; IPHONEOS_DEPLOYMENT_TARGET = 17.0; '
        settings+='SDKROOT = auto; SUPPORTED_PLATFORMS = "iphoneos iphonesimulator macosx"; TARGETED_DEVICE_FAMILY = "1,2"; '
        settings+='PRODUCT_BUNDLE_IDENTIFIER = org.reference.swiftguide; PRODUCT_NAME = ReferenceApp; '
        settings+='GENERATE_INFOPLIST_FILE = NO; INFOPLIST_FILE = Info.plist; CODE_SIGNING_ALLOWED = NO; '
        settings+='OTHER_LDFLAGS = ("$(inherited)", "-lsqlite3"); '
        settings+='SWIFT_OPTIMIZATION_LEVEL = '+('"-Onone"' if config=='Debug' else '"-O"')+'; '
        obj('target:'+config,f'isa = XCBuildConfiguration; buildSettings = {{ {settings} }}; name = {config};')
        obj('project:'+config,f'isa = XCBuildConfiguration; buildSettings = {{}}; name = {config};')
    for owner in ['target','project']:
        obj(owner+':list',f'isa = XCConfigurationList; buildConfigurations = ({uid(owner+":Debug")},{uid(owner+":Release")},); defaultConfigurationIsVisible = 0; defaultConfigurationName = Release;')
    obj('target',f'isa = PBXNativeTarget; buildConfigurationList = {uid("target:list")}; buildPhases = ({uid("sources")},{uid("frameworks")},{uid("resources")},); buildRules = (); dependencies = (); name = ReferenceApp; productName = ReferenceApp; productReference = {uid("product")}; productType = "com.apple.product-type.application";')
    obj('project',f'isa = PBXProject; attributes = {{ LastUpgradeCheck = 1600; }}; buildConfigurationList = {uid("project:list")}; compatibilityVersion = "Xcode 15.0"; developmentRegion = en; hasScannedForEncodings = 0; knownRegions = (en,Base); mainGroup = {uid("group")}; productRefGroup = {uid("products")}; projectDirPath = ""; projectRoot = ""; targets = ({uid("target")},);')
    content='// !$*UTF8*$!\n{ archiveVersion = 1; classes = {}; objectVersion = 56; objects = {\n'+'\n'.join(objects)+'\n}; rootObject = '+uid('project')+'; }\n'
    (project/'project.pbxproj').write_text(content)
    schemes=project/'xcshareddata/xcschemes';schemes.mkdir(parents=True,exist_ok=True)
    (schemes/'ReferenceApp.xcscheme').write_text(f'''<?xml version="1.0" encoding="UTF-8"?>
<Scheme LastUpgradeVersion="1600" version="1.7"><BuildAction parallelizeBuildables="YES" buildImplicitDependencies="YES"><BuildActionEntries><BuildActionEntry buildForTesting="YES" buildForRunning="YES" buildForProfiling="YES" buildForArchiving="YES" buildForAnalyzing="YES"><BuildableReference BuildableIdentifier="primary" BlueprintIdentifier="{uid('target')}" BuildableName="ReferenceApp.app" BlueprintName="ReferenceApp" ReferencedContainer="container:ReferenceApp.xcodeproj"/></BuildActionEntry></BuildActionEntries></BuildAction></Scheme>
''')
    info={'CFBundleIdentifier':'$(PRODUCT_BUNDLE_IDENTIFIER)','CFBundleExecutable':'$(EXECUTABLE_NAME)',
          'CFBundleName':'$(PRODUCT_NAME)','CFBundlePackageType':'APPL','CFBundleVersion':'1',
          'CFBundleShortVersionString':'1.0','NSHighResolutionCapable':True,'UILaunchScreen':{},
          'UIApplicationSceneManifest':{'UIApplicationSupportsMultipleScenes':True},
          'BGTaskSchedulerPermittedIdentifiers':['org.reference.app.refresh'],'UIBackgroundModes':['fetch'],
          'NSAppTransportSecurity':{'NSAllowsLocalNetworking':True}}
    (APP/'Info.plist').write_bytes(plistlib.dumps(info))
    print(project)
if __name__=='__main__':main()
