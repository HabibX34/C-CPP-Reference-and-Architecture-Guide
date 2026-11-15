//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! AppKit menu bar item and Carbon hotkey
//! ============================================================================
/// Target  macOS · Xcode command line tools and desktop session
/// Source document  Docs/C_and_CPP_Reference_Complete.docx
/// Markers  //! headings, /// explanations, //# examples.
/// The menu remains usable when the global shortcut is unavailable. Quit unregisters owned
/// resources.
/// Build instructions and target names are in Guide/Examples/README.md.
//# Complete worked example

#import <AppKit/AppKit.h>
#include <Carbon/Carbon.h>

@interface Controller : NSObject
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
        UnregisterEventHotKey(self.hotkey);
    if (self.handler)
        RemoveEventHandler(self.handler);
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
