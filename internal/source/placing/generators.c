#include <grid.h>

void Place_Heat_Exchanger(Point Pos) {
	for (int C1 = 0; C1 < 4; C1++) {
		Data.Settings_Grid[pt(Pos)][C1 + 3] = 0;
	}
	for (int C1 = 0; C1 < 2; C1++) {
		Data.Settings_Grid[pt(Pos)][C1 + 7] = ktn_room_temp;
	}
}

void Place_Turbine_Input(Point Pos) {
	Data.Settings_Grid[pt(Interface.Tile)][3] = 0;
	Data.Settings_Grid[pt(Interface.Tile)][4] = 0;
	Data.Settings_Grid[pt(Interface.Tile)][9] = 0;
}

void Place_Turbine_Impulse(Point Pos) {
	Data.Settings_Grid[pt(Pos)][3] = 0;
}