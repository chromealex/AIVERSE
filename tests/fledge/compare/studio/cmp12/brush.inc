    struct SceneBrush {
        bool armed=false; std::string kind="terrain";
        std::string op="raise"; double radius=4, strength=1;   // terrain sculpt; paint uses radius/strength + layer
        std::string terrainGrid="auto";
        bool editsBaseGrid()const {return armed && terrainGrid=="base" && (kind=="terrain" || kind=="paint");}
        double targetHeight=0; bool pickHeight=false;
        std::string sparseMode="create"; int chunkMetres=256, depthCm=50;
        std::string stamp="crater"; double angle=0, hardness=.2, stampHeight=1; uint32_t seed=1;
        int layer=0, fieldPlayer=1, fixedTile=-1; bool regionBorders=false; std::string regionLetter="A", tile, field, fieldMode="add"; double value=1;
        std::string type; int owner=0, count=1; double spread=1;
        std::string roadType; double width=6;
        std::string caveMode="carve",caveRegionId; double caveY=-5,caveDepth=2; bool caveSurface=true;
        // "scatter" (terrain editor, Vegetation & objects): terrain_scatter per dab; Shift erases the chosen types.
        std::vector<std::string> scatterTypes; double density=8, spacing=1.5, maxSlope=35, minHeight=-10000, maxHeight=10000,
            scaleMin=.85, scaleMax=1.15; bool randomYaw=true, scatterErase=false;
    };
