#include <grid.h>

void (*Cycle_Functions[])(Point Pos, const int Rotation) = {
	Cycle_Incinerator,
	Cycle_RTG,
	Cycle_Furnace,
	Cycle_Drydock_Intake,
	Cycle_Geo_Well,
	Cycle_Large_Pipe,
	Cycle_HX,
	Cycle_Money_Generator,
	Cycle_Fluid_Generator,
	Cycle_Intersection,
	Cycle_Intersection,
	Cycle_Turbine_Input,
	Cycle_Power_Generator,
	Cycle_Pump
};

const char* Cycle_Matches[14] = {
	"incinerator",
	"rtg",
	"furnace",
	"signal_tower",
	"geo_well",
	"large_pipe",
	"hx",
	"money_cheat",
	"fluid_cheat",
	"large_intersection",
	"heavy_intersection",
	"turbine_input",
	"power_cheat",
	"pump"
};

void Update_Machines() {
	Point Pos;
	for (Pos.X = 0; Pos.X < ktn_grid_size; Pos.X++) {
		for (Pos.Y = 0; Pos.Y < ktn_grid_size; Pos.Y++) {
			Machine_Ptr Chosen = Visual_To_Machine(Data.Visual_Grid[pt(Pos)]);
			if (!Chosen) {
				continue;
			}
			bool Yield = false;
			for (int C1 = 0; C1 < Core.Recipes; C1++) {
				if (!ktn_stricmp(Chosen->Index, Metadata.Recipes[C1].Machine->Index) || !ktn_stricmp(Data.Processing_Grid[pt(Pos)], Metadata.Recipes[C1].Index)) {
					continue;
				}
				Point* Outputs = NULL;
				Point* Inputs = NULL;
				bool Yielded;
				switch (Metadata.Recipes[C1].Type) {
				case 0:
					Yielded = Process_IO_Recipe(Metadata.Recipes[C1], Pos, Inputs, Outputs);
					ktn_free(Outputs);
					ktn_free(Inputs);
					break;
				case 2:
					Yielded = Process_O_Recipe(Metadata.Recipes[C1], Pos, Outputs);
					ktn_free(Outputs);
					break;
				default:
					break;
				}
				if (Data.Settings_Grid[pt(Pos)][S_Time] > ktn_epsilon) {
					Data.Settings_Grid[pt(Pos)][S_Time]--;
					Extend_Recipe(Metadata.Recipes[C1], Pos, Outputs);
					Yielded = true;
					ktn_free(Outputs);
				}
				if (Yielded) {
					Yield = true;
				}
			}
			if (Yield) {
				Data.Animation_Grid[pt(Pos)][0] = 1.0f;
				if (Visual_To_Machine(Data.Visual_Grid[pt(Pos)])->Has_Audio) {
					for (int C1 = 0; C1 < Core.Machines; C1++) {
						if (ktn_stricmp(Visual_To_Machine(Data.Visual_Grid[pt(Pos)])->Index, Metadata.Machines[C1].Index)) {
							ma_result Result = ma_sound_start(&Data.Audio_Grid[pt(Pos)][C1]);
							if (Result != MA_SUCCESS) {
								ktn_jump(I_Audio_Failed, "audio failed to play");
							}
							break;
						}
					}
				}
			} else {
				Data.Animation_Grid[pt(Pos)][0] = 0.0f;
				Terminate_Audio(Pos);
			}
			int Rotation = Visual_To_Rotation(Data.Visual_Grid[pt(Pos)]);
			for (int C1 = 0; C1 < sizeof(Cycle_Functions) / sizeof(Cycle_Functions[0]); C1++) {
				if (ktn_stricmp(Chosen->Index, Cycle_Matches[C1])) {
					Cycle_Functions[C1](Pos, Rotation);
				}
			}
			if (ktn_stricmp(Visual_To_Machine(Data.Visual_Grid[pt(Pos)])->Index, "sub_dock")) {
				int ID = Data.Settings_Grid[pt(Pos)][5];
				for (int C1 = 0; C1 < 2; C1++) {
					if (Data.Settings_Grid[pt(Pos)][C1 + 3] > ktn_dock_cap - ktn_epsilon && Get_Perk("adv_automation")->Owned) {
						if (Transition.Sub_Pos.X == ktn_invalid && Transition.Sub_Pos.Y == ktn_invalid) {
							Transition.Sub_Pos = Pos;
							Transition.Sub_Phase = 0;
							Transition.Sub_Frames = 0;
							Transition.Sub_Offset = 3000;
							Transition.Sub_Vertical = 105;
						}
						if (Transition.Sub_Pos.X == Pos.X && Transition.Sub_Pos.Y == Pos.Y && Transition.Sub_Phase == 2) {
							Sell(Pos, false);
						}
					}
					if (Data.Data_Grid[Pos.X + C1][Pos.Y + 3][Stored_Fluids] > 0) {
						if (ktn_stricmp(Docklinks[ID].Items[C1], Data.Items_Grid[Pos.X + C1][Pos.Y + 3]) || ktn_stricmp(Docklinks[ID].Items[C1], ktn_strnull)) {
							Data.Settings_Grid[pt(Pos)][C1 + 3] = fminf(Data.Settings_Grid[pt(Pos)][C1 + 3] + Data.Data_Grid[Pos.X + C1][Pos.Y + 3][Stored_Fluids],
								ktn_dock_cap);
							Data.Data_Grid[Pos.X + C1][Pos.Y + 3][Stored_Fluids] = 0;
							strcpy(Docklinks[ID].Items[C1], Data.Items_Grid[Pos.X + C1][Pos.Y + 3]);
						}
					}
				}
			}
		}
	}
}