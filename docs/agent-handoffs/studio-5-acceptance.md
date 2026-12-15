# Studio 5.0 acceptance

Follow-up to 9eb14e0b2b1568cac541156fe8abfdef6f1a7bff on the existing
project migration and plugin API branch. Roadmap is still in progress.
Use an isolated temporary project and profile, the current aiversemcp,
a native Studio host and the production frontend. Exercise migration
and plugin runtime through MCP, test legacy and opted-in activation and
capture the Studio window for devlog material. Windows CI is read only.

Expose the same migration review next to Open project in the Project panel.
After Later the user can rediscover the action from the project itself.
Route the request from a docked or detached Project panel through the
existing Studio UI broadcast to the main dialog for the same lifetime.
