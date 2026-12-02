# Stage 4.11F.3I

0be27cbacafc67132114bb12febe4a9fc2cc39f4 adds CPU reference direct irradiance evaluator for point, spot, sphere, tube and directional lights, cosine response, bounded inverse-square attenuation, spot cone, three-point tube approximation, radius regularization, visibility callback and sample budget. Unknown visibility rejects evaluation. Sphere is a center approximation, not area integration. No actual Luma registry adapter, shadow callback implementation, GPU kernel or native invocation yet. No builds/tests or main merge.
