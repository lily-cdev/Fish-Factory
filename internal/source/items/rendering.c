#include <items.h>

void Render_Items() {
    Point Pos;
    for (Pos.X = 0; Pos.X < ktn_grid_size; Pos.X++) {
        for (Pos.Y = 0; Pos.Y < ktn_grid_size; Pos.Y++) {
            Machine_Ptr Machine = Visual_To_Machine(Data.Visual_Grid[pt(Pos)]);
            Item_Ptr Item = Get_Item(Data.Items_Grid[pt(Pos)]);
            if (!Machine || !Item || !ktn_stricmp(Machine->Index, "belt") || !Item->Solid) {
                continue;
            }
            Render_Texture(Item->Belt_Icon, &(SDL_FRect){
                ktn_fscale((Core.Tile_Size * Pos.X) - Core.Camera.X),
                ktn_fscale((Core.Tile_Size * Pos.Y) - Core.Camera.Y),
                ktn_fscale(Core.Tile_Size),
                ktn_fscale(Core.Tile_Size)
            });
        }
    }
}