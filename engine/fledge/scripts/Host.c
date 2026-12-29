#include "Host.h"

static const nemi_script_host *bound;
static const nemi_document_host *documents;

void nemi_scripts_bind(const nemi_script_host *host) { bound = host; }
void nemi_documents_bind(const nemi_document_host *host) { documents = host; }

#define NEMI_X(result, name, parameters, arguments) result nemi_##name parameters { return bound->name arguments; }
#define NEMI_V(name, parameters, arguments) void nemi_##name parameters { bound->name arguments; }
NEMI_SCRIPT_HOST(NEMI_X, NEMI_V)
#undef NEMI_X
#undef NEMI_V
#define NEMI_X(result, name, parameters, arguments) result nemi_##name parameters { return documents->name arguments; }
#define NEMI_V(name, parameters, arguments) void nemi_##name parameters { documents->name arguments; }
NEMI_DOCUMENT_HOST(NEMI_X, NEMI_V)
