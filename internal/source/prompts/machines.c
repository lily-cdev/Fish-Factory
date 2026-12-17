#include <ui.h>

void Render_S_Dock(Point Pos) {
	Render_Backing();
	UI_Link Links[ktn_perm_buttons + 7] = {
		(UI_Link){ SD_Link, .Param.Pos = Pos },
		(UI_Link){ SD_Manifest, .Param.Pos = Pos },
		(UI_Link){ SD_Drain, .Param.Pos = Pos, .Param2.Integer = 0 },
		(UI_Link){ SD_Drain, .Param.Pos = Pos, .Param2.Integer = 1 },
		(UI_Link){ SD_Call, .Param.Pos = Pos },
		(UI_Link){ SD_Free }
	};
	Render_Sidebuttons(&Textures.SD_Buttons, &Rects.SD_Buttons, Links);
	char* Parameters[7][4] = {
		{ "link", ktn_null_string },
		{ "manifest", ktn_null_string },
		{ "drain_silo", "1", ktn_null_string },
		{ "drain_silo", "2", ktn_null_string },
		{ "call_sub", ktn_null_string },
		{ "dismiss_sub", ktn_null_string },
		{ ktn_null_string }
	};
	for (int C1 = 0; C1 < 7; C1++) {
		for (int C2 = 0; C2 < ktn_veclen(Parameters[C1]) + 1; C2++) {
			strncpy(Buffers.Parameters[C1][C2], Parameters[C1][C2], sizeof(Buffers.Parameters[C1][C2]));
		}
	}
	int Command_Types[7] = {
		Execute,
		Get_Data,
		Execute,
		Execute,
		Execute,
		Execute,
		ktn_terminator
	};
	ktn_memcpy(Buffers.Commands, Command_Types, sizeof(Command_Types));
	Process_Commands();
	Render_Necessities("submarine_dock", "dock");
}

void Render_H_Exchanger(Point Pos) {
	Render_Backing();
	UI_Link Links[ktn_perm_buttons + 1] = {
		(UI_Link){ HX_Diagnostics, .Param.Pos = Pos }
	};
	Render_Sidebuttons(&Textures.HX_Buttons, &Rects.HX_Buttons, Links);
	Render_Slider(13, 3, ktn_valve300_len - 1, (Point){ 475, 190 }, 110, Colors.Cherry_Blossom, Colors.Pure_White, false);
	Render_Slider(7, 2, ktn_valve300_len - 1, (Point){ 475, 150 }, 110, Colors.Cherry_Blossom, Colors.Pure_White, false);
	if (Interface.Engagement == 0) {
		strncpy(Buffers.Parameters[0][0], "diagnostics", sizeof(Buffers.Parameters[0][0]));
		strncpy(Buffers.Parameters[0][1], ktn_null_string, sizeof(Buffers.Parameters[0][1]));
		Buffers.Commands[0] = Get_Data;
		Buffers.Commands[1] = ktn_terminator;
		Process_Commands();
	} else if (Interface.Engagement == 2) {
		char Buffer[64];
		snprintf(Buffer, sizeof(Buffer), "%i", (int)Interface.Valve300_Postions[Interface.Slider_Positions[7]]);
		char Subparameters[4][ktn_param_max] = { "set_valve1" };
		strcpy(Subparameters[1], Buffer);
		strcpy(Subparameters[2], ktn_null_string);
		Return_Command(Execute, 4, Subparameters);
		Tick_Input(-2, true);
	} else {
		char Buffer[64];
		snprintf(Buffer, sizeof(Buffer), "%i", (int)Interface.Valve300_Postions[Interface.Slider_Positions[13]]);
		char Subparameters[4][ktn_param_max] = { "set_valve2" };
		strcpy(Subparameters[1], Buffer);
		strcpy(Subparameters[2], ktn_null_string);
		Return_Command(Execute, 4, Subparameters);
		Tick_Input(-3, true);
	}
	Render_Necessities("heat_exchanger", "exchanger");
}

void Render_MT_Input(Point Pos) {
	Render_Backing();
	UI_Link Links[ktn_perm_buttons + 1] = {
		(UI_Link){ MT_Diagnostics, .Param.Pos = Pos }
	};
	if (Data.Settings_Grid[pt(Pos)][3] < ktn_epsilon) {
		Print_Fatal_Error(Missing_Impulse);
	} else if (Data.Settings_Grid[pt(Pos)][4] < ktn_epsilon) {
		Print_Fatal_Error(Missing_Output);
	} else {
		Render_Sidebuttons(&Textures.MT_Buttons, &Rects.MT_Buttons, Links);
	}
	strcpy(Buffers.Parameters[0][0], "diagnostics");
	strcpy(Buffers.Parameters[0][1], ktn_null_string);
	Buffers.Commands[0] = Get_Data;
	Buffers.Commands[1] = ktn_terminator;
	Process_Commands();
	Render_Necessities("modular_turbine", "turbine");
}

void Render_General(Point Pos) {
	Render_Backing();
	Machine_Ptr Machine = Visual_To_Machine(Data.Visual_Grid[pt(Pos)]);
	if (!Machine) {
		return;
	}
	if (Interface.Subprompt_Identifier == ktn_invalid) {
		UI_Link Links[ktn_perm_buttons + 2] = {
			(UI_Link){ Gen_Diagnostics, .Param.Pos = Pos },
			(UI_Link){ Gen_Set, .Param.Pos = Pos }
		};
		Render_Sidebuttons(&Textures.Gen_Buttons, &Rects.Gen_Buttons, Links);
		strcpy(Buffers.Parameters[0][0], "diagnostics");
		strcpy(Buffers.Parameters[0][1], ktn_null_string);
		strcpy(Buffers.Parameters[1][0], "edit_recipe");
		strcpy(Buffers.Parameters[1][1], ktn_null_string);
		Buffers.Commands[0] = Get_Data;
		Buffers.Commands[1] = Execute;
		Buffers.Commands[2] = ktn_terminator;
		Process_Commands();
	} else if (Interface.Subprompt_Identifier == 0) {
		for (int C1 = 0; C1 < Machine->Recipes; C1++) {
			Machine->Button_Links[C1].Param.Pos = Pos;
			strcpy(Buffers.Parameters[C1][0], "set_recipe");
			char Carrier[3];
			To_Code(C1, Carrier);
			strcpy(Buffers.Parameters[C1][1], Carrier);
			strcpy(Buffers.Parameters[C1][2], ktn_null_string);
			Buffers.Commands[C1] = Execute;
		}
		Buffers.Commands[Machine->Recipes] = ktn_terminator;
		Render_Sidebuttons(&Machine->Button_Textures, &Machine->Button_Rects, Machine->Button_Links);		
		Process_Commands();
	}
	Render_Necessities(Machine->Terminal_Name, Machine->Terminal_Shorthand);
}