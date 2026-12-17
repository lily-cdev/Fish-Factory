#pragma once
#include <core.h>
#include <prepping.h>
#include <data.h>
#include <items.h>
#include <connectables.h>
#include <transitions.h>
#include <rendering.h>

void Restore_Cache();
void Destroy_Clearance(Point Pos, int Width, int Height);
void Update_Grid();
void Build_Grid();
bool Destroy_Grid();
void Update_Machines();
void Recast_Machines();
void Process_Movement();
void Find_Effect();
void Bake_Light(Point Pos);
Point Find_Linked(const char* Identifier, Point Parent);
int Get_Simple_Grid_Tile(int Grid[ktn_grid_size][ktn_grid_size], int Neutral);
void Place_Submarine_Dock(Point Pos);
void Place_Heat_Exchanger(Point Pos);
void Place_Money_Generator(Point Pos);
void Place_Fluid_Generator(Point Pos);
void Place_Turbine_Input(Point Pos);
void Place_Turbine_Impulse(Point Pos);
void Place_Power_Generator(Point Pos);
void Place_CNC(Point Pos);
void Cycle_RTG(Point Pos, const int Rotation);
void Cycle_Furnace(Point Pos, const int Rotation);
void Cycle_Geo_Well(Point Pos, const int Rotation);
void Cycle_HX(Point Pos, const int Rotation);
void Cycle_Turbine_Input(Point Pos, const int Rotation);
void Cycle_Large_Pipe(Point Pos, const int Rotation);
void Cycle_Intersection(Point Pos, const int Rotation);
void Cycle_Pump(Point Pos, const int Rotation);
void Cycle_Incinerator(Point Pos, const int Rotation);
void Cycle_Drydock_Intake(Point Pos, const int Rotation);
void Cycle_Money_Generator(Point Pos, const int Rotation);
void Cycle_Fluid_Generator(Point Pos, const int Rotation);
void Cycle_Power_Generator(Point Pos, const int Rotation);
bool Is_Placeable(Point Pos);
void Place_Temporaries(Point Pos);
void Terminate_Audio(Point Pos);