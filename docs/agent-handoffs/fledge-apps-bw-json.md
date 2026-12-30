# BW controller configuration readers

Implementation 7e7a9b6b79.

Compared game/bw_ai_json.fdg with BwAIData.cpp, BwAI.h and Json.cpp. Keep native enum ordinals and key order, read signed decimal slot prefixes and narrow after range checks. Only number nodes count as numbers. The slot prefix uses the 64-bit long of the target host.

The first check rejected catch syntax and the long conversion needed a typed intermediate. After correction bw_ai_json_test passed 2/2 interpreted in fixed and 2/2 in float, including overflow and exponent rejection. Native parity and controller activation remain pending. Next combine the profiles and script rows. Before integration 31.3% switched, 56.0% written.
