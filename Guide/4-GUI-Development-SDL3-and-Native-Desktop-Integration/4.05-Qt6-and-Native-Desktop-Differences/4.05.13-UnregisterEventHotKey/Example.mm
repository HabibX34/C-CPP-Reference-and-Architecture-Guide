//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [4.05.13] UnregisterEventHotKey — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: The menu remains usable when the global shortcut is unavailable. Quit unregisters
/// owned resources.
/// Expected result: The menu remains usable when the global shortcut is unavailable. Quit
/// unregisters owned resources.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/mac_tray/main.mm
/// Platform: macOS · Xcode command line tools and desktop session
/// Build target: guide_4_05_13

#import <AppKit/AppKit.h>
#include <Carbon/Carbon.h>

@interface Controller : NSObject
/// [4.05.11] NSStatusItem: Represents an item hosted in the macOS menu bar. A menu or button
/// action can provide app commands.
@property(nonatomic, strong) NSStatusItem *item;
@property(nonatomic, assign) EventHotKeyRef hotkey;
@property(nonatomic, assign) EventHandlerRef handler;
- (void)toggle:(id)sender;
- (void)quit:(id)sender;
@end

@implementation Controller
- (void)toggle:(id)sender {
    (void)sender;
    self.item.button.title = [self.item.button.title isEqualToString:@"Ref"] ? @"Active" : @"Ref";
}
- (void)quit:(id)sender {
    (void)sender;
    if (self.hotkey)
        //# [4.05.13] UnregisterEventHotKey: Releases a Carbon hotkey registration.
        UnregisterEventHotKey(self.hotkey);
    if (self.handler)
        RemoveEventHandler(self.handler);
    /// [4.05.10] NSStatusBar: Accesses the system status bar where an accessory app can create a
    /// status item.
    [[NSStatusBar systemStatusBar] removeStatusItem:self.item];
    [NSApp terminate:nil];
}
@end

static OSStatus activated(EventHandlerCallRef, EventRef event, void *opaque) {
    EventHotKeyID id{};
    const auto status = GetEventParameter(event, kEventParamDirectObject, typeEventHotKeyID,
                                          nullptr, sizeof id, nullptr, &id);
    if (status != noErr || id.signature != 0x43435246 || id.id != 1)
        return eventNotHandledErr;
    [(__bridge Controller *)opaque toggle:nil];
    return noErr;
}

/// Entry point: zero means success; nonzero reports usage or a failed contract.
int main() {
    @autoreleasepool {
        NSApplication *app = [NSApplication sharedApplication];
        [app setActivationPolicy:NSApplicationActivationPolicyAccessory];
        Controller *owner = [Controller new];
        owner.item =
            [[NSStatusBar systemStatusBar] statusItemWithLength:NSVariableStatusItemLength];
        owner.item.button.title = @"Ref";
        NSMenu *menu = [NSMenu new];
        NSMenuItem *toggle = [[NSMenuItem alloc] initWithTitle:@"Toggle"
                                                        action:@selector(toggle:)
                                                 keyEquivalent:@""];
        toggle.target = owner;
        [menu addItem:toggle];
        NSMenuItem *quit = [[NSMenuItem alloc] initWithTitle:@"Quit"
                                                      action:@selector(quit:)
                                               keyEquivalent:@"q"];
        quit.target = owner;
        [menu addItem:quit];
        owner.item.menu = menu;
        const EventTypeSpec event{kEventClassKeyboard, kEventHotKeyPressed};
        EventHandlerRef handler{};
        EventHotKeyRef hotkey{};
        if (InstallEventHandler(GetApplicationEventTarget(), activated, 1, &event,
                                (__bridge void *)owner, &handler) == noErr) {
            owner.handler = handler;
            const EventHotKeyID id{0x43435246, 1};
            /// [4.05.12] RegisterEventHotKey: Registers a Carbon hotkey that delivers an event to the
            /// supplied event target. The OS can reject reserved or already registered combinations.
            if (RegisterEventHotKey(kVK_ANSI_G, controlKey | optionKey, id,
                                    GetApplicationEventTarget(), 0, &hotkey) == noErr)
                owner.hotkey = hotkey;
            else
                NSLog(@"Shortcut unavailable. Use the menu.");
        }
        [app run];
    }
    return 0;
}
