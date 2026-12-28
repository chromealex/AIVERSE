#!/usr/bin/env python3
"""The iOS app must declare the scene life cycle (UIKit of the iOS 27 SDK stops an app without it at launch), and the
class it names must exist. Text only, runs on every host."""
import plistlib
import re
from pathlib import Path

root = Path(__file__).resolve().parents[2]
template = (root / "platform/ios/Info.plist.in").read_text(encoding="utf-8")
plist = plistlib.loads(re.sub(r"\$\{\w+\}", "", template).encode())
manifest = plist["UIApplicationSceneManifest"]
assert manifest["UIApplicationSupportsMultipleScenes"] is False, "one window and one GPU device per game"
(scene,) = manifest["UISceneConfigurations"]["UIWindowSceneSessionRoleApplication"]
source = (root / "engine/platform/ios/PlatformIOS.mm").read_text(encoding="utf-8")
delegate = re.search(rf"@implementation {scene['UISceneDelegateClassName']}\b(.*?)@end", source, re.S)
assert delegate, "Info.plist names a scene delegate that PlatformIOS.mm does not implement"
for method in ("willConnectToSession", "sceneWillResignActive", "sceneDidBecomeActive", "openURLContexts", "continueUserActivity"):
    assert method in delegate[1], f"scene delegate: {method} is missing"
print("ios scene life cycle: ok")
