// SPDX-License-Identifier: GPL-3.0-or-later
// ---------------------------------------------------------------------------------------------
// NON-EXACT NATIVE STAND-INS (lane N8): Yuri's Revenge's random map generator. The skirmish
// Choose Map dialog's Create Random Map (and its Preview) runs MapGeneratorClass::Generate_Random_Map,
// which the YR tree (pinned ra2-decomp, and its latest) declares and never defines, with the
// generator functions only it reaches. Written from gamemd.exe's instructions (yr_dis.py) in the
// shape of Red Alert 2's twins: each YR body was compared with RA2's (game.exe) and has the same
// size and the same calls except where noted. The text is the rebuild tree's mapgen.cpp
// (TibSun archive / OpenTS / ra2-decomp text, GPL-3.0-or-later, EA's GPL section 7
// terms; THIRD_PARTY.md) and main's src/recovered/mapgen.cpp, under the YR tree's names.
//   gamemd.exe   bytes  RA2 twin (game.exe)            function
//   0x0058C800   1678   0x0056E100 (same size)         MapRegionClass::Create_Region_From_Cell
//   0x0058D620   4012   0x0056EF20 (same size)         MapRegionClass::Split_Region (retired by lane P90: matched upstream)
//   0x00591D80   1724   0x00573680 (same size)         MapRegionClass::Build_North_Ramp
//   0x00594B50    998   0x00576420 (925)               Generate_Starting_Points (YR: the zone regions inline, ends in FUN_0058B820)
//   0x005981F0   1889   0x00579960 (1897)              MapGeneratorClass::Load_Settings (YR reads RMGMD.INI; retired by lane P90: matched upstream)
//   0x00598960   3018   0x0057A0D0 (3086)              MapGeneratorClass::Generate_Random_Map
//   0x0059E740   6472   0x0057FF20 (same size)         MapGeneratorClass::Place_Waterfall
//   0x005A08D0   2230   0x005820B0 (same size)         MapGeneratorClass::Grow_Water_Region
//   0x005A23A0   1300   0x00583B80 (same size)         MapGeneratorClass::Create_Tiberium
//   0x005A89D0   1321   0x0058A1B0 (same size)         MapGeneratorClass::Generate_Rural_Roads
// The "RA2:" comments are the rebuild's notes on Red Alert 2's form, which these YR bodies share.
// Behaviour code for the native build only; it earns no exact-match credit.
// ---------------------------------------------------------------------------------------------
#include "findmake.h"


// (MapRegionClass::Split_Region, gamemd.exe 0x0058D620, retired by lane P90: matched upstream at 5d9f1c00.)




// (MapGeneratorClass::Load_Settings, gamemd.exe 0x005981F0, retired by lane P90: matched upstream at 5d9f1c00.)


/*
** A new preview between the generator's stages (gamemd.exe repeats this block inline): drawn, the
** dialog repainted, and in a Westwood Online tour game sent to the guests.
*/
static void RMG_Refresh_Preview(bool full_init, HWND dialog)
{
	if (full_init) {
		RandomMapGen.MapPreview->Create_Preview();
		SendMessage(dialog, WM_PAINT, 0, 0);
		if (Session.Type == GAME_INTERNET && Session.WOLWelcomeChoice == 3) {
			Send_Preview_To_Guests(RandomMapGen.MapPreview);
		}
	}
}

static void RMG_Recalc_Cells(void)
{
	DebugString("RMG: Recalculating cell attributes\n");
	Map.Reset_Iterator();
	for (CellClass * cptr = Map.Iterate(); cptr != NULL; cptr = Map.Iterate()) {
		cptr->Recalc_Attributes(-1);
	}
}

static void RMG_Delete_Regions(void)
{
	for (int index = MapRegionClass::MapRegions.Count() - 1; index >= 0; index--) {
		MapRegionClass * region = MapRegionClass::MapRegions[index];
		if (region != NULL) {
			delete region;
		}
	}
	MapRegionClass::TotalCount = 0;
}

