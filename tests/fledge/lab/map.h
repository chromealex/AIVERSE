// a random "physis" block, mostly sound
static std::string dec(double lo, double hi) { char b[40]; const double v = lo + (hi - lo) * double(next() % 4097) / 4096.0; std::snprintf(b, sizeof b, "%.*f", upto(5), v); return b; }
static std::string in(int lo, int hi) { return std::to_string(lo + upto(hi - lo + 1)); }
struct Obj { std::string s = "{"; int wrong = 700;
    void raw(const char* k, const std::string& v) { if (s.size() > 1) s += ","; s += std::string("\"") + k + "\":" + v; }
    void put(const char* k, const std::string& v) { raw(k, one(wrong) ? std::string(one(3) ? "null" : one(2) ? "\"x\"" : one(2) ? "-7" : "9e9") : v); }
    void may(const char* k, const std::string& v) { if (one(2)) put(k, v); }
    std::string end() { return s + "}"; } };
static std::string flag() { return one(2) ? "true" : "false"; }
static std::string point(bool flat) { const std::string x = dec(X0 * S, (X0 + W) * S), z = dec(Z0 * S, (Z0 + D) * S); return flat && one(2) ? "[" + x + "," + z + "]" : "[" + x + "," + dec(-3, 9) + "," + z + "]"; }
static std::string speed(int n) { return "[" + dec(-n, n) + "," + dec(-n, n) + "," + dec(-n, n) + "]"; }
template<class F> static std::string some(int most, F f) { std::string s = "["; const int n = upto(most + 1); for (int i = 0; i < n; ++i) { if (i) s += ","; s += f(i); } return s + "]"; }
static std::string named(int i) { static const char* names[] = {"alpha", "b-1", "Zed", "a.b", "x_9", "m"}; return "\"" + std::string(names[(i * 5 + int(g % 3)) % 6]) + (one(60) ? "" : std::to_string(i)) + "\""; }
static void timeOf(Obj& o, const char* tick, const char* second, int most) { if (one(2)) o.put(tick, in(0, most)); else if (one(2)) o.put(second, dec(0, most / 20.0)); }
static std::string someMap(const InstallOptions& p) {
    Obj b;
    if (one(40)) return one(3) ? "{}" : one(2) ? "{\"physis\":3}" : "{\"physis\":{\"enabled\":false}}";
    b.may("enabled", "true"); if (one(8)) b.put("autoInstall", one(4) ? "false" : "true"); if (one(4)) b.put("trackedFields", flag());
    { Obj q; q.put("originX", std::to_string(X0)); q.put("originZ", std::to_string(Z0)); q.put("width", std::to_string(W)); q.put("height", std::to_string(D)); q.put("cellSizeMeters", std::to_string(S)); q.put("seed", in(0, 90000)); b.put("grid", q.end()); }
    { Obj q; q.put("baseTemperature", dec(-15, 35)); q.put("baseHumidity", dec(0, 1)); b.put("climate", q.end()); }
    const bool wild = !one(4), storms = one(2), wind = one(2), pull = one(2);
    b.put("enableDisasters", wild ? "true" : "false"); b.put("enableStorms", storms ? "true" : "false"); b.put("enableWindZones", wind ? "true" : "false"); b.put("enableGravityFields", pull ? "true" : "false"); b.may("enableForces", flag());
    if (p.enableSnowpack) { Obj q; q.put("topology", "\"plane\""); q.may("snowfallMmPerHour", in(0, 90000)); q.may("meltMmPerHourPerC", in(0, 9000)); q.may("compactMmPerHour", in(0, 9000)); q.may("driftMmPerHour", in(0, 9000)); q.may("freshDensityPermille", in(60, 300)); q.may("windStartMps", in(0, 9)); b.put("snowpack", q.end()); }
    else if (one(3)) b.put("snowIce", one(3) ? "\"physis\"" : "\"external\"");
    if (one(2)) { Obj q; q.may("fireSpreadRate", dec(0, 1)); q.may("fireGrowthRate", dec(0, 1)); q.may("fuelConsumptionRate", dec(0, 0.2)); q.may("rainSuppressionRate", dec(0, 1)); b.put("disasterConfig", q.end()); }
    b.may("scourCellMeters", in(1, 4)); b.may("workerThreads", in(0, 2)); b.may("floodMode", one(2) ? "\"LocalShallow\"" : "\"ExternalAuthority\"");
    if (one(3)) { Obj q; q.put("chunkCells", in(4, 6)); b.put("streaming", q.end()); b.may("anchors", some(3, [&](int) { Obj a; a.put("x", dec(X0 * S, (X0 + W) * S)); a.put("z", dec(Z0 * S, (Z0 + D) * S)); a.put("radiusMeters", dec(1, 5 * S)); return a.end(); })); }
    if (wind) b.may("windZones", some(3, [&](int i) { Obj a; a.put("id", named(i)); a.put("center", point(false)); a.may("radiusMeters", dec(2, 5 * S)); a.put("velocity", speed(30)); a.may("gustAmplitude", dec(0, 9)); a.may("seed", in(0, 999)); a.may("startTick", in(0, 9)); a.may("durationTicks", in(0, 30)); a.may("gustPeriodTicks", in(0, 9)); return a.end(); }));
    if (storms) b.may("storms", some(3, [&](int i) { Obj a; a.put("id", named(i + 3)); a.put("kind", one(2) ? "\"Hurricane\"" : one(2) ? "\"Tornado\"" : "\"MeasuredHurricane\""); a.put("center", point(false)); a.may("driftPerTick", speed(3)); a.put("eyeRadiusMeters", dec(1, S)); a.put("outerRadiusMeters", dec(S + 1, 9 * S)); a.may("heightMeters", dec(10, 900)); a.may("tangentialWind", dec(0, 90)); a.may("startTick", in(0, 9)); a.may("durationTicks", in(0, 30)); a.may("clockwise", flag()); a.may("enabled", "true"); return a.end(); }));
    if (pull) b.may("gravityFields", some(3, [&](int i) { Obj a; a.put("id", named(i + 6)); a.put("mode", one(3) ? "\"Uniform\"" : one(2) ? "\"Attract\"" : "\"Repel\""); a.put("center", point(false)); a.put("radiusMeters", dec(1, 9 * S)); a.may("acceleration", speed(9)); a.may("radialMagnitude", dec(0, 30)); a.may("priority", in(0, 4)); a.may("overrideBaseline", flag()); a.may("enabled", "true"); return a.end(); }));
    if (!one(3)) b.put("tornadoes", some(3, [&](int i) { Obj a; a.put("id", named(i)); a.put("center", point(true)); a.may("coreRadiusMeters", dec(1, S)); a.may("outerRadiusMeters", dec(S + 1, 9 * S)); a.may("heightMeters", dec(10, 200)); a.may("tangentialWind", dec(5, 90)); a.may("updraft", dec(0, 40)); a.may("radialInflow", dec(0, 20)); a.may("precipitationBoost", dec(0, 1)); a.may("clockwise", flag());
        timeOf(a, "startTick", "startSeconds", 9); timeOf(a, "durationTicks", "durationSeconds", 60); timeOf(a, "rampTicks", "rampSeconds", 9);
        if (one(2)) { Obj q; const int m = upto(3); q.put("mode", m == 0 ? "\"drift\"" : m == 1 ? "\"wander\"" : "\"waypoints\""); if (m == 0) q.put("velocity", speed(5)); else q.put("speed", dec(0, 9)); if (m == 1) { q.may("turnDegreesPerSecond", dec(0, 90)); q.may("seed", in(0, 99)); q.may("heading", dec(0, 350)); q.may("bounds", "[" + dec(X0 * S - 9, X0 * S) + "," + dec(Z0 * S - 9, Z0 * S) + "," + dec(X0 * S + 9, X0 * S + 99) + "," + dec(Z0 * S + 9, Z0 * S + 99) + "]"); } if (m == 2) { q.put("points", "[" + point(true) + "," + point(true) + "]"); q.may("loop", flag()); } a.put("path", q.end()); }
        a.may("damagePerSecond", dec(0, 90)); a.may("damageRadiusMeters", dec(0, 2 * S));
        if (one(2)) { Obj q; q.may("suppression", dec(0, 9)); q.may("fanning", dec(0, 9)); q.may("whirl", flag()); q.may("intake", dec(0, 9)); q.may("halfHeat", dec(1, 9)); q.may("ignite", dec(0, 9)); q.may("embersPerSecond", dec(0, 60)); q.may("maxEmbers", in(0, 60)); q.may("emberLifeSeconds", dec(1, 9)); q.may("emberIgnite", dec(0, 1)); q.may("heatDamagePerSecond", dec(0, 90)); a.put("fire", q.end()); }
        if (one(2)) { const int k = upto(4); if (k < 3) a.put("surface", k == 0 ? "\"auto\"" : k == 1 ? "\"land\"" : "\"water\""); else { Obj q; q.may("kind", "\"water\""); q.may("waterThresholdMeters", dec(0.1, 2)); q.may("waterDecay", dec(0, 3)); q.may("recover", dec(0, 3)); q.may("spoutStrength", dec(0.1, 1)); q.may("spoutLandDecay", dec(0, 3)); a.put("surface", q.end()); } }
        if (one(2)) { if (one(4)) a.put("erosion", flag()); else { Obj q; q.may("rate", dec(0, 5)); q.may("maxDepthMeters", dec(0.1, 5)); q.may("deposit", dec(0, 9)); q.may("capacityCubicMeters", dec(1, 90)); a.put("erosion", q.end()); } }
        if (one(2)) { if (one(4)) a.put("debris", flag()); else { Obj q; q.may("max", in(0, 60)); q.may("perSecond", dec(0, 90)); q.may("massKg", dec(0.1, 9)); q.may("areaSqMeters", dec(0.01, 2)); q.may("lifeSeconds", dec(1, 20)); a.put("debris", q.end()); } }
        return a.end(); }));
    if (wild && one(2)) b.put("ignitions", some(4, [&](int) { Obj a; a.put("center", point(true)); a.may("radiusMeters", dec(0, 3 * S)); a.may("strength", dec(0.1, 1)); timeOf(a, "startTick", "startSeconds", 20); return a.end(); }));
    if (one(2)) { Obj w; w.may("air", one(2) ? "\"water\"" : one(2) ? "\"methane\"" : one(2) ? "\"acid\"" : one(2) ? "\"dust\"" : "\"none\""); w.may("gravity", dec(1, 20)); w.may("dropMillimetres", dec(1, 4)); w.may("naturalFog", flag()); w.may("dustWind", dec(5, 20));
        w.may("banks", some(3, [&](int i) { Obj a; a.put("id", named(i)); const int k = upto(4); a.put("kind", k == 0 ? "\"Fog\"" : k == 1 ? "\"Dust\"" : k == 2 ? "\"Thunderstorm\"" : "\"DustFront\""); a.put("center", point(true)); if (k == 3 || one(2)) a.put("drift", speed(9)); if (k != 3) a.may("radiusMeters", dec(5, 9 * S)); a.may("strength", dec(0, 1)); timeOf(a, "startTick", "startSeconds", 9); timeOf(a, "durationTicks", "durationSeconds", 60); timeOf(a, "rampTicks", "rampSeconds", 9); a.may("strikesPerMinute", dec(0, 600)); a.may("igniteChance", dec(0, 1)); return a.end(); }));
        b.put("weather", w.end()); }
    b.may("noFuelOnWater", flag());
    return "{\"physis\":" + b.end() + "}";
}
