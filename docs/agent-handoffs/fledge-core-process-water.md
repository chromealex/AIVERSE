# Spherical bank contact

Implementation 7ba280099c.

Base 834a7d166b. Measured 31.3% switched and 55.8% written.
Compared PlanetTerrainWater.h with game/nereid_sphere_water.fdg and
game/process_water.fdg. Ground queries skip unbuilt surfaces and dead
owners. Reuse shell waves and priority. Project a shore probe 1/256
above the terrain and express its flow along local east and south.

process_water_test.fdg passed 1/1 fixed and 1/1 float in the interpreter.
Reproduced checkPlanetTerrainWater with two radius-64 bodies. Raising the
first terrain removed contact there and kept the moon wet. Lowering it
restored contact with a horizontal current. Invalid slope, body centre
and absent tables rejected. Native CTest awaits the end of quiet hours.
Next feed the query to bank erosion and sediment transport.
