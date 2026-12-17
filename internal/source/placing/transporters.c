#include <grid.h>

void Place_Submarine_Dock(Point Pos) {
	Dock_Ct++;
	for (int C1 = 0; C1 < ktn_docklinks; C1++) {
		if (!Docklinks[C1].Allocated) {
			Data.Settings_Grid[pt(Pos)][5] = C1;
			Docklinks[C1].Allocated = true;
			strcpy(Docklinks[C1].Items[0], ktn_strnull);
			strcpy(Docklinks[C1].Items[1], ktn_strnull);
			break;
		}
	}
	Data.Settings_Grid[pt(Pos)][3] = 0;
	Data.Settings_Grid[pt(Pos)][4] = 0;
	Push_Docks(Pos);
}