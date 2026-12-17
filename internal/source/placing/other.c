#include <grid.h>

void Place_Money_Generator(Point Pos) {
	Data.Settings_Grid[pt(Pos)][3] = 5;
	Data.Settings_Grid[pt(Pos)][4] = 0;
}

void Place_Fluid_Generator(Point Pos) {
	Data.Settings_Grid[pt(Pos)][3] = 0;
	Data.Settings_Grid[pt(Pos)][4] = ktn_room_temp;
	Data.Settings_Grid[pt(Pos)][5] = 0;
}

void Place_Power_Generator(Point Pos) {
	Data.Settings_Grid[pt(Pos)][3] = 0;
}

void Place_CNC(Point Pos) {
	Data.Animation_Grid[pt(Pos)][2] = 60;
	Data.Animation_Grid[pt(Pos)][3] = 60;
	Data.Animation_Grid[pt(Pos)][4] = 0;
	Data.Animation_Grid[pt(Pos)][5] = 0;
	Data.Animation_Grid[pt(Pos)][6] = 1;
	Data.Animation_Grid[pt(Pos)][7] = 1;
	Data.Animation_Grid[pt(Pos)][8] = 1;
	Data.Animation_Grid[pt(Pos)][9] = 1;
}