// gamemd.exe 0x00598960 (3,018 bytes; RA2's 0x0057A0D0 has 3,086). The rebuild's text of the RA2 twin
// in gamemd.exe's order: Init_Regions inline (the tree's Init_Regions, 0x005A1C70, is the same code),
// Load_Settings (RMGMD.INI) after the first preview, Fixup_Cliff_Edges after the cliffs, the start
// points (0x00594B50), Create_Tiberium, and on the snow maps the rough and sand chances of
// Seed_Arctic_Vegetation before Generate_Arctic_Vegetation. The tour check is Session +0x0C == 3.
void MapGeneratorClass::Generate_Random_Map(bool full_init, HWND dialog)
{
	if (RMGCallback != NULL) RMGCallback();

	RMGRandom = Random2Class(SeedData.Seed);
	RMGGaussian = NormalDistribution(Random_Fraction);

	if (RMGCallback != NULL) RMGCallback();

	bool show_progress = !Scen->IsReadingScenario;
	if (show_progress) {
		Progress.Initialize(100, 1, dialog);
		Progress.Set_Graphic_Data("PROGBAR2.SHP", NULL, 0);
		Progress.Set_Layout(Point2D(-1, -1), NULL, false, true);
		Progress.Display_Progress();
		HWND control = GetDlgItem(dialog, 0x638);
		if (control != NULL) {
			ShowWindow(control, SW_SHOW);
		}
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Init random map\n");

	Init_Map(full_init);

	if (RMGCallback != NULL) RMGCallback();

	ScenarioInit++;

	RMG_Refresh_Preview(full_init, dialog);

	if (RMGCallback != NULL) RMGCallback();

	Load_Settings();

	DebugString("RMG: Seeding water\n");

	if (SeedData.MapType == 3 || SeedData.MapType == 4) {
		if (SeedData.WaterAmount != 0) {
			Seed_Water();
		}
	} else {
		Seed_Land();
	}

	Vary_Water_Tiles();

	Update_Progress(55);

	if (RMGCallback != NULL) RMGCallback();

	RMG_Refresh_Preview(full_init, dialog);

	if (RMGCallback != NULL) RMGCallback();

	Update_Progress(60);

	if (RMGCallback != NULL) RMGCallback();

	RMG_Refresh_Preview(full_init, dialog);

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Init regions\n");

	Init_Regions();

	Update_Progress(65);

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Making regions\n");

	if (SeedData.MapType == 4 || SeedData.MapType == 3) {
		MapRegionClass::Make_Ice_Regions();
		MapRegionClass::Make_Regions();
		Fixup_Cliff_Corners();
		Map.Build_All_Cliffs(0, -1);
		Fixup_Cliff_Edges();
	}

	Update_Progress(70);

	if (RMGCallback != NULL) RMGCallback();

	RMG_Refresh_Preview(full_init, dialog);

	if (RMGCallback != NULL) RMGCallback();

	Scatter_Green_Tiles();

	RMG_Recalc_Cells();

	if (RMGCallback != NULL) RMGCallback();

	Update_Progress(75);

	DebugString("RMG: Creating starting points\n");

	do {
		while (!Generate_Starting_Points()) {}
	} while (!Init_Start_Points());

	DebugString("RMG: Adding tech buildings\n");
	if (SeedData.MapType != 0) {
		Generate_Neutral_Buildings();
	}

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Creating tiberium\n");
	Create_Tiberium();

	if (RMGCallback != NULL) RMGCallback();

	if (RMGCellData != NULL) {
		int size = MapCellStride * MapCellStride;
		for (int index = 0; index < size; index++) {
			RMGCellData[index].RegionID = -1;
			RMGCellData[index].SpreadID = -1;
		}
	}

	RMG_Delete_Regions();

	RMG_Recalc_Cells();

	Update_Progress(80);

	if (RMGCallback != NULL) RMGCallback();

	RMG_Refresh_Preview(full_init, dialog);

	if (RMGCallback != NULL) RMGCallback();

	Update_Progress(85);

	if (RMGCallback != NULL) RMGCallback();

	RMG_Refresh_Preview(full_init, dialog);

	if (RMGCallback != NULL) RMGCallback();

	RMG_Recalc_Cells();

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Creating hills\n");
	Generate_Hills();

	Update_Progress(90);

	if (RMGCallback != NULL) RMGCallback();

	RMG_Refresh_Preview(full_init, dialog);

	if (RMGCallback != NULL) RMGCallback();

	DebugString("RMG: Creating LATs, rocks etc\n");

	if (SeedData.Biome == 0) {
		Seed_Vegetation();
		Generate_Vegetation();
	} else {
		Seed_Arctic_Vegetation();
		Generate_Arctic_Vegetation();
	}

	if (RMGCallback != NULL) RMGCallback();

	Update_Progress(95);

	if (RMGCallback != NULL) RMGCallback();

	RMG_Refresh_Preview(full_init, dialog);

	ScenarioInit--;

	if (RMGCallback != NULL) RMGCallback();

	RMG_Recalc_Cells();

	if (RMGCallback != NULL) RMGCallback();

	TiberiumClass::Init_Tiberium_Growth_System();
	TiberiumClass::Init_Tiberium_Spread_System();

	DebugString("RMG: Cleanup\n");

	SeededWaterAmount = 0;
	WorkingRegionID = 0;

	if (RMGCellData != NULL) {
		delete [] RMGCellData;
		RMGCellData = NULL;
	}

	RMG_Delete_Regions();

	Map.Overpass();
	DebugString("RMG: Compute Radar Image\n");
	Map.Set_Local_Dimensions(Map.LocalRect);
	Map.Compute_Radar_Image();

	Update_Progress(100);

	DebugString("RMG: Done\n");

	if (show_progress) {
		HWND control = GetDlgItem(dialog, 0x638);
		if (control != NULL) {
			ShowWindow(control, SW_HIDE);
		}
		Update_Progress(0);
		Progress.Clear_Dialog();
	}
}






