// SPDX-License-Identifier: GPL-3.0-or-later

// ---------------------------------------------------------------------------------------------
// Native glue (lane Y2), appended to the wwmous unit: WinMain (yr/glue/startup_winmain.inc)
// makes the mouse here, where gamemd.exe's WWMouseClass (wwmous.h) is the one in scope.
// 0x006BDEF9: new WWMouseClass(VisibleSurface, MainWindow), then its Hide_Mouse (slot 3).
// ---------------------------------------------------------------------------------------------
struct VirtualObject;

// Test scaffolding (lane P111, as Red Alert 2's lane C23 cursor stress): RA2_NATIVE_TEST_CURSOR_JITTER
// moves the cursor one pixel on every GetCursorPos (port/src/user32.cpp) and calls this, so the mouse
// thread redraws the cursor on the primary surface every millisecond instead of every 16 and the
// primary's Lock/Unlock race with the main thread's frame copy is hit within minutes, not an evening.
extern "C" void ra2_native_test_mouse_delay(int ms) { DAT_00B78138.Delay = ms; }
