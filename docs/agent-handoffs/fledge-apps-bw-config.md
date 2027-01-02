# Merge BW controller data

Implementation a98ba03982.

Compared loadBwAIConfig, profileFor and bwRoleOf in BwAIData.cpp and the ordered skill names in BwAISkills.cpp with game/bw_ai_config.fdg. Adapted bwai_config from BwAITests.inc with a small two-document fixture. It checks ordered overrides, duplicate bot slots, late binding of opening difficulty, skills, tag masks and invalid paths. The original C++ test uses the full shroomwars template.

Fixed and float each passed both bw config interpreter tests. No native match yet. The registration boundary still needs to reject controller-less BW rules and connect the complete command loop. Before integration 31.3% switched, 56.0% written.
