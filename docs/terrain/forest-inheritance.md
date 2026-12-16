# Rooted forests in 5.1.0

Open **Rules → Planet forest → Map override → Ecology species → Growth and inheritance**. Apply to map, save and restart local Play with the world_processes module. In **Live forest inspector** choose **Sample completed tick**. Expand a tree or shrub to see its generation, parent, inherited factors and age at maturity. Sampling is bounded. An absent parent may be outside the sample or already removed.

For a short experiment use a species like this in a populated forest, with a juvenile plant at ageTicks 0 and space for new roots.

```json
{"id":1,"matureTicks":100,"lifespanTicks":2000,"seedIntervalTicks":100,"seedSpreadCm":1200,"inheritancePermille":800,"variationPermille":100,"minSoilWaterPermille":150}
```

With MCP, read planet_forest_get, patch the species in the complete forest, retain the catalogue and submit planet_forest_set with mapPath and expectedRevision. Use map_save and inspect studio_planet_forest_live in connected local Studio. Keys are decimal strings in the live snapshot.

* Parent contribution ranges from 0 to 1000‰. Zero preserves legacy behavior. At 800‰ the seed retains 80% of each parental deviation from 1000‰. Variation adds independent deterministic deviations up to ±500‰ at founding and birth. Factors remain within 500–1500‰. With zero variation, a new population starts uniform.
* At the first scheduled site sample the limiting fraction of light, water and nutrients sets a one-time delay. A 100-tick baseline with a 1100‰ time factor and 500‰ limiting resource becomes 165 ticks. Maturity rounds up within one tick and lifespan minus one. Existing adults remain mature. A seedling awaits its own site sample before this threshold is final.
* Minimum soil water (0–1000‰) times the inherited water factor, capped at 1000‰, controls drought stress. Subsequent conditions continue to affect vigor, stress, survival and seed eligibility. Age stays chronological. Seeds inherit factors independently of the local delay and accumulated stress. Seed placement still requires adequate resources and space.
* The same species fields apply to C++ advanceForestEcology on flat and planetary surfaces. Legacy v1 records acquire founder traits on first opt-in evaluation. Older pedigrees cannot be reconstructed. V2 stores a 21-byte extension per record including generation, parent key, both factors and establishment status. Use a 5.1.0 reader for opted-in saves. Cosmetic scatter and grass do not participate.
