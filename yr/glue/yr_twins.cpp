// SPDX-License-Identifier: GPL-3.0-or-later
// YR functions ra2-decomp has not matched, written from the RA2 tree's exact counterparts (lane Y1,
// stage 1 onward). NOT EXACT for YR: behaviour code from the RA2 twin (docs/YR_OVERLAP.md), each
// with its RA2 source named. They replace link-closure traps reached on the way to the menu.
#include <windows.h>
#include <mmsystem.h>
#include "stimer.h"

// SystemTimerClass::operator() / operator int (RA2 0x0069A430, src/recovered/stimer.cpp): the
// system clock in 16 ms units, timeGetTime() >> 4.
int SystemTimerClass::operator()(void) const { return (int)(timeGetTime() >> 4); }
SystemTimerClass::operator int(void) const { return (int)(timeGetTime() >> 4); }

// NukeFlash::IsFadingIn (YR 0x0053A110): the nuke screen flash is in its fade-in state. The YR
// binary is `mov ecx,[0x00A9FABC]; xor eax,eax; cmp ecx,1; sete al; ret` -- NukeFlash::Status == 1
// -- so this one is EXACT, not read from the RA2 twin: RA2's (0x0051FC60) tests
// IonStormClass::NukeFlashState, the same global under the name the RA2 tree gives it, and the YR
// tree's NukeFlash::Status is 0x00A9FABC (yr/data/globals.tsv). Declared in lightstorm.h and called
// from unit.cpp, cell.cpp, lightcon.cpp and infantry.cpp, but never defined in ra2-decomp: the trap
// fired in the menu's first frame.
class Cell;   // lightstorm.h's static declarations name it; no definition is needed here
#include "lightstorm.h"
bool NukeFlash::IsFadingIn(void) { return NukeFlash::Status == 1; }

// ChronoScreenEffect::Active (YR 0x0053BAD0): the chrono (time-warp) screen effect is running. The
// YR binary is `mov ecx,[0x00A9FAB0]; xor eax,eax; test ecx,ecx; setne al; ret`. That global is the
// effect's state in ion.cpp -- 1 when Start arms it, 2 at the white-out, back to 0 when
// FUN_0053B560's switch finishes -- so non-zero is exactly "active". ra2-decomp declares the struct
// locally in lightcon.cpp, keyboard.cpp and wpaudio/audio.cpp and never defines Active.
struct ChronoScreenEffect { static bool Active(void); };
extern int DAT_00A9FAB0;
bool ChronoScreenEffect::Active(void) { return DAT_00A9FAB0 != 0; }

// PsyDom::Active (YR 0x0053B400): the psychic-dominator screen effect is running. The YR binary is
// `mov eax,[0x00A9FAC0]; test eax,eax; setne al; ret` -- PsyDom::Status != 0, and 0x00A9FAC0 is
// PsyDom::Status in yr/data/globals.tsv. Like NukeFlash::IsFadingIn this is EXACT from the binary,
// not the RA2 twin. Declared in lightstorm.h (included above) and called from cell.cpp, unit.cpp,
// lightcon.cpp and infantry.cpp; ra2-decomp never defines it.
bool PsyDom::Active(void) { return PsyDom::Status != 0; }

// OwnerDraw::WideToCharString (YR 0x00735090, 42 bytes): a UTF-16 string to a narrow one, one char
// per wchar, low byte only (the game's code pages are single-byte). Disassembled from gamemd.exe:
//   cmp word [edx],0 / je term
//   mov esi,[esp+8] / test esi,esi / je term        <- `count == 0` writes nothing but the NUL
//   loop: mov al,[edx]; add edx,2; mov [ecx],al; inc ecx;
//         cmp esi,-1 / je +1 / dec esi
//         cmp word [edx],0 / jne loop
//   term: mov byte [ecx],0
// So `count` is an initial guard, not a limit: a positive count is decremented but never tested
// again, and -1 means "unbounded". Copied exactly, quirk included. The binary leaves eax alone;
// no caller reads the return (ownrdraw.cpp, sendfile.cpp, wstring.cpp, conquer.cpp, mainloop.cpp),
// so returning dest satisfies the declared type without inventing behaviour.
namespace OwnerDraw {
char * __fastcall WideToCharString(char *dest, wchar_t const *src, int count);
}
char * __fastcall OwnerDraw::WideToCharString(char *dest, wchar_t const *src, int count)
{
    char *out = dest;
    if (*src != 0 && count != 0) {
        do {
            *dest++ = (char)*src++;
            if (count != -1) --count;
        } while (*src != 0);
    }
    *dest = 0;
    return out;
}

// INIClass::GetTechnoType (YR 0x00476EB0, 186 bytes): read a string entry (default "<none>") and
// resolve it to a TechnoTypeClass in the four type lists, returning the first match or null. The
// binary reads the entry once, then tries four finders in this order -- the vectors it indexes are
// InfantryTypes (0x00A8E348 + 4), UnitTypes (0x00A83CE0 + 4), AircraftTypes (0x00A8B218 + 4) and
// BuildingTypes (0x00A83C68 + 4) from yr/data/globals.tsv, with each list's count just past its
// pointer. Declared in ini.h and used by vanimtype.cpp for a voxel anim's ShareSource, but never
// defined in ra2-decomp or ra2-rebuild: the trap fires while a campaign mission loads.
#include "always.h"
#include "ini.h"
#include "globals.h"
#include "infatype.h"
#include "unittype.h"
#include "airctype.h"
#include "builtype.h"
TechnoTypeClass * INIClass::GetTechnoType(char const * section, char const * entry) const
{
    char name[0x80];
    Get_String(section, entry, "<none>", name, sizeof(name));
    for (int i = 0; i < InfantryTypes.Count(); ++i)
        if (*InfantryTypes[i] == name) return InfantryTypes[i];
    for (int i = 0; i < UnitTypes.Count(); ++i)
        if (*UnitTypes[i] == name) return UnitTypes[i];
    for (int i = 0; i < AircraftTypes.Count(); ++i)
        if (*AircraftTypes[i] == name) return AircraftTypes[i];
    for (int i = 0; i < BuildingTypes.Count(); ++i)
        if (*BuildingTypes[i] == name) return BuildingTypes[i];
    return NULL;
}

// HouseClass::IonSensitivesShouldBeOffline (YR 0x0053A130): three bytes, `xor al,al; ret` -- always
// false, exactly what the RA2 twin returns (ra2-rebuild/src/ion.cpp, "RA2: always false
// (0x51FC80)"). Declared in house.h and called from the ion-storm path, never defined; the trap
// fired while a campaign mission loaded.
#include "house.h"
bool HouseClass::IonSensitivesShouldBeOffline(void) const { return false; }
