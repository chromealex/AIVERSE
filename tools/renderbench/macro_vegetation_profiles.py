"""Shared metric profiles for TerraWeave meadow ground and blade relief."""
SAND_TILE = (1./32., 1./32.)
SOIL_RELIEF = .00055
SOIL_CELL = .000054
LEAF_TILE = (.007, .016)
LEAF_RELIEF = .000040


def soil_profile(height_texture):
    return dict(version=1, mode="granular", tileMetres=list(SAND_TILE),
                        maxDisplacementMetres=SOIL_RELIEF, maxDetail=3, density=.82,
                        heightTexture=height_texture,
                        grain=dict(seed=3191629,cellMetres=SOIL_CELL,minDiameter=.000005,
                                   maxDiameter=.000051,maxHeight=.000011,minAspect=.39,
                                   layoutVersion=3,microShadowStrength=.48),
                        appearance=dict(pattern="sedimentDark",strength=.68,chroma=.10,firstScaleMetres=.115,
                                        minScaleMetres=.0000005,maxOctaves=19,persistence=.74,
                                        grainTint=.12,grainMix=.35,roughnessVariation=.15))


def grass_profile(height_texture):
    return dict(version=1, mode="normalHeight", tileMetres=list(LEAF_TILE),
                        maxDisplacementMetres=LEAF_RELIEF, maxDetail=3,
                        heightTexture=height_texture,
                        grain=dict(seed=812921),
                        fineRelief=dict(subdivisionsU=4,subdivisionsV=2,
                                        amplitudeMetres=.000005,twoSided=True),
                        appearance=dict(strength=.42,chroma=.09,firstScaleMetres=.00012,
                                        minScaleMetres=.0000005,persistence=.82))
